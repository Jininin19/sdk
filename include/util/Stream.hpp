#ifndef HA3_STREAM_H_
#define HA3_STREAM_H_

#include <cstdint>
#include <alibabacloud/Model.hpp>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

namespace AlibabaCloud {

class IStream;
class OStream;

class Stream {
public:
  virtual ~Stream() {}

  static Bytes readAsBytes(std::shared_ptr<IStream> raw);

  static std::string readAsString(std::shared_ptr<IStream> raw);

  static nlohmann::json readAsJSON(std::shared_ptr<IStream> raw);

  static std::shared_ptr<IStream> readFromFilePath(const std::string &path);

  static std::shared_ptr<IStream> readFromBytes(Bytes &raw);
  
  static std::shared_ptr<IStream> readFromString(const std::string &raw);

  static std::shared_ptr<IStream> toReadable(const std::string &raw);

  static std::shared_ptr<IStream> toReadable(const Bytes &raw);

  static std::shared_ptr<IStream> toReadable(const Json &raw);

  static std::shared_ptr<OStream> toWritable(const std::string &raw);

  static std::shared_ptr<OStream> toWritable(const Bytes &raw);
  
  static void reset(std::shared_ptr<Stream> raw);

private:
 static std::string cleanString(const std::string& str);
};

class IStream : public Stream {
public:
  /**
   * @brief Read the data from stream
   * @param buffer The buffer storing data to be read.
   * @param expectSizeThe size of the data expected to be read.
   * @return The actual size of data read. If return 0, it indicates that the
   * stream has been fully read.
   */
  virtual std::shared_ptr<IStream> clone() const = 0;
  virtual size_t read(char *buffer, size_t expectSize) = 0;
  virtual bool isFinished() const = 0;
  virtual ~IStream() {}
};

class ISStream : public IStream, protected std::istringstream {
public:
  ISStream() = default;
  // ISStream(ISStream &&) = default;
  virtual std::shared_ptr<IStream> clone() const override {
    // 使用拷贝构造函数创建新的ISStream实例
    return std::make_shared<ISStream>(*this);
  }

  ISStream(std::istringstream &&obj) : std::istringstream(std::move(obj)) {}
  ISStream(const std::string &obj) : std::istringstream(obj) {}

    ISStream(const ISStream& other) {
    // 保存原始流的读取位置
    std::streampos originalPos = const_cast<ISStream&>(other).tellg();
    
    // 将读取位置重置到开始
    const_cast<ISStream&>(other).seekg(0);
    
    // 读取所有内容
    std::ostringstream oss;
    oss << other.rdbuf();
    std::string content = oss.str();
    
    // 恢复原始流的读取位置
    const_cast<ISStream&>(other).seekg(originalPos);
    
    // 初始化当前流
    std::istringstream tempStream(content);
    std::istringstream::swap(tempStream);
  }
  ISStream(std::string &&obj) : std::istringstream(std::move(obj)) {}
  ISStream(const Bytes &obj)
      : std::istringstream(std::string(obj.begin(), obj.end())) {}
  ISStream(const Json &obj) {
    if (obj.is_string()) {
      std::istringstream::operator=(std::istringstream(obj.get<std::string>()));
    } else if (obj.is_binary()) {
      const auto &bytes = obj.get<Bytes>();
      std::istringstream::operator=(
          std::istringstream(std::string(bytes.begin(), bytes.end())));
    } else {
      std::istringstream::operator=(std::istringstream(obj.dump()));
    }
  }

  virtual ~ISStream() = default;

  ISStream &operator=(std::istringstream &&obj) {
    if (this == &obj)
      return *this;
    std::istringstream::operator=(std::move(obj));
    return *this;
  }

  ISStream(ISStream&& other) noexcept {
    std::istringstream::swap(other);
  }

// 移动赋值运算符
  ISStream& operator=(ISStream&& other) noexcept {
    if (this != &other) {
      std::istringstream::swap(other);
    }
    return *this;
  }

  virtual size_t read(char *buffer, size_t expectSize) override;

  virtual bool isFinished() const override {
    return eof();
  }
};

class IFStream : public IStream, protected std::ifstream {
public:
  IFStream() : m_openmode(std::ios_base::in) {}

  IFStream(const std::string& filepath, std::ios_base::openmode mode = std::ios_base::in)
      : std::ifstream(filepath, mode), m_filepath(filepath), m_openmode(mode) {
  }

  IFStream(const char* filepath, std::ios_base::openmode mode = std::ios_base::in)
      : std::ifstream(filepath, mode), m_filepath(filepath), m_openmode(mode) {
  }
  virtual std::shared_ptr<IStream> clone() const override {
    // 使用拷贝构造函数创建新的IFStream实例
    return std::make_shared<IFStream>(*this);
  }
  // 深拷贝构造函数
  IFStream(const IFStream& other)
      : std::ifstream(), m_filepath(other.m_filepath), m_openmode(other.m_openmode) {

    if (!m_filepath.empty()) {
      this->open(m_filepath, m_openmode);

      if (this->is_open() && other.is_open()) {
        // 使用 const_cast 来调用 tellg()
        auto pos = const_cast<IFStream&>(other).tellg();
        if (pos != std::streampos(-1)) {
          this->seekg(pos);
        }
        // 获取状态也需要 const_cast
        this->clear(const_cast<IFStream&>(other).rdstate());
      }
    }
  }

  IFStream(IFStream&& other) noexcept
      : std::ifstream(std::move(other)),
        m_filepath(std::move(other.m_filepath)),
        m_openmode(other.m_openmode) {
  }

  // 深拷贝赋值操作符
  IFStream& operator=(const IFStream& other) {
    if (this == &other) {
      return *this;
    }

    if (this->is_open()) {
      this->close();
    }

    m_filepath = other.m_filepath;
    m_openmode = other.m_openmode;

    if (!m_filepath.empty()) {
      this->open(m_filepath, m_openmode);

      if (this->is_open() && other.is_open()) {
        auto pos = const_cast<IFStream&>(other).tellg();
        if (pos != std::streampos(-1)) {
          this->seekg(pos);
        }
        this->clear(const_cast<IFStream&>(other).rdstate());
      }
    }
    return *this;
  }

  IFStream& operator=(IFStream&& other) noexcept {
    if (this != &other) {
      if (this->is_open()) {
        this->close();
      }

      std::ifstream::operator=(std::move(other));
      m_filepath = std::move(other.m_filepath);
      m_openmode = other.m_openmode;
    }
    return *this;
  }

  virtual ~IFStream() {}

  virtual size_t read(char *buffer, size_t expectSize) override;

  virtual bool isFinished() const override {
    return eof();
  }

private:
  std::string m_filepath;
  std::ios_base::openmode m_openmode;
};


  class OStream : public Stream {
public:
  virtual ~OStream(){};
  /**
   * @brief Write the data to stream.
   * @param buffer The buffer storing the data to be written.
   * @param expectSize The expect size of data to be written.
   * @return The actual size of data written. If return 0, it indicates that the
   * stream has been fully written.
   */
  virtual size_t write(char *buffer, size_t expectSize) = 0;
};

class OSStream : public OStream, protected std::ostringstream {
public:
  OSStream() = default;
  OSStream(std::ostringstream &&obj) : std::ostringstream(std::move(obj)) {}
  virtual ~OSStream() {}

  OSStream &operator=(std::ostringstream &&obj) {
    if (this == &obj)
      return *this;
    std::ostringstream::operator=(std::move(obj));
    return *this;
  }

  virtual size_t write(char *buffer, size_t expectSize) override;
};

class OFStream : public OStream, public std::ofstream {
public:
  OFStream() = default;
  OFStream(std::ofstream &&obj) : std::ofstream(std::move(obj)) {}
  virtual ~OFStream() {}

  OFStream &operator=(std::ofstream &&obj) {
    if (this == &obj)
      return *this;
    std::ofstream::operator=(std::move(obj));
    return *this;
  }

  virtual size_t write(char *buffer, size_t expectSize) override {
    std::ofstream::write(buffer, static_cast<std::streamsize>(expectSize));
    return expectSize;
  }
};

class IOStream : public IStream, public OStream {
public:
  virtual ~IOStream() {}
};

inline Bytes Stream::readAsBytes(std::shared_ptr<IStream> raw) {
  if (!raw) return Bytes();

  Bytes result;
  char buffer[1024];
  size_t bytesRead;
  while ((bytesRead = raw->read(buffer, sizeof(buffer))) > 0) {
      result.insert(result.end(), buffer, buffer + bytesRead);
  }
  return result;
}

inline std::string Stream::readAsString(std::shared_ptr<IStream> raw) {
  if (!raw) return "";

  std::ostringstream oss;
  char buffer[1024];
  size_t bytesRead;
  while ((bytesRead = raw->read(buffer, sizeof(buffer))) > 0) {
      oss.write(buffer, bytesRead);
  }
  return cleanString(oss.str());
}

inline nlohmann::json Stream::readAsJSON(std::shared_ptr<IStream> raw){
  std::string str = readAsString(raw);
  return nlohmann::json::parse(str);
}

inline std::shared_ptr<IStream> Stream::readFromFilePath(const std::string &path){
  return std::shared_ptr<IStream>(
          new IFStream(path, std::ios::binary));
}

inline std::shared_ptr<IStream> Stream::readFromBytes(Bytes &raw) {
  std::string s(raw.begin(), raw.end());
  auto p = new ISStream(std::istringstream(std::move(s)));
  return std::shared_ptr<IStream>(p);
}

inline std::shared_ptr<IStream> Stream::readFromString(const std::string &raw) {
  auto p = new ISStream(std::istringstream(raw));
  return std::shared_ptr<IStream>(p);
}

inline std::shared_ptr<IStream> Stream::toReadable(const std::string &raw) {
  return std::make_shared<ISStream>(raw);
}

inline std::shared_ptr<IStream> Stream::toReadable(const Bytes &raw) {
  return std::make_shared<ISStream>(std::string(raw.begin(), raw.end()));
}

inline std::shared_ptr<IStream> Stream::toReadable(const Json &raw) {
  // 直接使用JSON的dump方法创建流，而不是先转为字符串再转义
  return std::make_shared<ISStream>(raw);
}

inline std::shared_ptr<OStream> Stream::toWritable(const std::string &raw) {
  return std::make_shared<OSStream>(std::ostringstream(raw));
}

inline std::shared_ptr<OStream> Stream::toWritable(const Bytes &raw) {
  return std::make_shared<OSStream>(std::ostringstream(std::string(raw.begin(), raw.end())));
}

inline void Stream::reset(std::shared_ptr<Stream> raw) {
  if (raw == nullptr)
      return;
  auto fs = dynamic_cast<std::basic_istream<char> *>(raw.get());
  if (fs) {
      fs->seekg(0);
      return;
  }
}

inline std::string Stream::cleanString(const std::string& str) {
  std::string cleaned = str;
  cleaned.erase(std::remove_if(cleaned.begin(), cleaned.end(),
                                [](unsigned char c) { return !std::isprint(c); }),
                cleaned.end());
  return cleaned;
}

inline size_t ISStream::read(char *buffer, size_t expectSize) {
  std::istringstream::read(buffer, static_cast<std::streamsize>(expectSize));
  return static_cast<size_t>(std::istringstream::gcount());
}

inline size_t IFStream::read(char *buffer, size_t expectSize) {
  std::ifstream::read(buffer, static_cast<std::streamsize>(expectSize));
  return static_cast<size_t>(std::ifstream::gcount());
}

inline size_t OSStream::write(char *buffer, size_t expectSize) {
  std::ostringstream::write(buffer, static_cast<std::streamsize>(expectSize));
  return expectSize;
}

} // namespace AlibabaCloud

namespace nlohmann {
  template <>
  struct adl_serializer<std::shared_ptr<AlibabaCloud::IStream>> {
    static void to_json(json &j, const std::shared_ptr<AlibabaCloud::IStream> &body) {
      j = reinterpret_cast<uintptr_t>(body.get());
    }

    static std::shared_ptr<AlibabaCloud::IStream> from_json(const json &j) {
      if (j.is_number_unsigned()) {
        AlibabaCloud::IStream *ptr = reinterpret_cast<AlibabaCloud::IStream *>(j.get<uintptr_t>());
        if (auto* isStreamPtr = dynamic_cast<AlibabaCloud::ISStream*>(ptr)) {
           return std::static_pointer_cast<AlibabaCloud::IStream>(
              std::make_shared<AlibabaCloud::ISStream>(*isStreamPtr));
        } else if (auto* ifStreamPtr = dynamic_cast<AlibabaCloud::IFStream*>(ptr)) {
           return std::static_pointer_cast<AlibabaCloud::IStream>(
              std::make_shared<AlibabaCloud::IFStream>(*ifStreamPtr));
        }
        return std::shared_ptr<AlibabaCloud::IStream>(ptr, [](AlibabaCloud::IStream* ptr) {
          if(ptr && ptr->isFinished()) {
            delete ptr;
          }
        });
      }
      return nullptr;
    }
  };

  template <>
  struct adl_serializer<std::shared_ptr<AlibabaCloud::OStream>> {
    static void to_json(json &j, const std::shared_ptr<AlibabaCloud::OStream> &body) {
      j = reinterpret_cast<uintptr_t>(body.get());
    }

    static std::shared_ptr<AlibabaCloud::OStream> from_json(const json &j) {
      if (j.is_number_unsigned()) {
        AlibabaCloud::OStream *ptr = reinterpret_cast<AlibabaCloud::OStream *>(j.get<uintptr_t>());
        return std::shared_ptr<AlibabaCloud::OStream>(ptr);
      }
      return nullptr;
    }
  };
}
#endif