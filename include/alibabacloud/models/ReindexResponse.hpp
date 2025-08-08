// This file is auto-generated, don't edit it. Thanks.
#ifndef ALIBABACLOUD_MODELS_REINDEXRESPONSE_HPP_
#define ALIBABACLOUD_MODELS_REINDEXRESPONSE_HPP_
#include <alibabacloud/Model.hpp>
#include <map>
#include <alibabacloud/models/ReindexResponseBody.hpp>
using namespace std;
using json = nlohmann::json;
namespace AlibabaCloud
{
namespace HA3
{
namespace Models
{
  class ReindexResponse : public Model {
  public:
    friend void to_json(Json& j, const ReindexResponse& obj) { 
      HA3_PTR_TO_JSON(headers, headers_);
      HA3_PTR_TO_JSON(statusCode, statusCode_);
      HA3_PTR_TO_JSON(body, body_);
    };
    friend void from_json(const Json& j, ReindexResponse& obj) { 
      HA3_PTR_FROM_JSON(headers, headers_);
      HA3_PTR_FROM_JSON(statusCode, statusCode_);
      HA3_PTR_FROM_JSON(body, body_);
    };
    ReindexResponse() = default ;
    ReindexResponse(const ReindexResponse &) = default ;
    ReindexResponse(ReindexResponse &&) = default ;
    ReindexResponse(const Json & obj) { from_json(obj, *this); };
    virtual ~ReindexResponse() = default ;
    ReindexResponse& operator=(const ReindexResponse &) = default ;
    ReindexResponse& operator=(ReindexResponse &&) = default ;
    virtual void validate() const override {
    };
    virtual void fromMap(const Json &obj) override { from_json(obj, *this); validate(); };
    virtual Json toMap() const override { Json obj; to_json(obj, *this); return obj; };
    virtual bool empty() const override { return this->headers_ != nullptr
        && this->statusCode_ != nullptr && this->body_ != nullptr; };
    // headers Field Functions 
    bool hasHeaders() const { return this->headers_ != nullptr;};
    void deleteHeaders() { this->headers_ = nullptr;};
    inline const map<string, string> & headers() const { HA3_PTR_GET_CONST(headers_, map<string, string>) };
    inline map<string, string> headers() { HA3_PTR_GET(headers_, map<string, string>) };
    inline ReindexResponse& setHeaders(const map<string, string> & headers) { HA3_PTR_SET_VALUE(headers_, headers) };
    inline ReindexResponse& setHeaders(map<string, string> && headers) { HA3_PTR_SET_RVALUE(headers_, headers) };


    // statusCode Field Functions 
    bool hasStatusCode() const { return this->statusCode_ != nullptr;};
    void deleteStatusCode() { this->statusCode_ = nullptr;};
    inline int32_t statusCode() const { HA3_PTR_GET_DEFAULT(statusCode_, 0) };
    inline ReindexResponse& setStatusCode(int32_t statusCode) { HA3_PTR_SET_VALUE(statusCode_, statusCode) };


    // body Field Functions 
    bool hasBody() const { return this->body_ != nullptr;};
    void deleteBody() { this->body_ = nullptr;};
    inline const ReindexResponseBody & body() const { HA3_PTR_GET_CONST(body_, ReindexResponseBody) };
    inline ReindexResponseBody body() { HA3_PTR_GET(body_, ReindexResponseBody) };
    inline ReindexResponse& setBody(const ReindexResponseBody & body) { HA3_PTR_SET_VALUE(body_, body) };
    inline ReindexResponse& setBody(ReindexResponseBody && body) { HA3_PTR_SET_RVALUE(body_, body) };


  protected:
    std::shared_ptr<map<string, string>> headers_ = nullptr;
    std::shared_ptr<int32_t> statusCode_ = nullptr;
    std::shared_ptr<ReindexResponseBody> body_ = nullptr;
  };

  } // namespace Models
} // namespace AlibabaCloud
} // namespace HA3
#endif
