// This file is auto-generated, don't edit it. Thanks.
#ifndef ALIBABACLOUD_MODELS_LISTTABLESRESPONSEBODYRESULT_HPP_
#define ALIBABACLOUD_MODELS_LISTTABLESRESPONSEBODYRESULT_HPP_
#include <alibabacloud/Model.hpp>
using namespace std;
using json = nlohmann::json;
namespace AlibabaCloud
{
namespace HA3
{
namespace Models
{
  class ListTablesResponseBodyResult : public Model {
  public:
    friend void to_json(Json& j, const ListTablesResponseBodyResult& obj) { 
      HA3_PTR_TO_JSON(indexStatus, indexStatus_);
      HA3_PTR_TO_JSON(name, name_);
      HA3_PTR_TO_JSON(status, status_);
    };
    friend void from_json(const Json& j, ListTablesResponseBodyResult& obj) { 
      HA3_PTR_FROM_JSON(indexStatus, indexStatus_);
      HA3_PTR_FROM_JSON(name, name_);
      HA3_PTR_FROM_JSON(status, status_);
    };
    ListTablesResponseBodyResult() = default ;
    ListTablesResponseBodyResult(const ListTablesResponseBodyResult &) = default ;
    ListTablesResponseBodyResult(ListTablesResponseBodyResult &&) = default ;
    ListTablesResponseBodyResult(const Json & obj) { from_json(obj, *this); };
    virtual ~ListTablesResponseBodyResult() = default ;
    ListTablesResponseBodyResult& operator=(const ListTablesResponseBodyResult &) = default ;
    ListTablesResponseBodyResult& operator=(ListTablesResponseBodyResult &&) = default ;
    virtual void validate() const override {
    };
    virtual void fromMap(const Json &obj) override { from_json(obj, *this); validate(); };
    virtual Json toMap() const override { Json obj; to_json(obj, *this); return obj; };
    virtual bool empty() const override { return this->indexStatus_ != nullptr
        && this->name_ != nullptr && this->status_ != nullptr; };
    // indexStatus Field Functions 
    bool hasIndexStatus() const { return this->indexStatus_ != nullptr;};
    void deleteIndexStatus() { this->indexStatus_ = nullptr;};
    inline string indexStatus() const { HA3_PTR_GET_DEFAULT(indexStatus_, "") };
    inline ListTablesResponseBodyResult& setIndexStatus(string indexStatus) { HA3_PTR_SET_VALUE(indexStatus_, indexStatus) };


    // name Field Functions 
    bool hasName() const { return this->name_ != nullptr;};
    void deleteName() { this->name_ = nullptr;};
    inline string name() const { HA3_PTR_GET_DEFAULT(name_, "") };
    inline ListTablesResponseBodyResult& setName(string name) { HA3_PTR_SET_VALUE(name_, name) };


    // status Field Functions 
    bool hasStatus() const { return this->status_ != nullptr;};
    void deleteStatus() { this->status_ = nullptr;};
    inline string status() const { HA3_PTR_GET_DEFAULT(status_, "") };
    inline ListTablesResponseBodyResult& setStatus(string status) { HA3_PTR_SET_VALUE(status_, status) };


  protected:
    // The state of the index table. Valid values: NEW, PUBLISH, IN_USE, NOT_USE, STOP_USE, RESTORE_USE, and FAIL. After an index is created in an OpenSearch Retrieval Engine Edition instance, the index enters the IN_USE state. If the first full index fails to be created in an OpenSearch Vector Search Edition instance of the new version, the index is in the FAIL state.
    std::shared_ptr<string> indexStatus_ = nullptr;
    // The index name.
    std::shared_ptr<string> name_ = nullptr;
    // The state of the index table. Valid values: NEW, PUBLISH, IN_USE, NOT_USE, STOP_USE, RESTORE_USE, and FAIL. After an index is created in an OpenSearch Retrieval Engine Edition instance, the index enters the IN_USE state. If the first full index fails to be created in an OpenSearch Vector Search Edition instance of the new version, the index is in the FAIL state.
    std::shared_ptr<string> status_ = nullptr;
  };

  } // namespace Models
} // namespace AlibabaCloud
} // namespace HA3
#endif
