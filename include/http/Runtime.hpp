#ifndef HA3_RUNTIME_OPTIONS_H_
#define HA3_RUNTIME_OPTIONS_H_

#include <alibabacloud/Model.hpp>
#include <util/Retry.hpp>

using namespace std;
using namespace AlibabaCloud::Policy;
namespace AlibabaCloud {
namespace HA3{
namespace Models{

class ExtendsParameters : public Model {
public:
  friend void to_json(Json& j, const ExtendsParameters& obj) {
    HA3_PTR_TO_JSON(headers, headers_);
    HA3_PTR_TO_JSON(queries, queries_);
  };
  friend void from_json(const Json& j, ExtendsParameters& obj) {
    HA3_PTR_FROM_JSON(headers, headers_);
    HA3_PTR_FROM_JSON(queries, queries_);
  };
  ExtendsParameters() = default ;
  ExtendsParameters(const ExtendsParameters &) = default ;
  ExtendsParameters(ExtendsParameters &&) = default ;
  ExtendsParameters(const Json & obj) { from_json(obj, *this); };
  virtual ~ExtendsParameters() = default ;
  ExtendsParameters& operator=(const ExtendsParameters &) = default ;
  ExtendsParameters& operator=(ExtendsParameters &&) = default ;
  virtual void validate() const override {
  };
  virtual void fromMap(const Json &obj) override { from_json(obj, *this); validate(); };
  virtual Json toMap() const override { Json obj; to_json(obj, *this); return obj; };
  virtual bool empty() const override { return this->headers_ != nullptr
                                                              && this->queries_ != nullptr; };
  // headers Field Functions
  bool hasHeaders() const { return this->headers_ != nullptr;};
  void deleteHeaders() { this->headers_ = nullptr;};
  inline const map<string, string> & headers() const { HA3_PTR_GET_CONST(headers_, map<string, string>) };
  inline map<string, string> headers() { HA3_PTR_GET(headers_, map<string, string>) };
  inline ExtendsParameters& setHeaders(const map<string, string> & headers) { HA3_PTR_SET_VALUE(headers_, headers) };
  inline ExtendsParameters& setHeaders(map<string, string> && headers) { HA3_PTR_SET_RVALUE(headers_, headers) };


  // queries Field Functions
  bool hasQueries() const { return this->queries_ != nullptr;};
  void deleteQueries() { this->queries_ = nullptr;};
  inline const map<string, string> & queries() const { HA3_PTR_GET_CONST(queries_, map<string, string>) };
  inline map<string, string> queries() { HA3_PTR_GET(queries_, map<string, string>) };
  inline ExtendsParameters& setQueries(const map<string, string> & queries) { HA3_PTR_SET_VALUE(queries_, queries) };
  inline ExtendsParameters& setQueries(map<string, string> && queries) { HA3_PTR_SET_RVALUE(queries_, queries) };


protected:
  std::shared_ptr<map<string, string>> headers_ = nullptr;
  std::shared_ptr<map<string, string>> queries_ = nullptr;
};

class RuntimeOptions : public Model {
public:
  friend void to_json(Json& j, const RuntimeOptions& obj) {
    HA3_PTR_TO_JSON(autoretry, autoretry_);
    HA3_PTR_TO_JSON(ignoreSSL, ignoreSSL_);
    HA3_PTR_TO_JSON(key, key_);
    HA3_PTR_TO_JSON(cert, cert_);
    HA3_PTR_TO_JSON(ca, ca_);
    HA3_PTR_TO_JSON(max_attempts, maxAttempts_);
    HA3_PTR_TO_JSON(backoff_policy, backoffPolicy_);
    HA3_PTR_TO_JSON(backoff_period, backoffPeriod_);
    HA3_PTR_TO_JSON(readTimeout, readTimeout_);
    HA3_PTR_TO_JSON(connectTimeout, connectTimeout_);
    HA3_PTR_TO_JSON(httpProxy, httpProxy_);
    HA3_PTR_TO_JSON(httpsProxy, httpsProxy_);
    HA3_PTR_TO_JSON(noProxy, noProxy_);
    HA3_PTR_TO_JSON(maxIdleConns, maxIdleConns_);
    HA3_PTR_TO_JSON(localAddr, localAddr_);
    HA3_PTR_TO_JSON(socks5Proxy, socks5Proxy_);
    HA3_PTR_TO_JSON(socks5NetWork, socks5NetWork_);
    HA3_PTR_TO_JSON(keepAlive, keepAlive_);
    HA3_PTR_TO_JSON(extendsParameters, extendsParameters_);
    HA3_PTR_TO_JSON(retryOptions, retryOptions_);
  };
  friend void from_json(const Json& j, RuntimeOptions& obj) {
    HA3_PTR_FROM_JSON(autoretry, autoretry_);
    HA3_PTR_FROM_JSON(ignoreSSL, ignoreSSL_);
    HA3_PTR_FROM_JSON(key, key_);
    HA3_PTR_FROM_JSON(cert, cert_);
    HA3_PTR_FROM_JSON(ca, ca_);
    HA3_PTR_FROM_JSON(max_attempts, maxAttempts_);
    HA3_PTR_FROM_JSON(backoff_policy, backoffPolicy_);
    HA3_PTR_FROM_JSON(backoff_period, backoffPeriod_);
    HA3_PTR_FROM_JSON(readTimeout, readTimeout_);
    HA3_PTR_FROM_JSON(connectTimeout, connectTimeout_);
    HA3_PTR_FROM_JSON(httpProxy, httpProxy_);
    HA3_PTR_FROM_JSON(httpsProxy, httpsProxy_);
    HA3_PTR_FROM_JSON(noProxy, noProxy_);
    HA3_PTR_FROM_JSON(maxIdleConns, maxIdleConns_);
    HA3_PTR_FROM_JSON(localAddr, localAddr_);
    HA3_PTR_FROM_JSON(socks5Proxy, socks5Proxy_);
    HA3_PTR_FROM_JSON(socks5NetWork, socks5NetWork_);
    HA3_PTR_FROM_JSON(keepAlive, keepAlive_);
    HA3_PTR_FROM_JSON(extendsParameters, extendsParameters_);
    HA3_PTR_FROM_JSON(retryOptions, retryOptions_);
  };
  RuntimeOptions() = default ;
  RuntimeOptions(const RuntimeOptions &) = default ;
  RuntimeOptions(RuntimeOptions &&) = default ;
  RuntimeOptions(const Json & obj) { from_json(obj, *this); };
  virtual ~RuntimeOptions() = default ;
  RuntimeOptions& operator=(const RuntimeOptions &) = default ;
  RuntimeOptions& operator=(RuntimeOptions &&) = default ;
  virtual void validate() const override {
  };
  virtual void fromMap(const Json &obj) override { from_json(obj, *this); validate(); };
  virtual Json toMap() const override { Json obj; to_json(obj, *this); return obj; };
  virtual bool empty() const override { return this->autoretry_ != nullptr
                                                                && this->ignoreSSL_ != nullptr && this->key_ != nullptr && this->cert_ != nullptr && this->ca_ != nullptr && this->maxAttempts_ != nullptr
                                                                                                                                                                                                  && this->backoffPolicy_ != nullptr && this->backoffPeriod_ != nullptr && this->readTimeout_ != nullptr && this->connectTimeout_ != nullptr && this->httpProxy_ != nullptr
                                                                                                                                                                                                                                                                                                                                                                   && this->httpsProxy_ != nullptr && this->noProxy_ != nullptr && this->maxIdleConns_ != nullptr && this->localAddr_ != nullptr && this->socks5Proxy_ != nullptr
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         && this->socks5NetWork_ != nullptr && this->keepAlive_ != nullptr && this->extendsParameters_ != nullptr && this->retryOptions_ != nullptr; };
  // autoretry Field Functions
  bool hasAutoretry() const { return this->autoretry_ != nullptr;};
  void deleteAutoretry() { this->autoretry_ = nullptr;};
  inline bool autoretry() const { HA3_PTR_GET_DEFAULT(autoretry_, false) };
  inline RuntimeOptions& setAutoretry(bool autoretry) { HA3_PTR_SET_VALUE(autoretry_, autoretry) };


  // ignoreSSL Field Functions
  bool hasIgnoreSSL() const { return this->ignoreSSL_ != nullptr;};
  void deleteIgnoreSSL() { this->ignoreSSL_ = nullptr;};
  inline bool ignoreSSL() const { HA3_PTR_GET_DEFAULT(ignoreSSL_, false) };
  inline RuntimeOptions& setIgnoreSSL(bool ignoreSSL) { HA3_PTR_SET_VALUE(ignoreSSL_, ignoreSSL) };


  // key Field Functions
  bool hasKey() const { return this->key_ != nullptr;};
  void deleteKey() { this->key_ = nullptr;};
  inline string key() const { HA3_PTR_GET_DEFAULT(key_, "") };
  inline RuntimeOptions& setKey(string key) { HA3_PTR_SET_VALUE(key_, key) };


  // cert Field Functions
  bool hasCert() const { return this->cert_ != nullptr;};
  void deleteCert() { this->cert_ = nullptr;};
  inline string cert() const { HA3_PTR_GET_DEFAULT(cert_, "") };
  inline RuntimeOptions& setCert(string cert) { HA3_PTR_SET_VALUE(cert_, cert) };


  // ca Field Functions
  bool hasCa() const { return this->ca_ != nullptr;};
  void deleteCa() { this->ca_ = nullptr;};
  inline string ca() const { HA3_PTR_GET_DEFAULT(ca_, "") };
  inline RuntimeOptions& setCa(string ca) { HA3_PTR_SET_VALUE(ca_, ca) };


  // maxAttempts Field Functions
  bool hasMaxAttempts() const { return this->maxAttempts_ != nullptr;};
  void deleteMaxAttempts() { this->maxAttempts_ = nullptr;};
  inline int64_t maxAttempts() const { HA3_PTR_GET_DEFAULT(maxAttempts_, 5) };
  inline RuntimeOptions& setMaxAttempts(int64_t maxAttempts) { HA3_PTR_SET_VALUE(maxAttempts_, maxAttempts) };


  // backoffPolicy Field Functions
  bool hasBackoffPolicy() const { return this->backoffPolicy_ != nullptr;};
  void deleteBackoffPolicy() { this->backoffPolicy_ = nullptr;};
  inline string backoffPolicy() const { HA3_PTR_GET_DEFAULT(backoffPolicy_, "") };
  inline RuntimeOptions& setBackoffPolicy(string backoffPolicy) { HA3_PTR_SET_VALUE(backoffPolicy_, backoffPolicy) };


  // backoffPeriod Field Functions
  bool hasBackoffPeriod() const { return this->backoffPeriod_ != nullptr;};
  void deleteBackoffPeriod() { this->backoffPeriod_ = nullptr;};
  inline int64_t backoffPeriod() const { HA3_PTR_GET_DEFAULT(backoffPeriod_, 0) };
  inline RuntimeOptions& setBackoffPeriod(int64_t backoffPeriod) { HA3_PTR_SET_VALUE(backoffPeriod_, backoffPeriod) };


  // readTimeout Field Functions
  bool hasReadTimeout() const { return this->readTimeout_ != nullptr;};
  void deleteReadTimeout() { this->readTimeout_ = nullptr;};
  inline int64_t readTimeout() const { HA3_PTR_GET_DEFAULT(readTimeout_, 0) };
  inline RuntimeOptions& setReadTimeout(int64_t readTimeout) { HA3_PTR_SET_VALUE(readTimeout_, readTimeout) };


  // connectTimeout Field Functions
  bool hasConnectTimeout() const { return this->connectTimeout_ != nullptr;};
  void deleteConnectTimeout() { this->connectTimeout_ = nullptr;};
  inline int64_t connectTimeout() const { HA3_PTR_GET_DEFAULT(connectTimeout_, 0) };
  inline RuntimeOptions& setConnectTimeout(int64_t connectTimeout) { HA3_PTR_SET_VALUE(connectTimeout_, connectTimeout) };


  // httpProxy Field Functions
  bool hasHttpProxy() const { return this->httpProxy_ != nullptr;};
  void deleteHttpProxy() { this->httpProxy_ = nullptr;};
  inline string httpProxy() const { HA3_PTR_GET_DEFAULT(httpProxy_, "") };
  inline RuntimeOptions& setHttpProxy(string httpProxy) { HA3_PTR_SET_VALUE(httpProxy_, httpProxy) };


  // httpsProxy Field Functions
  bool hasHttpsProxy() const { return this->httpsProxy_ != nullptr;};
  void deleteHttpsProxy() { this->httpsProxy_ = nullptr;};
  inline string httpsProxy() const { HA3_PTR_GET_DEFAULT(httpsProxy_, "") };
  inline RuntimeOptions& setHttpsProxy(string httpsProxy) { HA3_PTR_SET_VALUE(httpsProxy_, httpsProxy) };


  // noProxy Field Functions
  bool hasNoProxy() const { return this->noProxy_ != nullptr;};
  void deleteNoProxy() { this->noProxy_ = nullptr;};
  inline string noProxy() const { HA3_PTR_GET_DEFAULT(noProxy_, "") };
  inline RuntimeOptions& setNoProxy(string noProxy) { HA3_PTR_SET_VALUE(noProxy_, noProxy) };


  // maxIdleConns Field Functions
  bool hasMaxIdleConns() const { return this->maxIdleConns_ != nullptr;};
  void deleteMaxIdleConns() { this->maxIdleConns_ = nullptr;};
  inline int64_t maxIdleConns() const { HA3_PTR_GET_DEFAULT(maxIdleConns_, 20) };
  inline RuntimeOptions& setMaxIdleConns(int64_t maxIdleConns) { HA3_PTR_SET_VALUE(maxIdleConns_, maxIdleConns) };

  

  // localAddr Field Functions
  bool hasLocalAddr() const { return this->localAddr_ != nullptr;};
  void deleteLocalAddr() { this->localAddr_ = nullptr;};
  inline string localAddr() const { HA3_PTR_GET_DEFAULT(localAddr_, "") };
  inline RuntimeOptions& setLocalAddr(string localAddr) { HA3_PTR_SET_VALUE(localAddr_, localAddr) };


  // socks5Proxy Field Functions
  bool hasSocks5Proxy() const { return this->socks5Proxy_ != nullptr;};
  void deleteSocks5Proxy() { this->socks5Proxy_ = nullptr;};
  inline string socks5Proxy() const { HA3_PTR_GET_DEFAULT(socks5Proxy_, "") };
  inline RuntimeOptions& setSocks5Proxy(string socks5Proxy) { HA3_PTR_SET_VALUE(socks5Proxy_, socks5Proxy) };


  // socks5NetWork Field Functions
  bool hasSocks5NetWork() const { return this->socks5NetWork_ != nullptr;};
  void deleteSocks5NetWork() { this->socks5NetWork_ = nullptr;};
  inline string socks5NetWork() const { HA3_PTR_GET_DEFAULT(socks5NetWork_, "") };
  inline RuntimeOptions& setSocks5NetWork(string socks5NetWork) { HA3_PTR_SET_VALUE(socks5NetWork_, socks5NetWork) };


  // keepAlive Field Functions
  bool hasKeepAlive() const { return this->keepAlive_ != nullptr;};
  void deleteKeepAlive() { this->keepAlive_ = nullptr;};
  inline bool keepAlive() const { HA3_PTR_GET_DEFAULT(keepAlive_, false) };
  inline RuntimeOptions& setKeepAlive(bool keepAlive) { HA3_PTR_SET_VALUE(keepAlive_, keepAlive) };

  //keepAlive time Field Funtions
  bool hasKeepAliveTime() const { return this->keepAliveTimeout_ != nullptr;};
  void deleteKeepAliveTime() { this->keepAliveTimeout_ = nullptr;};
  inline int64_t keepAliveTime() const { HA3_PTR_GET_DEFAULT(keepAliveTimeout_, 0) };
  inline RuntimeOptions& setKeepAliveTime(int64_t keepAliveTime) { HA3_PTR_SET_VALUE(keepAliveTimeout_, keepAliveTime) };

  

  // extendsParameters Field Functions
  bool hasExtendsParameters() const { return this->extendsParameters_ != nullptr;};
  void deleteExtendsParameters() { this->extendsParameters_ = nullptr;};
  inline const ExtendsParameters & extendsParameters() const { HA3_PTR_GET_CONST(extendsParameters_, ExtendsParameters) };
  inline ExtendsParameters extendsParameters() { HA3_PTR_GET(extendsParameters_, ExtendsParameters) };
  inline RuntimeOptions& setExtendsParameters(const ExtendsParameters & extendsParameters) { HA3_PTR_SET_VALUE(extendsParameters_, extendsParameters) };
  inline RuntimeOptions& setExtendsParameters(ExtendsParameters && extendsParameters) { HA3_PTR_SET_RVALUE(extendsParameters_, extendsParameters) };


  // retryOptions Field Functions
  bool hasRetryOptions() const { return this->retryOptions_ != nullptr;};
  void deleteRetryOptions() { this->retryOptions_ = nullptr;};
  inline const RetryOptions & retryOptions() const { HA3_PTR_GET_CONST(retryOptions_, RetryOptions) };
  inline RetryOptions retryOptions() { HA3_PTR_GET(retryOptions_, RetryOptions) };
  inline RuntimeOptions& setRetryOptions(const RetryOptions & retryOptions) { HA3_PTR_SET_VALUE(retryOptions_, retryOptions) };
  inline RuntimeOptions& setRetryOptions(RetryOptions && retryOptions) { HA3_PTR_SET_RVALUE(retryOptions_, retryOptions) };


protected:
  // whether to try again
  std::shared_ptr<bool> autoretry_ = nullptr;
  // ignore SSL validation
  std::shared_ptr<bool> ignoreSSL_ = nullptr;
  // privite key for client certificate
  std::shared_ptr<string> key_ = nullptr;
  // client certificate
  std::shared_ptr<string> cert_ = nullptr;
  // server certificate
  std::shared_ptr<string> ca_ = nullptr;
  // maximum number of retries
  std::shared_ptr<int64_t> maxAttempts_ = nullptr;
  // backoff policy
  std::shared_ptr<string> backoffPolicy_ = nullptr;
  // backoff period
  std::shared_ptr<int64_t> backoffPeriod_ = nullptr;
  // read timeout
  std::shared_ptr<int64_t> readTimeout_ = nullptr;
  // connect timeout
  std::shared_ptr<int64_t> connectTimeout_ = nullptr;
  // http proxy url
  std::shared_ptr<string> httpProxy_ = nullptr;
  // https Proxy url
  std::shared_ptr<string> httpsProxy_ = nullptr;
  // agent blacklist
  std::shared_ptr<string> noProxy_ = nullptr;
  // maximum number of connections
  std::shared_ptr<int64_t> maxIdleConns_ = nullptr;
  // local addr
  std::shared_ptr<string> localAddr_ = nullptr;
  // SOCKS5 proxy
  std::shared_ptr<string> socks5Proxy_ = nullptr;
  // SOCKS5 netWork
  std::shared_ptr<string> socks5NetWork_ = nullptr;
  // whether to enable  keep-alive
  std::shared_ptr<bool> keepAlive_ = nullptr; //connection:keep-alive
  //timeout for keep-alive
  std::shared_ptr<int64_t> keepAliveTimeout_ = nullptr;
  // Extends Parameters
  std::shared_ptr<ExtendsParameters> extendsParameters_ = nullptr;
  // Extends Parameters
  std::shared_ptr<Policy::RetryOptions> retryOptions_ = nullptr;
  
};

} //namespace Models
}// namespace HA3 
} // namespace AlibabaCloud


#endif