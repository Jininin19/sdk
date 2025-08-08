// This file is auto-generated, don't edit it. Thanks.
#ifndef ALIBABACLOUD_MODELS_ORDERBYDESC_HPP_
#define ALIBABACLOUD_MODELS_ORDERBYDESC_HPP_
#include <alibabacloud/Model.hpp>
using namespace std;
using json = nlohmann::json;
namespace AlibabaCloud
{
namespace HA3
{
namespace Models
{
  class OrderByDesc : public Model {
  public:
    friend void to_json(Json& j, const OrderByDesc& obj) { 
      HA3_PTR_TO_JSON(field, field_);
      HA3_PTR_TO_JSON(direction, direction_);
    };
    friend void from_json(const Json& j, OrderByDesc& obj) { 
      HA3_PTR_FROM_JSON(field, field_);
      HA3_PTR_FROM_JSON(direction, direction_);
    };
    OrderByDesc() = default ;
    OrderByDesc(const OrderByDesc &) = default ;
    OrderByDesc(OrderByDesc &&) = default ;
    OrderByDesc(const Json & obj) { from_json(obj, *this); };
    virtual ~OrderByDesc() = default ;
    OrderByDesc& operator=(const OrderByDesc &) = default ;
    OrderByDesc& operator=(OrderByDesc &&) = default ;
    virtual void validate() const override {
        HA3_VALIDATE_REQUIRED(field_);
    };
    virtual void fromMap(const Json &obj) override { from_json(obj, *this); validate(); };
    virtual Json toMap() const override { Json obj; to_json(obj, *this); return obj; };
    virtual bool empty() const override { return this->field_ != nullptr
        && this->direction_ != nullptr; };
    // field Field Functions 
    bool hasField() const { return this->field_ != nullptr;};
    void deleteField() { this->field_ = nullptr;};
    inline string field() const { HA3_PTR_GET_DEFAULT(field_, "") };
    inline OrderByDesc& setField(string field) { HA3_PTR_SET_VALUE(field_, field) };


    // direction Field Functions 
    bool hasDirection() const { return this->direction_ != nullptr;};
    void deleteDirection() { this->direction_ = nullptr;};
    inline string direction() const { HA3_PTR_GET_DEFAULT(direction_, "") };
    inline OrderByDesc& setDirection(string direction) { HA3_PTR_SET_VALUE(direction_, direction) };


  protected:
    // 排序字段名称，必须指定结果集中的字段
    std::shared_ptr<string> field_ = nullptr;
    // 排序方向，DESC: 降序排列；ASC: 升序排列
    std::shared_ptr<string> direction_ = nullptr;
  };

  } // namespace Models
} // namespace AlibabaCloud
} // namespace HA3
#endif
