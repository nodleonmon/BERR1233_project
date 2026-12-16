#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <thread>
#include <vector>

#include <curl/curl.h>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace {

size_t write_callback(void* contents, size_t size, size_t nmemb, void* userp) {
    const size_t total_size = size * nmemb;
    auto* buffer = static_cast<std::string*>(userp);
    buffer->append(static_cast<const char*>(contents), total_size);
    return total_size;
}

bool http_get(const std::string& url,
              const std::string& token,
              std::string& response_body,
              long& http_code) {
    CURL* curl = curl_easy_init();
    if (!curl) {
        std::cerr << "Error: Failed to initialize libcurl handle.\n";
        return false;
    }

    response_body.clear();
    http_code = 0;

    struct curl_slist* headers = nullptr;
    const std::string auth_header = "Authorization: METToken " + token;
    headers = curl_slist_append(headers, auth_header.c_str());
    headers = curl_slist_append(headers, "Accept: application/json");

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "met-locations-fetcher/1.0");
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response_body);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 30L);

    const CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        std::cerr << "curl_easy_perform() failed: " << curl_easy_strerror(res) << "\n";
        curl_slist_free_all(headers);
        curl_easy_cleanup(curl);
        return false;
    }

    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);
    return true;
}

std::vector<json> fetch_category_locations(const std::string& category,
                                           const std::string& token,
                                           int limit = 50) {
    std::vector<json> collected;
    int offset = 0;
    int total_count = -1;

    while (total_count < 0 || offset < total_count) {
        const std::string url =
            "https://api.met.gov.my/v2.1/locations?locationcategoryid=" + category +
            "&offset=" + std::to_string(offset) +
            "&limit=" + std::to_string(limit);

        std::string body;
        long http_code = 0;

        if (!http_get(url, token, body, http_code)) {
            throw std::runtime_error("Network error while querying category: " + category);
        }

        if (http_code != 200) {
            throw std::runtime_error(
                "HTTP " + std::to_string(http_code) + " for " + url + "\nResponse: " + body);
        }

        json parsed = json::parse(body);

        if (total_count < 0) {
            if (parsed.contains("metadata") &&
                parsed["metadata"].contains("resultset") &&
                parsed["metadata"]["resultset"].contains("count")) {
                total_count = parsed["metadata"]["resultset"]["count"].get<int>();
            } else {
                total_count = 0;
            }
        }

        if (!parsed.contains("results") || !parsed["results"].is_array() ||
            parsed["results"].empty()) {
            break;
        }

        const auto& page_results = parsed["results"];
        for (const auto& item : page_results) {
            collected.push_back(item);
        }

        std::cout << "  [" << category << "] Fetched " << collected.size()
                  << " / " << total_count << "\n";

        offset += static_cast<int>(page_results.size());

        // Brief pause to avoid hitting API rate limits.
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }

    return collected;
}

void print_usage(const char* program_name) {
    std::cerr << "Usage: " << program_name
              << " [--token <MET_TOKEN>] [--output <file.json>] [CATEGORY ...]\n\n"
              << "Options:\n"
              << "  --token <MET_TOKEN>   MET Malaysia API token (or set MET_API_TOKEN env var)\n"
              << "  --output <file.json>  Output JSON path (default: met_locations.json)\n"
              << "  CATEGORY ...          One or more categories (default: STATE DISTRICT TOWN TOURISTDEST)\n";
}

}  // namespace

int main(int argc, char* argv[]) {
    std::string token;
    if (const char* env_token = std::getenv("MET_API_TOKEN")) {
        token = env_token;
    }
    token = "e9b69c5b2e2d37c9aa171851dc8a5923d0216e5f";
    std::string output_path = "met_locations.json";
    std::vector<std::string> categories;

    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--help" || arg == "-h") {
            print_usage(argv[0]);
            return 0;
        } else if (arg == "--token" && i + 1 < argc) {
            token = argv[++i];
        } else if (arg == "--output" && i + 1 < argc) {
            output_path = argv[++i];
        } else if (!arg.empty() && arg[0] == '-') {
            std::cerr << "Unknown option: " << arg << "\n";
            print_usage(argv[0]);
            return 1;
        } else {
            categories.push_back(arg);
        }
    }

    if (token.empty()) {
        std::cerr << "Error: Missing API token. Set MET_API_TOKEN or pass --token <MET_TOKEN>.\n";
        return 1;
    }

    if (categories.empty()) {
        categories = {"STATE", "DISTRICT", "TOWN", "TOURISTDEST"};
    }

    if (curl_global_init(CURL_GLOBAL_DEFAULT) != CURLE_OK) {
        std::cerr << "Error: curl_global_init() failed.\n";
        return 1;
    }

    json all_results = json::array();
    std::map<std::string, size_t> counts_by_category;

    try {
        for (const auto& category : categories) {
            std::cout << "Querying category: " << category << "...\n";
            auto items = fetch_category_locations(category, token);
            counts_by_category[category] = items.size();
            for (auto& item : items) {
                all_results.push_back(std::move(item));
            }
        }
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << "\n";
        curl_global_cleanup();
        return 1;
    }

    curl_global_cleanup();

    json compiled = {
        {"metadata", {
            {"source", "https://api.met.gov.my/v2.1/locations"},
            {"total_count", all_results.size()},
            {"counts_by_category", counts_by_category}
        }},
        {"results", all_results}
    };

    std::ofstream out_file(output_path);
    if (!out_file.is_open()) {
        std::cerr << "Error: Could not open output file: " << output_path << "\n";
        return 1;
    }

    out_file << compiled.dump(4) << "\n";
    out_file.close();

    std::cout << "Saved " << all_results.size() << " locations to " << output_path << "\n";
    return 0;
}