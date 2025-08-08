// This file is auto-generated, don't edit it. Thanks.
#ifndef ALIBABACLOUD_MODELS_REINDEXREQUEST_HPP_
#define ALIBABACLOUD_MODELS_REINDEXREQUEST_HPP_
#include <alibabacloud/Model.hpp>
using namespace std;
using json = nlohmann::json;
namespace AlibabaCloud
{
namespace HA3
{
namespace Models
{
  /***
   * 索引重建
   */
  class ReindexRequest : public Model {
  public:
    friend void to_json(Json& j, const ReindexRequest& obj) { 
      HA3_PTR_TO_JSON(dataTimeSec, dataTimeSec_);
      HA3_PTR_TO_JSON(ossDataPath, ossDataPath_);
      HA3_PTR_TO_JSON(partition, partition_);
    };
    friend void from_json(const Json& j, ReindexRequest& obj) { 
      HA3_PTR_FROM_JSON(dataTimeSec, dataTimeSec_);
      HA3_PTR_FROM_JSON(ossDataPath, ossDataPath_);
      HA3_PTR_FROM_JSON(partition, partition_);
    };
    ReindexRequest() = default ;
    ReindexRequest(const ReindexRequest &) = default ;
    ReindexRequest(ReindexRequest &&) = default ;
    ReindexRequest(const Json & obj) { from_json(obj, *this); };
    virtual ~ReindexRequest() = default ;
    ReindexRequest& operator=(const ReindexRequest &) = default ;
    ReindexRequest& operator=(ReindexRequest &&) = default ;
    virtual void validate() const override {
    };
    virtual void fromMap(const Json &obj) override { from_json(obj, *this); validate(); };
    virtual Json toMap() const override { Json obj; to_json(obj, *this); return obj; };
    virtual bool empty() const override { return this->dataTimeSec_ != nullptr
        && this->ossDataPath_ != nullptr && this->partition_ != nullptr; };
    // dataTimeSec Field Functions 
    bool hasDataTimeSec() const { return this->dataTimeSec_ != nullptr;};
    void deleteDataTimeSec() { this->dataTimeSec_ = nullptr;};
    inline int32_t dataTimeSec() const { HA3_PTR_GET_DEFAULT(dataTimeSec_, 0) };
    inline ReindexRequest& setDataTimeSec(int32_t dataTimeSec) { HA3_PTR_SET_VALUE(dataTimeSec_, dataTimeSec) };


    // ossDataPath Field Functions 
    bool hasOssDataPath() const { return this->ossDataPath_ != nullptr;};
    void deleteOssDataPath() { this->ossDataPath_ = nullptr;};
    inline string ossDataPath() const { HA3_PTR_GET_DEFAULT(ossDataPath_, "") };
    inline ReindexRequest& setOssDataPath(string ossDataPath) { HA3_PTR_SET_VALUE(ossDataPath_, ossDataPath) };


    // partition Field Functions 
    bool hasPartition() const { return this->partition_ != nullptr;};
    void deletePartition() { this->partition_ = nullptr;};
    inline string partition() const { HA3_PTR_GET_DEFAULT(partition_, "") };
    inline ReindexRequest& setPartition(string partition) { HA3_PTR_SET_VALUE(partition_, partition) };


  protected:
    // The timestamp in seconds. The value must be of the INTEGER type. This parameter is required if you specify an API data source.
    std::shared_ptr<int32_t> dataTimeSec_ = nullptr;
    // oss data path
    std::shared_ptr<string> ossDataPath_ = nullptr;
    // The partition in the MaxCompute table. This parameter is required if type is set to odps.
    std::shared_ptr<string> partition_ = nullptr;
  };

  } // namespace Models
} // namespace AlibabaCloud
} // namespace HA3
#endif
