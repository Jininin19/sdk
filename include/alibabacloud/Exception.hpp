#ifndef ALIBABACLOUD_EXCEPTIONS_HPP
#define ALIBABACLOUD_EXCEPTIONS_HPP

#include <string>
#include <exception>
#include <nlohmann/json.hpp>
#include <alibabacloud/Model.hpp>

using Json = nlohmann::json;

namespace AlibabaCloud {

// Base Exception Class
class Exception : public std::exception {
public:
    Exception() = default;
    explicit Exception(const std::string &msg) : msg_(msg) {}
    explicit Exception(std::string &&msg) : msg_(std::move(msg)) {}
    Exception(const Exception &) = default;
    Exception(Exception &&) = default;
    virtual ~Exception() = default;

    Exception& operator=(const Exception &) = default;
    Exception& operator=(Exception &&) = default;

    virtual const char* what() const noexcept override {
        return msg_.c_str();
    }

    // JSON serialization
    friend void to_json(Json& j, const Exception& ex) {
        j = Json{
            {"message", ex.msg_},
            {"name", ex.name_},
            {"code", ex.code_},
            {"retry_after", ex.retry_after_}
        };
    }

    // JSON deserialization
    friend void from_json(const Json& j, Exception& ex) {
        if (j.contains("message") && j["message"].is_string()) {
            j.at("message").get_to(ex.msg_);
        }
        if (j.contains("name") && j["name"].is_string()) {
            j.at("name").get_to(ex.name_);
        }
        if (j.contains("code") && j["code"].is_string()) {
            j.at("code").get_to(ex.code_);
        }
        if (j.contains("retry_after") && j["retry_after"].is_number_integer()) {
            j.at("retry_after").get_to(ex.retry_after_);
        }
    }

    const std::string& message() const { return msg_; }
    const std::string& name() const { return name_; }
    const std::string& code() const { return code_; }
    int retryAfter() const { return retry_after_; }

protected:
    std::string msg_;
    std::string name_ = "Exception";
    std::string code_;
    int retry_after_ = 0;
};

// ValidateException
class ValidateException : public Exception {
public:
    ValidateException() = default;
    ValidateException(const std::string& code, const std::string& msg)
        : Exception(code + ": " + msg) {
        code_ = code;
    }
    virtual ~ValidateException() = default;
};

// ResponseException
class ResponseException : public Exception {
public:
    ResponseException() = default;
    explicit ResponseException(const Json& obj) {
        from_json(obj, *this);
        msg_ = "SDKError:\n   StatusCode: " + std::to_string(status_code_) +
               ", Code: " + code_ +
               ", Message: " + msg_;
    }

    virtual ~ResponseException() = default;

     // JSON serialization
    friend void to_json(Json& j, const ResponseException& ex) {
        j = Json{
            {"statusCode", ex.status_code_},
            {"code", ex.code_},
            {"message", ex.msg_},
            {"retryAfter", ex.retry_after_},
            {"description", ex.description_},
            {"accessDeniedDetail", ex.access_denied_detail_}
        };
    }

    // JSON deserialization
    friend void from_json(const Json& j, ResponseException& obj) {
        if (j.contains("statusCode") && j["statusCode"].is_number_integer()) {
            j.at("statusCode").get_to(obj.status_code_);
        }
        if (j.contains("code") && j["code"].is_string()) {
            j.at("code").get_to(obj.code_);
        }
        if (j.contains("message") && j["message"].is_string()) {
            j.at("message").get_to(obj.msg_);
        }
        if (j.contains("retryAfter") && j["retryAfter"].is_number_integer()) {
            j.at("retryAfter").get_to(obj.retry_after_);
        }
        if (j.contains("description") && j["description"].is_string()) {
            j.at("description").get_to(obj.description_);
        }
        if (j.contains("accessDeniedDetail") && j["accessDeniedDetail"].is_string()) {
            j.at("accessDeniedDetail").get_to(obj.access_denied_detail_);
        }

        obj.name_ = "ResponseException";
    }

    int statusCode() const { return status_code_; }
    int retryAfter() const { return retry_after_; }
    const std::string& code() const { return code_; }
    const std::string& message() const { return msg_; }
    const std::string& description() const { return description_; }
    const std::string& accessDeniedDetail() const { return access_denied_detail_; }

private:
    int status_code_ = 0;
    std::string code_;
    std::string description_;
    std::string access_denied_detail_;
};

// RequiredArgumentException
class RequiredArgumentException : public Exception {
public:
    explicit RequiredArgumentException(const std::string& arg)
        : Exception("Required argument: " + arg), arg_(arg) {
        name_ = "RequiredArgumentException";
    }

    const char* what() const noexcept override {
        return msg_.c_str();
    }

private:
    std::string arg_;
};

// RetryError
class RetryError : public std::exception {
public:
    explicit RetryError(const std::string& message)
        : message_(message), name_("RetryError") {}

    const char* what() const noexcept override {
        return message_.c_str();
    }

    const std::string& name() const { return name_; }

private:
    std::string message_;
    std::string name_;
};

} // namespace AlibabaCloud

#endif // HA3_EXCEPTIONS_HPP