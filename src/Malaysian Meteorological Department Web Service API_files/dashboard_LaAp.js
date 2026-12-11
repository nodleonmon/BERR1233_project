var csrf_token;

function get_csrf() {
    $.each($("input[name='csrfmiddlewaretoken']"), function(i, v) {
        csrf_token = v.value;
        return false;
    });
}

function form_handler(e) {
    e.preventDefault();
    var myform = $("#chgpasswd-form");
    var myurl = myform.attr("action");
    var oldpass = myform.find("input[name='oldpass']").val();
    var pass1 = myform.find("input[name='pass1']").val();
    var pass2 = myform.find("input[name='pass2']").val();
    if (pass1 != pass2) {
        $("#chgpasswd-msg").addClass("alert alert-danger");
        $("#chgpasswd-msg").text("Your password verification failed.");
        return false;
    }
    if (oldpass == pass1) {
        $("#chgpasswd-msg").addClass("alert alert-danger");
        $("#chgpasswd-msg").text("New password is exactly the same as the old.");
        return false;
    }
    if (pass1.length < 5) {
        $("#chgpasswd-msg").addClass("alert alert-danger");
        $("#chgpasswd-msg").text("Your password is too short.");
        return false;
    }
    get_csrf();
    var payload = {
        csrfmiddlewaretoken: csrf_token, oldpassword: oldpass, password: pass1
    };
    $.post(
        myurl, payload,
        function (data, txtstatus, ajx) {
            if (txtstatus == 'success') {
                if (data.status) {
                    $("#chgpasswd-form")[0].reset();
                    $("#chgpasswd-msg").removeClass("alert alert-danger");
                    $("#chgpasswd-msg").addClass("alert alert-success");
                    $("#chgpasswd-msg").text("Your password has been changed.");
                } else {
                    $("#chgpasswd-form")[0].reset();
                    $("#chgpasswd-msg").addClass("alert alert-danger");
                    $("#chgpasswd-msg").text(data.errmsg);
                }
            }
        }, 'json'
    );
    return false;
}

$(document).ready(function () {
    $("#chgpasswd-btn").click(form_handler);
    $("#chgpasswd-form").submit(form_handler);
});
