#ifndef HA3_HTTP_REQUEST_H_
#define HA3_HTTP_REQUEST_H_

#include <util/Stream.hpp>
#include <http/Header.hpp>
#include <http/Query.hpp>
#include <http/URL.hpp>
#include <iostream>
#include <memory>
#include <string>
#include <algorithm>
#include <cctype>

namespace AlibabaCloud {
namespace Http {

class Request {
public:
  enum class Method {
    GET,
    POST,
    HEAD,
    PUT,
    DELETE,
    TRACE,
    CONNECT,
    OPTIONS,
    PATCH,
  };

  Request() = default;
  Request(const std::string &url) : url_(url) {}
  Request(const URL &url) : url_(url) {}
  ~Request() = default;

  Request(const Request& other) :
      url_(other.url_),
      method_(other.method_),
      header_(other.header_),
      body_(other.body_ ? other.body_->clone(): nullptr) {
    if (other.body_) {
      //std::cout << "Original request body exists" << std::endl;
      if (body_) {
        //std::cout << "Copied request body created successfully" << std::endl;
      } else {
        std::cout << "Failed to create copy of request body" << std::endl;
      }
    }
  }

  Request &operator=(Request &&) = default;
  Request &operator=(const Request &) = default;

  const URL &url() const { return url_; }
  URL &url() { return url_; }

  std::string method() const {
    switch (method_) {
    case Method::GET:    return "GET";
    case Method::POST:   return "POST";
    case Method::HEAD:   return "HEAD";
    case Method::PUT:    return "PUT";
    case Method::DELETE: return "DELETE";
    case Method::TRACE:  return "TRACE";
    case Method::CONNECT:return "CONNECT";
    case Method::OPTIONS:return "OPTIONS";
    case Method::PATCH:  return "PATCH";
    default:             return "";
    }
  }

  Request &setMethod(Method method) {
    method_ = method;
    return *this;
  }

  Request &setMethod(const std::string &method) {
    std::string upper = method;
    std::transform(upper.begin(), upper.end(), upper.begin(),
                   [](char c) { return toupper(c); });
    if (upper == "GET") {
      method_ = Method::GET;
    } else if (upper == "POST") {
      method_ = Method::POST;
    } else if (upper == "HEAD") {
      method_ = Method::HEAD;
    } else if (upper == "PUT") {
      method_ = Method::PUT;
    } else if (upper == "DELETE") {
      method_ = Method::DELETE;
    } else if (upper == "TRACE") {
      method_ = Method::TRACE;
    } else if (upper == "CONNECT") {
      method_ = Method::CONNECT;
    } else if (upper == "OPTIONS") {
      method_ = Method::OPTIONS;
    } else if (upper == "PATCH") {
      method_ = Method::PATCH;
    }
    // TODO: error method
    return *this;
  }

  const Query &query() const { return url_.query(); }
  Query &query() { return url_.query(); }
  Request &setQuery(const Query &query) {
    url_.setQuery(query);
    return *this;
  }
  Request &setQuery(Query &&query) {
    url_.setQuery(std::move(query));
    return *this;
  }

  void addQuery(std::string key, std::string value) {
    url_.query().emplace(key, value);
  }

  std::string header(const std::string key) const {
    auto it = header_.find(key);
    if (it != header_.end())
      return it->second;
    return "";
  }
  const Header &header() const { return header_; }
  Header &header() { return header_; }

  const Header &headers() const { return header_; }
  Header &headers() { return header_; }

  Request &setHeader(const Header &header) {
    header_ = header;
    return *this;
  }
  Request &setHeader(Header &&header) {
    header_ = std::move(header);
    return *this;
  }

  Request &setHeaders(Header &&header) {
    header_ = std::move(header);
    return *this;
  }

  Request &setHeaders(const Header &header) {
    header_ = header;
    return *this;
  }

  void addHeader(std::string key, std::string value) {
    header_[key] = value;
  }

  std::shared_ptr<IStream> body() const { return body_; }
  Request &setBody(std::shared_ptr<IStream> body) {
    body_ = body;
    return *this;
  }

  template <typename T>
  Request &setBody(T &&obj) {
    auto p = new ISStream(std::forward<T>(obj));
    body_ = std::shared_ptr<IStream>(p);
    return *this;
  }

  // New methods to access protocol and path
  std::string getProtocol() const { return url_.scheme(); }
  void setProtocol(const std::string &protocol) { url_.setScheme(protocol); }

  std::string getPathname() const { return url_.pathName(); }
  void setPathname(const std::string &path) { url_.setPathName(path); }

protected:
  URL url_;
  Method method_ = Method::GET;
  Header header_;
  std::shared_ptr<IStream> body_;
};

} // namespace Http
} // namespace AlibabaCloud

// nlohmann JSON 序列化模板
namespace nlohmann {
  template <>
  struct adl_serializer<std::shared_ptr<AlibabaCloud::Http::Request>> {
    static void to_json(json &j, const std::shared_ptr<AlibabaCloud::Http::Request> &body) {
      j = reinterpret_cast<uintptr_t>(body.get());
    }

    static std::shared_ptr<AlibabaCloud::Http::Request> from_json(const json &j) {
      if (j.is_null()) {
        AlibabaCloud::Http::Request *ptr = reinterpret_cast<AlibabaCloud::Http::Request *>(j.get<uintptr_t>());
        return std::make_shared<AlibabaCloud::Http::Request>(*ptr);
      }
      return nullptr;
    }
  };
}

#endif
