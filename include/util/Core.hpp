#ifndef HA3_CORE_H_
#define HA3_CORE_H_

#include <chrono>
#include <condition_variable>
#include <curl/curl.h>
#include <util/Stream.hpp>
#include <http/CurlHttpClient.hpp>
#include <http/CurlResponse.hpp>
#include <http/Request.hpp>
#include <http/URL.hpp>
//#include <util/Retry.hpp>
#include <alibabacloud/Model.hpp>
#include <fstream>
#include <future>
#include <memory>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#ifdef _WIN32
#include <Windows.h>
#include <objbase.h>
#else
//#include <uuid/uuid.h>
#endif
namespace AlibabaCloud {
namespace Policy {
    class RetryOptions;
    class RetryPolicyContext;
    class BackoffPolicy;
}
}

namespace AlibabaCloud {

namespace Http {
class CurlHttpClient;
} // namespace Http
}//namespace AlibabaCloud
// // Forward declaration for Exception
// namespace AlibabaCloud {
// class Exception;
// } // namespace AlibabaCloud
class Exception;
namespace AlibabaCloud {

struct Deleter {
  void operator()(Http::CurlHttpClient *ptr) {
    delete ptr;
    curl_global_cleanup();
  }
};

class Core {
public:
  static inline std::shared_ptr<Http::CurlResponse>
  doAction(Http::Request &request, CURL* handle,const Json &runtime = {}) {
    static auto client = []() {
      curl_global_init(CURL_GLOBAL_ALL);
      auto ret = std::unique_ptr<Http::CurlHttpClient, Deleter>(
          new Http::CurlHttpClient());
      return ret;
    }();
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
        std::cerr << "Core::Request body is not ISStream type: " << typeid(*(request.body())).name() << std::endl;
      }
    } else {
      std::cerr << "Core::Request body is null" << std::endl;
    }
    auto &header = request.header();
    auto &url = request.url();
    if (url.host().empty()) {
      auto it = header.find("host");
      if (it != header.end()) {
        url.setHost(it->second);
      }
    }
    if (url.scheme().empty()) {
      url.setScheme("https");
    }
    return client->makeRequest(request, handle,runtime);
  }

  template <typename T, typename... Args>
  static inline void merge_helper(Json &result, const T &arg, const Args &...args) {
    result.update(Json(arg));
    merge_helper(result, args...);
  }

  template <typename... Args>
  static inline Json merge(const Json &arg, const Args &...args) {
    Json result = arg;
    merge_helper(result, args...);
    return result;
  }

private:
  static inline void merge_helper(Json &) {} // 递归终止条件
};

// Global functions 


inline void sleep(int millisecond) {
  std::this_thread::sleep_for(std::chrono::milliseconds(millisecond));
}

inline Json defaultVal(const Json& a, const Json& b) {
  if (a.is_null()) {
    return b;
  }
  switch(a.type()) {
  case Json::value_t::string:
    return a.get<std::string>().empty() ? b : a;
  case Json::value_t::boolean:
    return !a.get<bool>() ? b : a;
  case Json::value_t::number_integer:
    return a.get<int>() == 0 ? b : a;
  case Json::value_t::number_unsigned:
    return a.get<unsigned int>() == 0 ? b : a;
  case Json::value_t::number_float:
    return a.get<float>() == 0.0 ? b : a;
  case Json::value_t::binary:
    return a.get_binary().empty() ? b : a;
  case Json::value_t::object:
  case Json::value_t::array:
    return a.empty() ? b : a;
  default:
    return b;
  }
  return a;
}

template <typename T>
inline bool isNull(const T& value) {
  return false;
}

template <typename T>
inline bool isNull(T* const & ptr) {
  return ptr == nullptr;
}

template <>
inline bool isNull<std::nullptr_t>(const std::nullptr_t&) {
  return true;
}

inline bool allowRetry(const AlibabaCloud::Policy::RetryOptions& options, const AlibabaCloud::Policy::RetryPolicyContext& ctx) {
  if (ctx.retriesAttempted() == 0) {
    return true;
  }
  if (!options.isRetryable()) {
    return false;
  }
  int retriesAttempted = ctx.retriesAttempted();
  std::shared_ptr<Exception> ex = ctx.exception();

  auto noRetryConditions = options.noRetryCondition();
  for (const auto& condition : noRetryConditions) {
    if (std::find(condition.exception().begin(), condition.exception().end(), ex->name()) != condition.exception().end() ||
        std::find(condition.errorCode().begin(), condition.errorCode().end(), ex->code()) != condition.errorCode().end()) {
      return false;
    }
  }

  auto retryConditions = options.retryCondition();
  for (const auto& condition : retryConditions) {
    if (std::find(condition.exception().begin(), condition.exception().end(), ex->name()) == condition.exception().end() &&
        std::find(condition.errorCode().begin(), condition.errorCode().end(), ex->code()) == condition.errorCode().end()) {
      continue;
    }

    if (retriesAttempted >= condition.maxAttempts()) {
      return false;
    }
    return true;
  }

  return false;
}

inline int getBackoffTime(const AlibabaCloud::Policy::RetryOptions& options, const AlibabaCloud::Policy::RetryPolicyContext& ctx) {
  std::shared_ptr<Exception> ex = ctx.exception();
  auto conditions = options.retryCondition();

  for (const auto& condition : conditions) {
    if (std::find(condition.exception().begin(), condition.exception().end(), ex->name()) == condition.exception().end() &&
        std::find(condition.errorCode().begin(), condition.errorCode().end(), ex->code()) == condition.errorCode().end()) {
      continue;
    }

    int maxDelay = (condition.maxDelay() > 0) ? condition.maxDelay() : 120 * 1000;
    int retryAfter = ex->retryAfter();

    if (retryAfter > 0) {
      return std::min(retryAfter, maxDelay);
    }

    if (!condition.backoff()) {
      return 100;
    }

    BackoffPolicy* strategy = condition.backoff().get();
    if (strategy) {
      return std::min(strategy->getDelayTime(ctx), maxDelay);
    }

    return 100;
  }

  return 100;
}
}

#endif // HA3_CORE_H_
