
#ifndef ALIBABACLOUD_MODELS_CONFIG_HPP_
#define ALIBABACLOUD_MODELS_CONFIG_HPP_

#include <string>
#include <map>
#include <memory>
#include <nlohmann/json.hpp>
//#include <alibabacloud/Model.hpp>
#include <http/Runtime.hpp>


using json = nlohmann::json;

namespace AlibabaCloud
{
namespace HA3
{
namespace Models
{
  // class RuntimeOptions{
  //   public:
  //   RuntimeOptions() = default;
  //   ~RuntimeOptions() = default;

  //   inline int readTimeout() const { return readTimeout_; }
  //   void setReadTimeout(int timeout) { readTimeout_ = timeout; }

  //   inline int connectTimeout() const { return connectTimeout_; }
  //   void setConnectTimeout(int timeout) { connectTimeout_ = timeout; }

  //   inline bool autoretry() const { return autoretry_; }
  //   void setAutoretry(bool retry) { autoretry_ = retry; }

  //   inline int maxAttempts() const { return maxAttempts_; }
  //   void setMaxAttempts(int attempts) { maxAttempts_ = attempts; }

  //   inline int keepAliveTime() const { return keepAliveTime_; }
  //   void setKeepAliveTime(int keep_alive_time) { keepAliveTime_ = keep_alive_time; }
  //   inline int maxIdleConnections() const { return maxIdleConnections_; }
  //   void setMaxIdleConnections(int max_idle_connections) { maxIdleConnections_ = max_idle_connections; }
  //   inline bool empty() const {
  //     return readTimeout_!=0 && connectTimeout_!=0&&autoretry_!=false
  //           && maxAttempts_!=0&&keepAliveTime_!=0&&maxIdleConnections_!=0;
  //   }
  //   // // JSON 序列化
  //   inline json toJson() const{
  //     json j;
  //     j["readTimeout"] = readTimeout_;
  //     j["connectTimeout"] = connectTimeout_;
  //     j["autoretry"] = autoretry_;
  //     j["maxAttempts"] = maxAttempts_;
  //     j["keepAlivTime"] = keepAliveTime_;
  //     j["maxIdleConnections"]=maxIdleConnections_;
  //     return j;
  //   }
  //       // 在 RuntimeOptions 类定义之后添加：
  //   friend void from_json(const json& j, RuntimeOptions& options) {
  //     if (j.contains("readTimeout")) {
  //         j.at("readTimeout").get_to(options.readTimeout_);
  //     }
  //     if (j.contains("connectTimeout")) {
  //         j.at("connectTimeout").get_to(options.connectTimeout_);
  //     }
  //     if (j.contains("autoretry")) {
  //         j.at("autoretry").get_to(options.autoretry_);
  //     }
  //     if (j.contains("maxAttempts")) {
  //         j.at("maxAttempts").get_to(options.maxAttempts_);
  //     }
  //     if(j.contains("keepAliveTime")){
  //       j.at("keepAliveTime").get_to(options.keepAliveTime_);
  //     }
  //     if(j.contains("maxIdelConnections")){
  //       j.at("maxIdelConnections").get_to(options.maxIdleConnections_);
  //     }
  //   }
   
  //   private:
  //     int readTimeout_;
  //     int connectTimeout_;
  //     bool autoretry_;
  //     int maxAttempts_;
  //     int keepAliveTime_;
  //     int maxIdleConnections_;
  // };

  class Config {
  public:
  friend void to_json(json& j, const Config& obj) {
    HA3_PTR_TO_JSON(endpoint, endpoint_);
    HA3_PTR_TO_JSON(instanceId, instanceId_);
    HA3_PTR_TO_JSON(protocol, protocol_);
    HA3_PTR_TO_JSON(accessUserName, accessUserName_);
    HA3_PTR_TO_JSON(accessPassWord, accessPassWord_);
    HA3_PTR_TO_JSON(userAgent, userAgent_);
    HA3_PTR_TO_JSON(runtimeOptions, runtimeOptions_);
  }

  friend void from_json(const json& j, Config& obj) {
    HA3_PTR_FROM_JSON(endpoint, endpoint_);
      HA3_PTR_FROM_JSON(instanceId, instanceId_);
      HA3_PTR_FROM_JSON(protocol, protocol_);
      HA3_PTR_FROM_JSON(accessUserName, accessUserName_);
      HA3_PTR_FROM_JSON(accessPassWord, accessPassWord_);
      HA3_PTR_FROM_JSON(userAgent, userAgent_);
      HA3_PTR_FROM_JSON(runtimeOptions, runtimeOptions_);
    }
    
    Config() = default ;
    Config(const Config &) = default ;
    Config(Config &&) = default ;
    Config(const json & obj) { from_json(obj, *this); };
    ~Config() = default ;
    Config& operator=(const Config &) = default ;
    Config& operator=(Config &&) = default ;
    void fromMap(const json &obj) { from_json(obj, *this); };
    json toMap() const  { json obj; to_json(obj, *this); return obj; };
    bool empty() const  { return this->endpoint_ != nullptr
        && this->instanceId_ != nullptr && this->protocol_ != nullptr && this->accessUserName_ != nullptr && this->accessPassWord_ != nullptr && this->userAgent_ != nullptr
        && this->runtimeOptions_ != nullptr; };
    // endpoint Field Functions 
    bool hasEndpoint() const { return this->endpoint_ != nullptr;};
    void deleteEndpoint() { this->endpoint_ = nullptr;};
    inline string endpoint() const { HA3_PTR_GET_DEFAULT(endpoint_, "") };
    inline Config& setEndpoint(string endpoint) { HA3_PTR_SET_VALUE(endpoint_, endpoint) };

    // instanceId Field Functions 
   bool hasInstanceId() const { return this->instanceId_ != nullptr;};
  void deleteInstanceId() { this->instanceId_ = nullptr;};
  inline string instanceId() const { HA3_PTR_GET_DEFAULT(instanceId_, "") };
  inline Config& setInstanceId(string instanceId) { HA3_PTR_SET_VALUE(instanceId_, instanceId) };



    // protocol Field Functions 
    bool hasProtocol() const { return this->protocol_ != nullptr;};
    void deleteProtocol() { this->protocol_ = nullptr;};
    inline string protocol() const { HA3_PTR_GET_DEFAULT(protocol_, "") };
    inline Config& setProtocol(string protocol) { HA3_PTR_SET_VALUE(protocol_, protocol) };


    // accessUserName Field Functions 
    bool hasAccessUserName() const { return this->accessUserName_ != nullptr;};
    void deleteAccessUserName() { this->accessUserName_ = nullptr;};
    inline string accessUserName() const { HA3_PTR_GET_DEFAULT(accessUserName_, "") };
    inline Config& setAccessUserName(string accessUserName) { HA3_PTR_SET_VALUE(accessUserName_, accessUserName) };



    // accessPassWord Field Functions 
    bool hasAccessPassWord() const { return this->accessPassWord_ != nullptr;};
    void deleteAccessPassWord() { this->accessPassWord_ = nullptr;};
    inline string accessPassWord() const { HA3_PTR_GET_DEFAULT(accessPassWord_, "") };
    inline Config& setAccessPassWord(string accessPassWord) { HA3_PTR_SET_VALUE(accessPassWord_, accessPassWord) };

    // userAgent Field Functions 
    bool hasUserAgent() const { return this->userAgent_ != nullptr;};
    void deleteUserAgent() { this->userAgent_ = nullptr;};
    inline string userAgent() const { HA3_PTR_GET_DEFAULT(userAgent_, "") };
    inline Config& setUserAgent(string userAgent) { HA3_PTR_SET_VALUE(userAgent_, userAgent) };


    // runtimeOptions Field Functions 
    bool hasRuntimeOptions() const { return this->runtimeOptions_ != nullptr;};
    void deleteRuntimeOptions() { this->runtimeOptions_ = nullptr;};
    inline const RuntimeOptions & runtimeOptions() const { HA3_PTR_GET_CONST(runtimeOptions_, RuntimeOptions) };
    inline RuntimeOptions runtimeOptions() { HA3_PTR_GET(runtimeOptions_, RuntimeOptions) };
    inline Config& setRuntimeOptions(const RuntimeOptions & runtimeOptions) { HA3_PTR_SET_VALUE(runtimeOptions_, runtimeOptions) };
    inline Config& setRuntimeOptions(RuntimeOptions && runtimeOptions) { HA3_PTR_SET_RVALUE(runtimeOptions_, runtimeOptions) };


  protected:
    std::shared_ptr<string> endpoint_ = nullptr;
    std::shared_ptr<string> instanceId_ = nullptr;
    std::shared_ptr<string> protocol_ = nullptr;
    std::shared_ptr<string> accessUserName_ = nullptr;
    std::shared_ptr<string> accessPassWord_ = nullptr;
    std::shared_ptr<string> userAgent_ = nullptr;
    std::shared_ptr<RuntimeOptions> runtimeOptions_ = nullptr;
  };

  } // namespace Models
} // namespace AlibabaCloud
} // namespace HA3
#endif
