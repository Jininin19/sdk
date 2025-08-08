#ifndef HA3_HTTP_QUERY_H_
#define HA3_HTTP_QUERY_H_

//#include <alibabacloud/Model.hpp>
#include <initializer_list>
#include <unordered_set>
#include <map>
#include <string>

namespace AlibabaCloud {
namespace Http {
class Query : public std::map<std::string, std::string> {
  friend void to_json(Json &j, const Query &obj) {
    j = std::map<std::string, std::string>(obj);
  }
  friend void from_json(const Json &j, Query &obj) {
    obj = j.get<std::map<std::string, std::string>>();
  }

public:
  Query() = default;
  Query(const Query &) = default;
  Query(Query &&) = default;
  Query(const std::string &content);
  Query(const char *);
  Query(const std::map<std::string, std::string> &obj)
      : std::map<std::string, std::string>(obj) {}
  Query(std::map<std::string, std::string> &&obj)
      : std::map<std::string, std::string>(std::move(obj)) {}
  Query(std::initializer_list<std::pair<std::string, std::string>> list)
      : std::map<std::string, std::string>(list.begin(), list.end()) {}

  Query &operator=(const Query &) = default;
  Query &operator=(Query &&) = default;
  using std::map<std::string, std::string>::operator=;
 
  static std::string encode(const std::string &content,
                            const std::string &safe = "-_.~");
  static std::string decode(const std::string &content);
  operator std::string() const;

private:
    inline static int hexVal(char c) {
    if ('0' <= c && c <= '9')
        return c - '0';
    else if ('a' <= c && c <= 'f')
        return c - 'a' + 10;
    else if ('A' <= c && c <= 'F')
        return c - 'A' + 10;
    else
        return -1;
    }
    inline static bool isHexChar(char c) {
    return ('0' <= c && c <= '9') || ('a' <= c && c <= 'f') ||
            ('A' <= c && c <= 'F');
    }
};

Query::Query(const std::string &content) {
  std::string::size_type startPos = 0;
  while (startPos < content.length()) {
    std::size_t endPos = content.find('&', startPos);
    if (endPos == std::string::npos)
      endPos = content.length();
    std::size_t equalPos = content.find('=', startPos);
    if (equalPos == std::string::npos) {
      this->emplace(content.substr(startPos), "");
      return;
    } else if (equalPos > endPos) {
      this->emplace(content.substr(startPos, endPos - startPos), "");
      startPos = endPos + 1;
      continue;
    }
    this->emplace(content.substr(startPos, equalPos - startPos),
                  content.substr(equalPos + 1, endPos - equalPos - 1));
    startPos = endPos + 1;
  }
}
Query::Query(const char* content) : Query(std::string(content)) {
}
std::string Query::encode(const std::string &content, const std::string &safe) {
  static const char table[] = "0123456789ABCDEF";
  std::unordered_set<char> s(safe.begin(), safe.end());
  std::string ret;
  for (auto c : content) {
    if (isalnum(c) || s.count(c))
      ret.push_back(c);
    else {
      ret.push_back('%');
      ret.push_back(table[(c >> 4) & 0xf]);
      ret.push_back(table[c & 0xf]);
    }
  }
  return ret;
}

std::string Query::decode(const std::string &content) {
  std::string ret;
  for (size_t i = 0; i < content.size();) {
    auto c = content[i];
    if (c == '%' && isHexChar(content[i + 1]) && isHexChar(content[i + 2])) {
      ret.push_back((hexVal(content[i + 1]) << 4) | (hexVal(content[i + 2])));
      i += 3;
    } else {
      ret.push_back(c);
      ++i;
    }
  }
  return ret;
}

// operator std::string 实现
Query::operator std::string() const {
  std::string ret;
  for (const auto &p : *this) {
    ret += encode(p.first) + '=' + encode(p.second) + '&';
  }
  if (!ret.empty())
    ret.pop_back();  // 移除末尾的 '&'
  return ret;
}


} // namespace Http
} // namespace AlibabaCloud

#endif