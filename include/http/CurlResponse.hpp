#ifndef HA3_HTTP_MCULRESPONSE_H_
#define HA3_HTTP_MCULRESPONSE_H_

#include <atomic>
#include <condition_variable>
#include <util/Stream.hpp>
#include <alibabacloud/buffer/ContiguousBuffer.hpp>
#include <alibabacloud/buffer/RingBuffer.hpp>
#include <http/Curl.hpp>
#include <http/Header.hpp>
#include <http/ResponseBase.hpp>
#include <util/SpinLock.hpp>
#include <map>
#include <memory>
#include <numeric>
#include <sstream>
#include <string>
#include <mutex>

namespace AlibabaCloud {
namespace Http {

class CurlHttpClient;

class CurlResponseBody : public IOStream {

  friend class CurlHttpClient;
  friend class CurlResponse;

public:
  CurlResponseBody &operator=(const CurlResponseBody &) = default;
  CurlResponseBody &operator=(CurlResponseBody &&) = default;
  virtual std::shared_ptr<IStream> clone() const override {
    // CurlResponseBody 不应该被克隆，因为它是与特定的 CURL 句柄关联的
    // 抛出异常或者返回 nullptr
    throw std::runtime_error("CurlResponseBody does not support cloning");
  }
  virtual ~CurlResponseBody() {
      done_ = true;
      streamCV_.notify_all();
    
      // 清理资源
      client_ = nullptr;
      easyHandle_ = nullptr;
  }

  size_t maxSize() const { return maxSize_; }

  size_t readableSize() const { return readableSize_; }

  virtual size_t read(char *buffer, size_t expectSize) override;

  virtual bool isFinished() const override {
    if (done_ && readableSize_ == 0) {
      return true;
    }
    return false;
  };

  virtual size_t write(char *buffer, size_t expectSize) override;

  //void waitForDone();

  bool done() const { return done_; }
  bool ready() const { return ready_; }
  void setReady(bool ready) { ready_ = ready; }

  bool fetch();
  void setEasyHandle(CURL* handle) { easyHandle_ = handle; }
  size_t addReadableSize(size_t size) { readableSize_ += size; return readableSize_;}

  void setClient(CurlHttpClient *client) { client_ = client; }
  void notifyStream() { streamCV_.notify_one(); }

  enum { MAX_SIZE = 8000 };

  std::atomic<size_t> maxSize_ = {MAX_SIZE};
  std::atomic<bool> done_ = {false};
  std::atomic<bool> ready_ = {false};

  std::condition_variable doneCV_;
  std::atomic<size_t> readableSize_ = {0};
  std::condition_variable streamCV_;
  Lock::SpinLock bufferlock_;
  Buffer::RingBuffer buffer_;
  CurlHttpClient *client_ = nullptr;
  CURL *easyHandle_ = nullptr;
};

class CurlResponse : public ResponseBase {
  friend class CurlHttpClient;
public:
  CurlResponse() = default;
  CurlResponse(const CurlResponse &other) = default;
  virtual ~CurlResponse() =default;

  CurlResponse &setHeader(const Header &header) {
    header_ = header;
    return *this;
  }
  CurlResponse &setHeader(Header &&header) {
    header_ = std::move(header);
    return *this;
  }

  CurlResponse &operator=(const CurlResponse &) = default;
  CurlResponse &operator=(CurlResponse &&) = default;

  virtual std::shared_ptr<CurlResponseBody> body() const { return body_; };
  virtual void setBody(std::shared_ptr<CurlResponseBody> body) {
    body_ = body;
  }
  

protected:
  std::shared_ptr<CurlResponseBody> body_ = nullptr;
};

inline size_t CurlResponseBody::read(char *buffer, size_t expectSize) {
  // 直接从缓冲区读取数据，无需锁保护
  if (readableSize_ == 0) 
    return 0;
    
  size_t realSize = std::min(expectSize, readableSize_.load());
  realSize = buffer_.read(buffer, realSize);
  readableSize_ -= realSize;
  return realSize;
}

inline bool CurlResponseBody::fetch() {
  if (!easyHandle_ || !client_)
    return false;
  return true;
}

inline size_t CurlResponseBody::write(char *buffer, size_t expectSize) {
  // 直接写入数据，无需锁保护
  size_t written = buffer_.write(buffer, expectSize);
  readableSize_ += written;
  return written;
}

 struct CurlStorage {
  public:
    CURL *easyHandle;
    std::shared_ptr<IStream> reqBody;
    curl_slist *reqHeader;
    std::shared_ptr<AlibabaCloud::Http::CurlResponse> resp;
  };
   bool setResponseReady(CurlStorage *curlStorage) {
    curl_slist_free_all(curlStorage->reqHeader);
    curlStorage->reqHeader = nullptr;
    curlStorage->reqBody = nullptr;

    long responseCode;
    curl_easy_getinfo(curlStorage->easyHandle, CURLINFO_RESPONSE_CODE,
                      &responseCode);
    curlStorage->resp->setStatusCode(responseCode);
    curlStorage->resp->body()->setReady(true);
    return true;
  }

   size_t recvBody(char *buffer, size_t size, size_t nmemb, void *userdata) {
    auto curlStorage = static_cast<CurlStorage *>(userdata);
    auto body = curlStorage->resp->body();
    if (!body)
      return 0;
    if (body->readableSize() >= body->maxSize()) {
      return CURL_WRITEFUNC_PAUSE;
    }
    auto expectSize = size * nmemb;
    auto realSize = body->write(buffer, expectSize);
    body->streamCV_.notify_one();

    if (!body->ready()) {
      setResponseReady(curlStorage);
    }

    return realSize;
  }

} // namespace Http
} // namespace AlibabaCloud

namespace nlohmann {
template <>
struct adl_serializer<std::shared_ptr<AlibabaCloud::Http::CurlResponseBody>> {
  static void to_json(json &j, const std::shared_ptr<AlibabaCloud::Http::CurlResponseBody> &body) {
    j = reinterpret_cast<uintptr_t>(body.get());
  }

  static std::shared_ptr<AlibabaCloud::Http::CurlResponseBody> from_json(const json &j) {
     if (j.is_number_unsigned()) {  // 修复条件判断
      AlibabaCloud::Http::CurlResponseBody *ptr = reinterpret_cast<AlibabaCloud::Http::CurlResponseBody *>(j.get<uintptr_t>());
      return std::shared_ptr<AlibabaCloud::Http::CurlResponseBody>(ptr);
    }
    return nullptr;
  }
};

template <>
struct adl_serializer<std::shared_ptr<AlibabaCloud::Http::CurlResponse>> {
  static void to_json(json &j, const std::shared_ptr<AlibabaCloud::Http::CurlResponse> &body) {
    j = reinterpret_cast<uintptr_t>(body.get());
  }

  static std::shared_ptr<AlibabaCloud::Http::CurlResponse> from_json(const json &j) {
    if(j.is_number_unsigned()){
     AlibabaCloud::Http::CurlResponse *ptr = reinterpret_cast<AlibabaCloud::Http::CurlResponse *>(j.get<uintptr_t>());
      return std::make_shared<AlibabaCloud::Http::CurlResponse>(*ptr);
    }
    return nullptr;
  }
};
}

#endif // HA3_HTTP_MCULRESPONSE_H_
