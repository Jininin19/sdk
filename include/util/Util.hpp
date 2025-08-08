#ifndef HA3_UTIL_H_
#define HA3_UTIL_H_

#include <boost/any.hpp>
#include <boost/chrono.hpp>
#include <boost/thread/thread.hpp>
#include <boost/uuid/uuid.hpp>
#include <boost/uuid/uuid_generators.hpp>
#include <boost/uuid/uuid_io.hpp>
#include <ctime>
#include <alibabacloud/Model.hpp>
#include <iostream>
#include <map>
#include <vector>

using namespace std;

namespace nlohmann {
    template <>
    struct adl_serializer<boost::any> {
        static void to_json(json& j, const boost::any& any_val) {
            if (any_val.empty()) {
                j = nullptr;
                return;
            }
            
            // 注意：boost::any 的类型信息在运行时才能确定
            // 这里需要处理项目中实际使用的类型
            const std::type_info& ti = any_val.type();
            
            try {
                if (ti == typeid(std::string)) {
                    j = boost::any_cast<std::string>(any_val);
                } else if (ti == typeid(int)) {
                    j = boost::any_cast<int>(any_val);
                } else if (ti == typeid(double)) {
                    j = boost::any_cast<double>(any_val);
                } else if (ti == typeid(bool)) {
                    j = boost::any_cast<bool>(any_val);
                } else if (ti == typeid(nullptr_t)) {
                    j = nullptr;
                } else {
                    // 对于不支持的类型，默认转换为字符串表示
                    j = boost::any_cast<std::string>(any_val);
                }
            } catch (const boost::bad_any_cast&) {
                // 类型转换失败时，设为 null
                j = nullptr;
            }
        }

        static void from_json(const json& j, boost::any& any_val) {
            // 从 JSON 转换回 boost::any
            if (j.is_null()) {
                any_val = nullptr;
            } else if (j.is_boolean()) {
                any_val = j.get<bool>();
            } else if (j.is_number_integer()) {
                any_val = j.get<int>();
            } else if (j.is_number_float()) {
                any_val = j.get<double>();
            } else if (j.is_string()) {
                any_val = j.get<std::string>();
            } else {
                // 对于复杂类型，默认设为字符串
                any_val = j.dump();
            }
        }
    };
}

namespace AlibabaCloud_Util {
inline std::string os_name() {
#ifdef _WIN32
  return "Windows32";
#elif _WIN64
  return "Windows64";
#elif __APPLE__ || __MACH__
  return "MacOS";
#elif __linux__
  return "Linux";
#elif __FreeBSD__
  return "FreeBSD";
#elif __unix || __unix__
  return "Unix";
#else
  return "Other";
#endif
}

class Client {
public:
  /************************** helper **************************/
  static string getNonce() {
    boost::uuids::uuid uid = boost::uuids::random_generator()();
    return boost::uuids::to_string(uid);
  }

  static string getDateUTCString() {
    char buf[80];
    time_t t = time(nullptr);
    std::strftime(buf, sizeof buf, "%a, %d %b %Y %H:%M:%S GMT", gmtime(&t));
    return buf;
  }

  static string getUserAgent(const shared_ptr<string> &userAgent) {
    string ua = !userAgent ? "" : *userAgent;
    string _default_user_agent("AlibabaCloud OS/" + os_name() + " HA3DSL/1");
    if (ua.empty()) {
      return _default_user_agent;
    }
    ua = _default_user_agent + ua;
    return ua;
  }

  static inline void sleep(const shared_ptr<int> &millisecond) {
    int m = !millisecond ? 0 : *millisecond;
    boost::this_thread::sleep_for(boost::chrono::milliseconds(m));
  }

  static void validateModel(const shared_ptr<AlibabaCloud::Model> &m) {
    m->validate();
  }

  /************************** default **************************/
  static string defaultString(const shared_ptr<string> &real,
                              const shared_ptr<string> &default_) {
    return real ? *real : *default_;
  }

  static int defaultNumber(const shared_ptr<int> &real,
                           const shared_ptr<int> &default_) {
    return real ? *real : *default_;
  }

  /************************** parse **************************/
  static map<string, string>
  stringifyMapValue(const shared_ptr<map<string, boost::any>> &m) {
    map<string, string> result;
    if (!m) return result;
    for (const auto &kv : *m) {
      result[kv.first] = boost::any_cast<string>(kv.second);
    }
    return result;
  }

  static map<string, boost::any>
  anyifyMapValue(const shared_ptr<map<string, string>> &m) {
    map<string, boost::any> result;
    if (!m) return result;
    for (const auto &kv : *m) {
      result[kv.first] = boost::any(kv.second);
    }
    return result;
  }

  inline static map<string, boost::any> toMap(
      const shared_ptr<AlibabaCloud::Model> &in) {
    if (!in) {
      return map<string, boost::any>();
    }
    return in->toMap();
  }

  static vector<uint8_t> toBytes(const shared_ptr<string> &val) {
    vector<uint8_t> result;
    if (val) {
      for (char c : *val) {
        result.push_back(static_cast<uint8_t>(c));
      }
    }
    return result;
  }

  static string toString(const shared_ptr<vector<uint8_t>> &val) {
    string result;
    if (val) {
      for (uint8_t c : *val) {
        result += static_cast<char>(c);
      }
    }
    return result;
  }

  template<class TP>
  static inline vector<map<string, boost::any>> toArray(const shared_ptr<void> &input) {
    shared_ptr<TP> vec_ptr = static_pointer_cast<TP>(input);
    vector<map<string, boost::any>> result;
    for (auto &model : *vec_ptr) {
      map<string, boost::any> m = model.toMap();
      result.push_back(m);
    }
    return result;
  };

  static string toFormString(shared_ptr<map<string, boost::any>> val) {
    string result;
    if (!val) return result;
    for (const auto &kv : *val) {
      if (!result.empty()) result += "&";
      result += kv.first + "=" + boost::any_cast<string>(kv.second);
    }
    return result;
  }

  static string toJSONString(const boost::any &value) {
    // Placeholder implementation
    return boost::any_cast<string>(value);
  }

  static boost::any parseJSON(const shared_ptr<string> &val) {
    return boost::any(*val);
  }

  /************************** assert **************************/
  template<class Tp>
  static inline bool isUnset(const boost::any &value) {
    if (typeid(shared_ptr<boost::any>) == value.type()) {
      shared_ptr<boost::any> val_ptr = boost::any_cast<shared_ptr<boost::any>>(value);
      return !val_ptr || val_ptr->empty();
    }

    if (typeid(shared_ptr<Tp>) == value.type()) {
      return !boost::any_cast<shared_ptr<Tp>>(value);
    }

    return value.empty();
  };

  static inline bool empty(const shared_ptr<string> &val) {
    return !val || val->empty();
  }

  static inline bool equalString(const shared_ptr<string> &val1,
                                 const shared_ptr<string> &val2) {
    return val1 && val2 && *val1 == *val2;
  }

  static inline bool equalNumber(const shared_ptr<int> &val1,
                                 const shared_ptr<int> &val2) {
    return val1 && val2 && *val1 == *val2;
  }

  static inline bool assertAsBoolean(const boost::any &value) {
    return boost::any_cast<bool>(value);
  }

  static inline string assertAsString(const boost::any &value) {
    return boost::any_cast<string>(value);
  }

  static inline vector<uint8_t> assertAsBytes(const boost::any &value) {
    return boost::any_cast<vector<uint8_t>>(value);
  }

  static inline int assertAsNumber(const boost::any &value) {
    return boost::any_cast<int>(value);
  }

  static inline int assertAsInteger(const boost::any &value) {
    return boost::any_cast<int>(value);
  }

  static inline map<string, boost::any> assertAsMap(const boost::any &value) {
    return boost::any_cast<map<string, boost::any>>(value);
  }

  static inline bool is2xx(const shared_ptr<int> &code) {
    return code && *code >= 200 && *code < 300;
  }

  static inline bool is3xx(const shared_ptr<int> &code) {
    return code && *code >= 300 && *code < 400;
  }

  static inline bool is4xx(const shared_ptr<int> &code) {
    return code && *code >= 400 && *code < 500;
  }

  static inline bool is5xx(const shared_ptr<int> &code) {
    return code && *code >= 500 && *code < 600;
  }

  Client(){};
  ~Client(){};
};
} // namespace AlibabaCloud_Util

#endif
