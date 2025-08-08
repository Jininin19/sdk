//#include <alibabacloud/Model.hpp>
#include <alibabacloud/HA3.hpp>
#include <http/ConnectionPool.hpp>
#include <map>
#include <alibabacloud/Util.hpp>
#include <util/Util.hpp>
#include <alibabacloud/Exception.hpp>
#include <string>
#include <sstream>

using namespace std;
using namespace AlibabaCloud::HA3::Models;

using Ha3UtilClient = AlibabaCloud::HA3::Util::Client;
using json = nlohmann::json;
namespace AlibabaCloud
{
namespace HA3
{
struct Deleter {
  void operator()(Http::CurlHttpClient *ptr) {
    delete ptr;
    curl_global_cleanup();
  }
};
Client::Client(Models::Config &config){
  if (config.empty()) {
    throw ResponseException(Json({
      {"code" , "Parx x x x xameterMissing"},
      {"message" , "'config' can not be unset"}
    }));
  }

  if (!config.hasEndpoint() && config.endpoint() != "") {
    throw ResponseException(Json({
      {"code" , "ParameterMissing"},
      {"message" , "'config.endpoint' can not be unset"}
    }));
  }

  if ((!config.hasAccessUserName() || config.accessUserName() == "") || 
    (!config.hasAccessPassWord() || config.accessPassWord() == "")) {
    throw ResponseException(Json({
      {"code" , "ParameterMissing"},
      {"message" , "'config.accessUserName' and 'config.accessPassWord' can not be unset"}
    }));
  }
  this->_credential = getRealmSignStr(config.accessUserName(), config.accessPassWord());
  cout<<"crediential: "<<this->_credential<<endl;
  this->_endpoint = getEndpoint(config.endpoint());
  this->_instanceId = config.instanceId();
  this->_protocol = config.protocol();
  this->_userAgent = config.userAgent();
  this->_domainsuffix = "ha.aliyuncs.com";
  this->_runtimeOptions = config.runtimeOptions();
  this->_connectionPool = std::shared_ptr<HA3::CurlConnectionPool>(&CurlConnectionPool::GetInstance(), [](HA3::CurlConnectionPool*) {/* no-op deleter */});

   if (config.hasRuntimeOptions()) {
    auto runtime = config.runtimeOptions();
    if (runtime.hasMaxIdleConns()) {
      this->_connectionPool->SetMaxIdleConnections(runtime.maxIdleConns());
    }

    if (runtime.hasKeepAliveTime()) {
       this->_connectionPool->SetKeepAliveTime(runtime.keepAliveTime());
    }
  }
  cout<<"connection max idle"<<this->_connectionPool->GetMaxIdleConnections();
}


json Client::_request(const string &method, const string &pathname, const json &query, const map<string, string> &headers, const json &body, const RuntimeOptions &runtime) {
  Models::RuntimeOptions runtime_(Json({
    {"timeouted", "retry"},
    {"readTimeout", runtime.readTimeout()},
    {"connectTimeout", runtime.connectTimeout()},
    {"httpsProxy", runtime.httpsProxy()},
    {"noProxy", runtime.noProxy()},
    {"maxIdleConns", runtime.maxIdleConns()},
    {"retry", json({
      {"retryable" , runtime.autoretry()},
      {"maxAttempts" , runtime.maxAttempts()}
    })},
    {"backoff", json({
      {"policy" , runtime.backoffPolicy()},
      {"period" , runtime.backoffPeriod()}
    })},
    {"ignoreSSL", runtime.ignoreSSL()}
    }));

  shared_ptr<Http::Request> _lastRequest = nullptr;
  shared_ptr<Http::CurlResponse> _lastResponse = nullptr;
  Exception _lastException;
  int _retriesAttempted = 0;
  Policy::RetryPolicyContext _context;
  _context.setRetriesAttempted(_retriesAttempted);

  while (AlibabaCloud::allowRetry(runtime_.retryOptions(), _context)) {
    if (_retriesAttempted > 0) {
      int _backoffTime = AlibabaCloud::getBackoffTime(runtime_.retryOptions(), _context);
      if (_backoffTime > 0) {
        sleep(_backoffTime);
      }
    }
    _retriesAttempted++;
    try {
      Http::Request request_ = Http::Request();
      request_.setProtocol( defaultVal(_protocol, "HTTP").get<std::string>());
      request_.setMethod(method);
      request_.setPathname(pathname);
      request_.setHeaders(Core::merge(Json({
          {"user-agent" , getUserAgent()},
          {"host" , defaultVal(_endpoint, HA3_STRING_TEMPLATE("" , _instanceId , "." , _domainsuffix)).get<std::string>()},
          {"authorization" , HA3_STRING_TEMPLATE("Basic " , _credential)},
          {"content-type" , "application/json; charset=utf-8"}
        }),
        headers
      ).get<map<string, string>>());
      for (const auto& pair : request_.headers()) {
        std::cout << pair.first << ": " << pair.second << std::endl;
      }
      if (!isNull(query)) {
	      auto newQuery=query;
        request_.setQuery(String::stringifyMapValue(newQuery));

        request_.addHeader("X-Opensearch-Request-ID", String::getNonce());
      }

      if (!isNull(body)) {
        request_.addHeader("X-Opensearch-Swift-Request-ID", String::getNonce());  
        bool isDeflate = false;
        auto it = request_.headers().find("Content-Encoding");
        if (it != request_.headers().end() && it->second == "deflate") {
            isDeflate = true;
        }
        std::string bodyString = Json(body).dump();
        if (isDeflate && (std::string::npos == pathname.find("actions/bulk"))) {
          Bytes compressed = Ha3UtilClient::deflateCompress(BytesUtil::from(json(body).dump(), "utf-8"));
          request_.setBody(Stream::toReadable(compressed));
        } else {
          request_.setBody(Stream::toReadable(Json(body).dump()));
        }
      }
      if (request_.body()) {
        if (auto inputStream = std::dynamic_pointer_cast<ISStream>(request_.body())) {
          auto clonedStream = inputStream->clone();
          std::ostringstream oss;
          char buffer[1024];
          size_t bytesRead;
          while ((bytesRead = clonedStream->read(buffer, sizeof(buffer))) > 0) {
            oss.write(buffer, bytesRead);
          }
          std::string content = oss.str();
        }
      }

      _lastRequest = make_shared<Http::Request>(request_);
      auto connection=_connectionPool->GetConnection(request_.url().host());
      auto curlHandle= connection->handle();
     
      //init global http client
      static auto client = []() {
      curl_global_init(CURL_GLOBAL_ALL);
      auto ret = std::unique_ptr<Http::CurlHttpClient, Deleter>(
          new Http::CurlHttpClient());
      return ret;
       }();
      auto &header = request_.header();
      auto &url = request_.url();
      if (url.host().empty()) {
        auto it = header.find("host");
        if (it != header.end()) {
          url.setHost(it->second);
        }
      }
      if (url.scheme().empty()) {
        url.setScheme("https");
      }
      auto response_ = client->makeRequest(request_, curlHandle, json({
          {"connectTimeout", runtime_.connectTimeout()},
          {"readTimeout", runtime_.readTimeout()},
          {"ignoreSSL", runtime_.ignoreSSL()}
      }));
      //释放连接到连接池
      _connectionPool->ReleaseConnection(connection);

      string objStr;
      try {
        objStr = Stream::readAsString(response_->body());
      } catch (const std::exception& e) {
          return json{{"errorMsg", std::string("Failed to parse response body: ") + e.what()},
          {"errorCode", HA3_STRING_TEMPLATE("" , response_->statusCode())}};
      }
     
      _lastResponse  = response_;
      if ((response_->statusCode() >= 400) && (response_->statusCode() < 600)) {
        throw ResponseException(json({
          {"errorMsg",objStr},
          {"errorCode" , HA3_STRING_TEMPLATE("" , response_->statusCode())}
        }));
      }
      
      return json({
        {"body" , objStr},
        {"headers" , response_->headers()},
        {"statusCode" , response_->statusCode()}
      });
    } catch (const Exception& ex) {
      _context = Policy::RetryPolicyContext();
      _context.setRetriesAttempted(_retriesAttempted);
      _context.setException(make_shared<Exception>(ex));
      _context.setLastResponse(_lastResponse);
      continue;
    }
  }

   throw *_context.exception();
}


/**
 * 如果用户传了实例id，则直接使用，否则从endpoint中解析实例id,
 */
string Client::getInstanceId(const Models::Config &config) {
  if (!!config.hasInstanceId() && (config.instanceId() != "")) {
    return config.instanceId();
  }
  vector<string> values;
  std::istringstream ss(this->_endpoint);
  std::string item;
  while (std::getline(ss, item, '.')) {
    if (!item.empty()) values.push_back(item);
  }
  if (values.empty()) {
    throw ResponseException(Json({
      {"code" , "InvalidEndpoint"},
      {"message" , "Unable to parse instance ID from endpoint: " + this->_endpoint}
    }));
  }
  string value = values.at(0);
  return value;
}

/**
 * 如果endpoint 配置以 http:// 或 https:// 开头，则去掉头部的 http:// 或 https://, 否则直接返回
 */
string Client::getEndpoint(const string &endpoint) {
  if (String::hasPrefix(endpoint, "http://")) {
    return String::replace(endpoint, "http://", "");
  }

  if (String::hasPrefix(endpoint, "https://")) {
    return String::replace(endpoint, "https://", "");
  }

  return endpoint;
}

/**
 * 设置Client UA 配置.
 */
void Client::setUserAgent(const string &userAgent) {
  this->_userAgent = userAgent;
}

/**
 * 添加Client UA 配置.
 */
void Client::appendUserAgent(const string &userAgent) {
  this->_userAgent = HA3_STRING_TEMPLATE("" , _userAgent , " " , userAgent);
}

/**
 * 获取Client 配置 UA 配置.
 */
string Client::getUserAgent() {
  string userAgent = String::getUserAgent(make_shared<string>(_userAgent));
  return userAgent;
}

/**
 * 计算用户请求识别特征, 遵循 Basic Auth 生成规范.
 */
string Client::getRealmSignStr(const string &accessUserName, const string &accessPassWord) {
  string accessUserNameStr = String::trim(accessUserName);
  string accessPassWordStr = String::trim(accessPassWord);
  string realmStr = HA3_STRING_TEMPLATE("" , accessUserNameStr , ":" , accessPassWordStr);
  Bytes realmBytes = BytesUtil::from(realmStr, "utf-8");
  return Encode::Encoder::base64EncodeToString(realmBytes);
}

/**
 * 向量查询
 */
SearchResponse Client::query(const QueryRequest &request) {
  map<string, string> headers = getHeadersFromRunTimeOption();
  return json(_request("POST", HA3_STRING_TEMPLATE("/vector-service/query"), nullptr, headers, json(request), _runtimeOptions)).get<SearchResponse>();
}

/**
 * 向量预测查询
 */
SearchResponse Client::inferenceQuery(const QueryRequest &request) {
  map<string, string> headers = getHeadersFromRunTimeOption();
  return json(_request("POST", HA3_STRING_TEMPLATE("/vector-service/inference-query"), nullptr, headers, json(request), _runtimeOptions)).get<SearchResponse>();
}

/**
 * 多namespace查询
 */
SearchResponse Client::multiQuery(const MultiQueryRequest &request) {
  map<string, string> headers = getHeadersFromRunTimeOption();
  return json(_request("POST", HA3_STRING_TEMPLATE("/vector-service/multi-query"), nullptr, headers, json(request), _runtimeOptions)).get<SearchResponse>();
}

/**
 * 查询数据
 */
SearchResponse Client::fetch(const FetchRequest &request) {
  map<string, string> headers = getHeadersFromRunTimeOption();
  return json(_request("POST", HA3_STRING_TEMPLATE("/vector-service/fetch"), nullptr, headers, json(request), _runtimeOptions)).get<SearchResponse>();
}

/**
 * 文本向量混合检索
 */
SearchResponse Client::search(const SearchRequest &request) {
  map<string, string> headers = getHeadersFromRunTimeOption();
  return json(_request("POST", HA3_STRING_TEMPLATE("/vector-service/search"), nullptr, headers, json(request), _runtimeOptions)).get<SearchResponse>();
}

/**
 * 向量引擎统计语法
 */
SearchResponse Client::aggregate(const AggregateRequest &request) {
  map<string, string> headers = getHeadersFromRunTimeOption();
  return json(_request("POST", HA3_STRING_TEMPLATE("/vector-service/aggregate"), nullptr, headers, json(request), _runtimeOptions)).get<SearchResponse>();
}

/**
 * 批量查询
 */
SearchResponse Client::batchQuery(const BatchRequest &request) {
  map<string, string> headers = getHeadersFromRunTimeOption();
  return json(_request("POST", HA3_STRING_TEMPLATE("/vector-service/batch-query"), nullptr, headers, json(request), _runtimeOptions)).get<SearchResponse>();
}

/**
 * 文档统计
 */
SearchResponse Client::stats(const string &tableName) {
  json body = json({
    {"tableName" , tableName}
  });
  map<string, string> headers = {};
  return json(_request("POST", HA3_STRING_TEMPLATE("/vector-service/stats"), nullptr, headers, body, _runtimeOptions)).get<SearchResponse>();
}

/**
 * 校验网络是否通畅
 * 检查vpc & 用户名密码配置是否正确
 */
SearchResponse Client::active() {
  map<string, string> headers = {};
  return json(_request("GET", HA3_STRING_TEMPLATE("/network/active"), nullptr, headers, nullptr, _runtimeOptions)).get<SearchResponse>();
}

/**
 * 支持新增、更新、删除 等操作，以及对应批量操作
 */
PushDocumentsResponse Client::pushDocuments(const string &dataSourceName, const string &keyField, const PushDocumentsRequest &request) {
  map<string, string> headers = Core::merge(json({
      {"X-Opensearch-Swift-PK-Field" , keyField},
      {"X-Opensearch-Validate-Data" , "true"}
    }),
    request.headers()
  ).get<map<string, string>>();
  return json(_request("POST", HA3_STRING_TEMPLATE("/update/" , dataSourceName , "/actions/bulk"), nullptr, headers, request.body(), _runtimeOptions)).get<PushDocumentsResponse>();
}

/**
 * 构建RuntimeOptions
 */
RuntimeOptions Client::buildRuntimeOptions(const RuntimeOptions &runtimeOptions) {
  if (runtimeOptions.empty()) {
    return RuntimeOptions(json({
      {"readTimeout" , 10000},
      {"connectTimeout" , 5000},
      {"autoretry" , true},
      {"maxAttempts" , 2},
      {"ignoreSSL" , false},
      {"maxIdleConns" , 50},
      {"keepAliveTime" , 1200}
    }));
  }

  RuntimeOptions ret = RuntimeOptions(json({
    {"readTimeout" , runtimeOptions.readTimeout()},
    {"connectTimeout" , runtimeOptions.connectTimeout()},
    // 默认开启SDK层面的重试，如果想要关闭重试，可以手动设置maxAttempts=0
    {"autoretry" , true},
    //默认开启SDK层面的keepalive，如果想要关闭，可手动设置keepalivetime=0
    {"keepAlive" , true},
    {"maxAttempts" , runtimeOptions.maxAttempts()},
    {"maxIdleConns" , runtimeOptions.maxIdleConns()},
    {"backoffPolicy" , runtimeOptions.backoffPolicy()},
    {"backoffPeriod" , runtimeOptions.backoffPeriod()}
  }));
  if (!runtimeOptions.hasReadTimeout()) {
    ret.setReadTimeout(10000);
  }

  if (!runtimeOptions.hasConnectTimeout()) {
    ret.setConnectTimeout(5000);
  }

  if (!runtimeOptions.hasMaxIdleConns()) {
    ret.setMaxIdleConns(50);
  }

  if (!runtimeOptions.hasMaxAttempts()) {
    ret.setMaxAttempts(2);
  }

  if (!runtimeOptions.hasBackoffPolicy()) {
    ret.setBackoffPolicy("no");
  }

  if (!runtimeOptions.hasBackoffPeriod()) {
    ret.setBackoffPeriod(1);
  }

  return runtimeOptions;
}

/**
 * 从runtimeoptions中获取headers
 */
map<string, string> Client::getHeadersFromRunTimeOption() {
  Models::RuntimeOptions options = _runtimeOptions;
  map<string, string> headers = {};
  if (!!options.hasExtendsParameters() && !!options.extendsParameters().hasHeaders()) {
    const auto& headersMap = options.extendsParameters().headers();
    auto it = headersMap.find("Content-Encoding");
    if (it != headersMap.end() && !isNull(it->second) && it->second != "") {
        string contentEncoding = it->second;
        if ("deflate" == contentEncoding) {
            headers["Content-Encoding"] = "deflate";
        }
    }
  }
  return headers;
}


} // namespace AlibabaCloud
} // namespace HA3

