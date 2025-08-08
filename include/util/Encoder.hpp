#ifndef HA3_ENCODE_ENCODER_H_
#define HA3_ENCODE_ENCODER_H_

#include <algorithm>
#include <cstdint>
#include <util/String.hpp>
#include <util/Base64.hpp>
#include <http/Query.hpp>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace AlibabaCloud {
namespace Encode {
class Encoder {
public:
  static std::string urlEncode(const std::string &raw) {
    return Http::Query::encode(raw);
  }

  static std::string percentEncode(const std::string &raw) {
    return Http::Query::encode(raw);
  }

  static std::string pathEncode(const std::string &path) {
    if (path.empty() || path == "/")
      return path;
    std::string ret;
    for (const auto &val : String::split(path, "/")) {
      ret += percentEncode(val) + '/';
    }
    ret.pop_back();
    return ret;
  }
  static std::string toString(const Bytes &bytes){
    return std::string(bytes.begin(), bytes.end());
  }


  static std::string base64EncodeToString(const Bytes &bytes) {
    return Base64::encode(bytes.begin(), bytes.end());
  }

  static Bytes base64Decode(const std::string &src) {
    return Base64::decode(src.begin(), src.end());
  }
};

} // namespace Encode

} // namespace AlibabaCloud

#endif