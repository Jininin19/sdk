// This file is auto-generated, don't edit it. Thanks.
#ifndef ALIBABACLOUD_MODELS_LISTTASKSREQUEST_HPP_
#define ALIBABACLOUD_MODELS_LISTTASKSREQUEST_HPP_
#include <alibabacloud/Model.hpp>
using namespace std;
//using json = nlohmann::json;
namespace AlibabaCloud
{
namespace HA3
{
namespace Models
{
  /**
   * 获取任务列表
   */
  class ListTasksRequest : public Model {
  public:
    friend void to_json(Json& j, const ListTasksRequest& obj) { 
      HA3_PTR_TO_JSON(end, end_);
      HA3_PTR_TO_JSON(start, start_);
    };
    friend void from_json(const Json& j, ListTasksRequest& obj) { 
      HA3_PTR_FROM_JSON(end, end_);
      HA3_PTR_FROM_JSON(start, start_);
    };
    ListTasksRequest() = default ;
    ListTasksRequest(const ListTasksRequest &) = default ;
    ListTasksRequest(ListTasksRequest &&) = default ;
    ListTasksRequest(const Json & obj) { from_json(obj, *this); };
    virtual ~ListTasksRequest() = default ;
    ListTasksRequest& operator=(const ListTasksRequest &) = default ;
    ListTasksRequest& operator=(ListTasksRequest &&) = default ;
    virtual void validate() const override {
    };
    virtual void fromMap(const Json &obj) override { from_json(obj, *this); validate(); };
    virtual Json toMap() const override { Json obj; to_json(obj, *this); return obj; };
    virtual bool empty() const override { return this->end_ != nullptr
        && this->start_ != nullptr; };
    // end Field Functions 
    bool hasEnd() const { return this->end_ != nullptr;};
    void deleteEnd() { this->end_ = nullptr;};
    inline int64_t end() const { HA3_PTR_GET_DEFAULT(end_, 0L) };
    inline ListTasksRequest& setEnd(int64_t end) { HA3_PTR_SET_VALUE(end_, end) };


    // start Field Functions 
    bool hasStart() const { return this->start_ != nullptr;};
    void deleteStart() { this->start_ = nullptr;};
    inline int64_t start() const { HA3_PTR_GET_DEFAULT(start_, 0L) };
    inline ListTasksRequest& setStart(int64_t start) { HA3_PTR_SET_VALUE(start_, start) };


  protected:
    // The timestamp that indicates the end of the time range to query.
    std::shared_ptr<int64_t> end_ = nullptr;
    // The timestamp that indicates the beginning of the time range to query.
    std::shared_ptr<int64_t> start_ = nullptr;
  };

  } // namespace Models
} // namespace AlibabaCloud
} // namespace HA3
#endif
