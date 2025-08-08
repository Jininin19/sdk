// This file is auto-generated, don't edit it. Thanks.
#ifndef ALIBABACLOUD_MODELS_SORT_HPP_
#define ALIBABACLOUD_MODELS_SORT_HPP_
#include <alibabacloud/Model.hpp>
using namespace std;
using json = nlohmann::json;
namespace AlibabaCloud
{
namespace HA3
{
namespace Models
{
  class Sort : public Model {
  public:
    friend void to_json(Json& j, const Sort& obj) { 
      HA3_PTR_TO_JSON(order, order_);
      HA3_PTR_TO_JSON(expression, expression_);
    };
    friend void from_json(const Json& j, Sort& obj) { 
      HA3_PTR_FROM_JSON(order, order_);
      HA3_PTR_FROM_JSON(expression, expression_);
    };
    Sort() = default ;
    Sort(const Sort &) = default ;
    Sort(Sort &&) = default ;
    Sort(const Json & obj) { from_json(obj, *this); };
    virtual ~Sort() = default ;
    Sort& operator=(const Sort &) = default ;
    Sort& operator=(Sort &&) = default ;
    virtual void validate() const override {
    };
    virtual void fromMap(const Json &obj) override { from_json(obj, *this); validate(); };
    virtual Json toMap() const override { Json obj; to_json(obj, *this); return obj; };
    virtual bool empty() const override { return this->order_ != nullptr
        && this->expression_ != nullptr; };
    // order Field Functions 
    bool hasOrder() const { return this->order_ != nullptr;};
    void deleteOrder() { this->order_ = nullptr;};
    inline string order() const { HA3_PTR_GET_DEFAULT(order_, "") };
    inline Sort& setOrder(string order) { HA3_PTR_SET_VALUE(order_, order) };


    // expression Field Functions 
    bool hasExpression() const { return this->expression_ != nullptr;};
    void deleteExpression() { this->expression_ = nullptr;};
    inline string expression() const { HA3_PTR_GET_DEFAULT(expression_, "") };
    inline Sort& setExpression(string expression) { HA3_PTR_SET_VALUE(expression_, expression) };


  protected:
    // 排序顺序, ASC：升序  DESC: 降序
    std::shared_ptr<string> order_ = nullptr;
    // 表达式
    std::shared_ptr<string> expression_ = nullptr;
  };

  } // namespace Models
} // namespace AlibabaCloud
} // namespace HA3
#endif
