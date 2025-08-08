#ifndef HA3_HTTP_FORM_H_
#define HA3_HTTP_FORM_H_

#include <http/FileField.hpp>
#include <curl/curl.h>
#include <util/Stream.hpp>
#include <string>
#include <util/String.hpp>
#include <memory>

namespace AlibabaCloud {
namespace Http {

class Form {
public:
  /**
   * @brief Encode the string into application/x-www-form-urlencoded format
   * @ref https://en.wikipedia.org/wiki/URL_encoding
   * @ref https://datatracker.ietf.org/doc/html/rfc3986
   */
  static inline std::string encode(const std::string &content) {
    auto ret = Query::encode(content);
    return String::replace(ret, "%20", "+");
  }


  static inline std::string toFormString(const Json &val) {
    if (val.empty() || val.is_null()) {
      return "";
    }
    std::stringstream tmp;
    for (const auto &el : val.items()) {
      tmp << Http::Query::encode(el.key()) << " = "
          << Http::Query::encode(el.value().is_string()
                                     ? el.value().get<std::string>()
                                     : el.value().dump())
          << "&";
    }
    std::string formstring = tmp.str();
    formstring.pop_back();
    return formstring;
  }

  static inline std::shared_ptr<IStream> toFileForm(const Json &form,
                                                const std::string &boundary) {
    auto p = std::make_shared<FileFormStream>(form);
    return std::shared_ptr<IStream>(p);
  }
};

} // namespace Http
} // namespace AlibabaCloud

#endif // HA3_HTTP_FORM_H_
