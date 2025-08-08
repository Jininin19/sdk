// This file is auto-generated, don't edit it. Thanks.
#ifndef ALIBABACLOUD_MODELS_REINDEXRESPONSEBODY_HPP_
#define ALIBABACLOUD_MODELS_REINDEXRESPONSEBODY_HPP_
#include <alibabacloud/Model.hpp>
using namespace std;
using json = nlohmann::json;
namespace AlibabaCloud
{
namespace HA3
{
namespace Models
{
  class ReindexResponseBody : public Model {
  public:
    friend void to_json(Json& j, const ReindexResponseBody& obj) { 
      HA3_PTR_TO_JSON(requestId, requestId_);
      HA3_ANY_TO_JSON(result, result_);
    };
    friend void from_json(const Json& j, ReindexResponseBody& obj) { 
      HA3_PTR_FROM_JSON(requestId, requestId_);
      HA3_ANY_FROM_JSON(result, result_);
    };
    ReindexResponseBody() = default ;
    ReindexResponseBody(const ReindexResponseBody &) = default ;
    ReindexResponseBody(ReindexResponseBody &&) = default ;
    ReindexResponseBody(const Json & obj) { from_json(obj, *this); };
    virtual ~ReindexResponseBody() = default ;
    ReindexResponseBody& operator=(const ReindexResponseBody &) = default ;
    ReindexResponseBody& operator=(ReindexResponseBody &&) = default ;
    virtual void validate() const override {
    };
    virtual void fromMap(const Json &obj) override { from_json(obj, *this); validate(); };
    virtual Json toMap() const override { Json obj; to_json(obj, *this); return obj; };
    virtual bool empty() const override { return this->requestId_ != nullptr
        && this->result_ != nullptr; };
    // requestId Field Functions 
    bool hasRequestId() const { return this->requestId_ != nullptr;};
    void deleteRequestId() { this->requestId_ = nullptr;};
    inline string requestId() const { HA3_PTR_GET_DEFAULT(requestId_, "") };
    inline ReindexResponseBody& setRequestId(string requestId) { HA3_PTR_SET_VALUE(requestId_, requestId) };


    // result Field Functions 
    bool hasResult() const { return this->result_ != nullptr;};
    void deleteResult() { this->result_ = nullptr;};
    inline     const Json & result() const { HA3_GET(result_) };
    Json & result() { HA3_GET(result_) };
    inline ReindexResponseBody& setResult(const Json & result) { HA3_SET_VALUE(result_, result) };
    inline ReindexResponseBody& setResult(Json & result) { HA3_SET_RVALUE(result_, result) };


  protected:
    // requestId
    std::shared_ptr<string> requestId_ = nullptr;
    // Map
    Json result_ = nullptr;
  };

  } // namespace Models
} // namespace AlibabaCloud
} // namespace HA3
#endif
