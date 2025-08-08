#ifndef ALIBABACLOUD_HTTP_CURLHTTPCLIENT_HPP
#define ALIBABACLOUD_HTTP_CURLHTTPCLIENT_HPP

#include <atomic>
#include <condition_variable>
#include <http/Runtime.hpp>
#include <http/Curl.hpp>
#include <http/Request.hpp>
#include <http/ConnectionPool.hpp>
#include <list>
#include <memory>
#include <mutex>
#include <thread>
#include <unordered_map>
#include <util/SpinLock.hpp>

namespace AlibabaCloud {
namespace Http {

class CurlHttpClient {

public:
  CurlHttpClient() {}
  ~CurlHttpClient() {

  }

std::shared_ptr<CurlResponse>
makeRequest(const Request &request,CURL* easyHandle,const Json &options = {}) {
  if (!easyHandle) {
    return nullptr;
  }
  if (!options.is_null()) {
    if (options.value("ignoreSSL", false)) {
      curl_easy_setopt(easyHandle, CURLOPT_SSL_VERIFYPEER, 0L);
      curl_easy_setopt(easyHandle, CURLOPT_SSL_VERIFYHOST, 0L);
    } else {
      curl_easy_setopt(easyHandle, CURLOPT_SSL_VERIFYPEER, 1L);
      curl_easy_setopt(easyHandle, CURLOPT_SSL_VERIFYHOST, 1L);
    }
    auto connectTimeout = options.value("connectTimeout", 5000L);
    if (connectTimeout > 0) {
      curl_easy_setopt(easyHandle, CURLOPT_CONNECTTIMEOUT_MS, connectTimeout);
    }
    long readTimeout = options.value("readTimeout", 0L);
    if (readTimeout > 0) {
      curl_easy_setopt(easyHandle, CURLOPT_TIMEOUT_MS, readTimeout);
    }
    std::string httpProxy = options.value("httpProxy", "");
    if (!httpProxy.empty()) {
      curl_easy_setopt(easyHandle, CURLOPT_PROXYTYPE, CURLPROXY_HTTP);
      AlibabaCloud::Http::setCurlProxy(easyHandle, httpProxy);
    }
    std::string httpsProxy = options.value("httpsProxy", "");
    if (!httpsProxy.empty()) {
      curl_easy_setopt(easyHandle, CURLOPT_PROXYTYPE, CURLPROXY_HTTPS);
      AlibabaCloud::Http::setCurlProxy(easyHandle, httpsProxy);
    }
    std::string noProxy = options.value("noProxy", "");
    if (!noProxy.empty()) {
      curl_easy_setopt(easyHandle, CURLOPT_NOPROXY, noProxy.c_str());
    }
  }

  if (nullptr != getenv("DEBUG")) {
    curl_easy_setopt(easyHandle, CURLOPT_VERBOSE, 1L);
    curl_easy_setopt(easyHandle, CURLOPT_DEBUGFUNCTION, AlibabaCloud::Http::debugFunction);
  }

  curl_easy_setopt(easyHandle, CURLOPT_CUSTOMREQUEST, request.method().c_str());
  curl_easy_setopt(easyHandle, CURLOPT_URL,
                   static_cast<std::string>(request.url()).c_str());

    if (request.body()) {
    
    // 如果是ISStream类型，尝试读取内容
    if (auto inputStream = std::dynamic_pointer_cast<ISStream>(request.body())) {
      // 克隆流以避免修改原始流
      auto clonedStream = inputStream->clone();
      
      // 读取所有数据
      std::ostringstream oss;
      char buffer[1024];
      size_t bytesRead;
      while ((bytesRead = clonedStream->read(buffer, sizeof(buffer))) > 0) {
        oss.write(buffer, bytesRead);
      }
      
      std::string bodyContent = oss.str();
    } else {
      std::cerr << "HttpClient::Request body is not ISStream type: " << typeid(*(request.body())).name() << std::endl;
    }
  } else {
    std::cerr << "HttpClient::Request body is null" << std::endl;
  }

  AlibabaCloud::Http::setCurlRequestBody(easyHandle, request.body());
  auto curlStorage = std::shared_ptr<CurlStorage>(new CurlStorage{
      .easyHandle = easyHandle,
      .reqBody = request.body(),
      .reqHeader =AlibabaCloud::Http::setCurlHeader(easyHandle, request.header()),
      .resp = std::make_shared<CurlResponse>()});
  // 创建响应对象
  auto &resp = curlStorage->resp;
  auto body = std::make_shared<CurlResponseBody>();
  body->setEasyHandle(easyHandle);
  body->setClient(this);
  resp->setBody(body);
  
  // 设置请求头
  auto reqHeader = AlibabaCloud::Http::setCurlHeader(easyHandle, request.header());
  
  // 设置回调函数
  curl_easy_setopt(easyHandle, CURLOPT_HEADERDATA, &(resp->headers()));
  curl_easy_setopt(easyHandle, CURLOPT_HEADERFUNCTION, AlibabaCloud::Http::writeHeader);
  
  curl_easy_setopt(easyHandle, CURLOPT_WRITEDATA, curlStorage.get());
  curl_easy_setopt(easyHandle, CURLOPT_WRITEFUNCTION, AlibabaCloud::Http::recvBody);

  // 检查 curl 句柄状态
  CURLcode validateRes = curl_easy_setopt(easyHandle, CURLOPT_NOBODY, 0L);
  if (validateRes != CURLE_OK) {
    std::cerr << "curl_easy_setopt validation failed before perform: " << curl_easy_strerror(validateRes) << std::endl;
  }

  // 执行同步请求
  CURLcode res = curl_easy_perform(easyHandle);
  
  // 清理资源
  curl_slist_free_all(reqHeader);

  //重置连接状态
  curl_easy_reset(easyHandle);
  
  if (res != CURLE_OK) {
     std::cerr<<"curl_easy_perform() failed"<<std::endl;
    if (res == CURLE_OPERATION_TIMEDOUT) {
      std::cerr << "Operation timed out - check network connectivity and server availability" << std::endl;
    }
    
    // 处理错误情况
    if (nullptr != getenv("DEBUG")) {
      std::cerr<<"curl_easy_perform() failed: "<<curl_easy_strerror(res) << std::endl;
    }
    return nullptr;
  }
 
  // 获取响应码
  long responseCode;
  curl_easy_getinfo(easyHandle, CURLINFO_RESPONSE_CODE, &responseCode);
  resp->setStatusCode(responseCode);
  resp->body()->setReady(true);
  
  return resp;
}


protected:
  enum { WAIT_MS = 2000 };


    static  size_t recvBody(char *buffer, size_t size, size_t nmemb, void *userdata) {
    auto curlStorage = static_cast<CurlStorage *>(userdata);
    auto body = curlStorage->resp->body();
    //auto body = static_cast<CurlResponseBody *>(userdata);
    if (!body)
      return 0;
    if (body->readableSize() >= body->maxSize()) {
      return CURL_WRITEFUNC_PAUSE;
    }
    auto expectSize = size * nmemb;
    auto realSize = body->write(buffer, expectSize);
    //body->readableSize_ += realSize;
    body->streamCV_.notify_one();

    if (!body->ready()) {
      setResponseReady(curlStorage);
    }

    return realSize;
  }

  
};

} // namespace Http
} // namespace AlibabaCloud
#endif
