#ifndef ALIBABACLOUD_UTILS_HPP_
#define ALIBABACLOUD_UTILS_HPP_

#include <nlohmann/json.hpp>
#include <memory>
#include <type_traits>
#include <stdexcept>
#include <string>
#include <iostream>
#include <sstream>
#include <vector>
#include <cstdint>

namespace AlibabaCloud {
    class Exception;
    class ValidateException;
}

#define HA3_PTR_TO_JSON(key, attr)                                       \
  if (obj.attr) {                                                              \
    j[#key] = *(obj.attr);                                                     \
  }

#define HA3_TO_JSON(key, attr) j[#key] = obj.attr;

#define HA3_ANY_TO_JSON(key, attr)                                       \
  if (!obj.attr.is_null()) {                                                   \
    j[#key] = obj.attr;                                                        \
  }

#define HA3_PTR_FROM_JSON(key, attr)                                     \
  if (j.count(#key)) {                                                         \
    if (j[#key].is_null()) {                                                   \
      obj.attr = nullptr;                                                      \
    } else {                                                                   \
      using Type = std::remove_reference<decltype(*obj.attr)>::type;           \
      obj.attr = std::make_shared<Type>(j[#key].template get<Type>());                  \
    }                                                                          \
  }

#define HA3_ANY_FROM_JSON(key, attr)                                     \
  if (j.count(#key)) {                                                         \
    obj.attr = j[#key];                                                        \
  }

#define HA3_FROM_JSON(key, attr)                                         \
  if (j.count(#key)) {                                                         \
    if (j[#key].is_null()) {                                                  \
      obj.attr = decltype(obj.attr)();                                         \
    } else {                                                                   \
      obj.attr =                                                               \
          j[#key].get<std::remove_reference<decltype(obj.attr)>::type>();      \
    }                                                                          \
  }

#define HA3_PTR_SET_VALUE(attr, value)                                   \
  if (this->attr) {                                                            \
    *this->attr = (value);                                                           \
  } else {                                                                     \
    this->attr =                                                                     \
        std::make_shared<std::remove_reference<decltype(*this->attr)>::type>(  \
            (value));                                                          \
  }                                                                            \
  return *this;

#define HA3_PTR_SET_RVALUE(attr, value)                                  \
  if (this->attr) {                                                            \
    *this->attr = std::move(value);                                                  \
  } else {                                                                     \
    this->attr =                                                               \
        std::make_shared<std::remove_reference<decltype(*this->attr)>::type>(  \
            std::move(value));                                                 \
  }                                                                            \
  return *this;

#define HA3_PTR_GET_DEFAULT(attr, ...)                                   \
  if (this->attr) {                                                            \
    return *this->attr;                                                              \
  }                                                                            \
  return __VA_ARGS__;

  #define HA3_PTR_GET(attr, ...)                                          \
  if (this->attr) {                                                            \
    return *attr;                                                              \
  }                                                                            \
  return __VA_ARGS__();

#define HA3_PTR_GET_CONST(attr, ...)                                     \
  static const  __VA_ARGS__ empty;                                             \
  if (this->attr) {                                                            \
    return *attr;                                                              \
  }                                                                            \
  return empty;

#define HA3_GET(attr) return this->attr;

#define HA3_SET_VALUE(attr, value)                                       \
  this->attr = value;                                                          \
  return *this;

#define HA3_SET_RVALUE(attr, value)                                      \
  this->attr = std::move(value);                                               \
  return *this;

#define HA3_VALIDATE_REQUIRED(attr)                                      \
  if (this->attr == nullptr) {                                                 \
    throw ValidateException("RequiredValidateError",                \
                                       #attr " is required.");                 \
  }

#define HA3_VALIDATE_MAX_LENGTH(attr, length)                            \
  if (this->attr != nullptr) {                                                 \
    auto size = this->attr->size();                                            \
    if (size > (length)) {                                                     \
      throw ValidateException("MaxLengthValidateError",             \
                                         #attr " is exceed max-length: " +     \
                                             std::to_string((length)));        \
    }                                                                          \
  }

#define HA3_VALIDATE_MIN_LENGTH(attr, length)                            \
  if (this->attr != nullptr) {                                                 \
    auto size = this->attr->size();                                            \
    if (size < (length)) {                                                     \
      throw ValidateException("MaxLengthValidateError",             \
                                         #attr " is exceed max-length: " +     \
                                             std::to_string((length)));        \
    }                                                                          \
  }

#define HA3_VALIDATE_MAXIMUM(attr, val)                                  \
  if (this->attr != nullptr) {                                                 \
    const auto &value = this->attr;                                            \
    if (value > (val)) {                                                       \
      throw ValidateException("MaximumValidateError",               \
                                         #attr " cannot be greater than " +    \
                                             std::to_string((val)));           \
    }                                                                          \
  }

#define HA3_VALIDATE_MINIMUM(attr, val)                                  \
  if (this->attr != nullptr) {                                                 \
    const auto &value = *(this->attr);                                         \
    if (value < (val)) {                                                       \
      throw ValidateException("MinimumValidateError",               \
                                         #attr " cannot be less than " +       \
                                             std::to_string((val)));           \
    }                                                                          \
  }
#define HA3_PTR_GET(attr, ...)                                          \
  if (this->attr) {                                                            \
    return *attr;                                                              \
  }                                                                            \
  return __VA_ARGS__();

#define HA3_PTR_GET_CONST(attr, ...)                                     \
  static const  __VA_ARGS__ empty;                                             \
  if (this->attr) {                                                            \
    return *attr;                                                              \
  }                                                                            \
  return empty;

#define HA3_GET(attr) return this->attr;

#define HA3_SET_VALUE(attr, value)                                       \
  this->attr = value;                                                          \
  return *this;

#define HA3_SET_RVALUE(attr, value)                                      \
  this->attr = std::move(value);                                               \
  return *this;

#define HA3_VALIDATE_REQUIRED(attr)                                      \
  if (this->attr == nullptr) {                                                 \
    throw ValidateException("RequiredValidateError",                \
                                       #attr " is required.");                 \
  }

#define HA3_VALIDATE_MAX_LENGTH(attr, length)                            \
  if (this->attr != nullptr) {                                                 \
    auto size = this->attr->size();                                            \
    if (size > (length)) {                                                     \
      throw ValidateException("MaxLengthValidateError",             \
                                         #attr " is exceed max-length: " +     \
                                             std::to_string((length)));        \
    }                                                                          \
  }

#define HA3_VALIDATE_MIN_LENGTH(attr, length)                            \
  if (this->attr != nullptr) {                                                 \
    auto size = this->attr->size();                                            \
    if (size < (length)) {                                                     \
      throw ValidateException("MaxLengthValidateError",             \
                                         #attr " is exceed max-length: " +     \
                                             std::to_string((length)));        \
    }                                                                          \
  }

#define HA3_VALIDATE_MAXIMUM(attr, val)                                  \
  if (this->attr != nullptr) {                                                 \
    const auto &value = this->attr;                                            \
    if (value > (val)) {                                                       \
      throw ValidateException("MaximumValidateError",               \
                                         #attr " cannot be greater than " +    \
                                             std::to_string((val)));           \
    }                                                                          \
  }

#define HA3_VALIDATE_MINIMUM(attr, val)                                  \
  if (this->attr != nullptr) {                                                 \
    const auto &value = *(this->attr);                                         \
    if (value < (val)) {                                                       \
      throw ValidateException("MinimumValidateError",               \
                                         #attr " cannot be less than " +       \
                                             std::to_string((val)));           \
    }                                                                          \
  }

  #define HA3_VALIDATE_PATTERN(attr, val)                                  \
  if (this->attr != nullptr) {                                                 \
    const auto &value = *(this->attr);                                         \
    std::regex pattern(val, std::regex::icase);                                \
    if (!regex_search(value, pattern)) {                                       \
      throw ValidateException("PatternValidateError",               \
                                         #attr " is not match " +              \
                                             std::to_string((val)));           \
    }                                                                          \
  }
  template<typename T>
  void appendToStream(std::ostringstream& oss, T&& arg) {
    oss << arg;
  }

  template<typename First, typename... Args>
  void appendToStream(std::ostringstream& oss, First&& first, Args&&... args) {
    oss << first;
    appendToStream(oss, std::forward<Args>(args)...);
  }

  template<typename... Args>
  std::string stringTemplate(Args&&... args) {
    std::ostringstream oss;
    appendToStream(oss, std::forward<Args>(args)...);
    return oss.str();
  }

  #define HA3_STRING_TEMPLATE(...) stringTemplate(__VA_ARGS__)

namespace AlibabaCloud {
using Json = nlohmann::json;
using Bytes = nlohmann::json::binary_t;
class Model {
public:
  // ~Model() {}
  virtual void validate() const = 0;
  virtual Json toMap() const = 0;
  virtual void fromMap(const Json &) = 0;
  virtual bool empty() const = 0;
};

} // namespace AlibabaCloud

#endif // ALIBABACLOUD_UTILS_HPP_