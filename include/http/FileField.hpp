#ifndef HA3_HTTP_FILE_FIELD_H_
#define HA3_HTTP_FILE_FIELD_H_

#include <curl/curl.h>
#include <util/Stream.hpp>
#include <memory>
#include <string>
#include <vector>

namespace AlibabaCloud {
  namespace Http {

    bool isFileFiled(const nlohmann::json& jsonObject){
      if (jsonObject.contains("content") && jsonObject.contains("contentType") && jsonObject.contains("filename")) {
        try {
          // 检查 content 是否为有效的 std::shared_ptr<IStream>
          auto content = jsonObject.at("content").get<std::shared_ptr<IStream>>();
          if (!content) {
            return false;
          }

          // 检查 contentType 和 filename 是否为 string 类型
          std::string contentType = jsonObject.at("contentType").get<std::string>();
          std::string filename = jsonObject.at("filename").get<std::string>();

          return true; // 所有条件满足
        }
        catch (const nlohmann::json::type_error &e) {
          std::cerr << "Type error: " << e.what() << std::endl;
          return false;
        }
        catch (const nlohmann::json::out_of_range &e) {
          std::cerr << "Out of range: " << e.what() << std::endl;
          return false;
        }
      }
      return false;
    }

    class FileField : public Model {
      friend void to_json(Json &j, const FileField &obj) {
        HA3_PTR_TO_JSON(contentType, contentType_);
        if (obj.content_) {
          j["content"] = "<IStream object>";
        }
        HA3_PTR_TO_JSON(filename, filename_);
      }

      friend void from_json(const Json &j, FileField &obj) {
        HA3_PTR_FROM_JSON(contentType, contentType_);
        HA3_FROM_JSON(content, content_);
        HA3_PTR_FROM_JSON(filename, filename_);
      }

    public:
      FileField() = default;
      FileField(const FileField &) = default;
      FileField(FileField &&) = default;
      FileField(const Json &obj) { from_json(obj, *this); }

      virtual ~FileField()  = default;

      FileField &operator=(const FileField &) = default;
      FileField &operator=(FileField &&) = default;

      virtual void validate() const override {}

      virtual void fromMap(const Json &obj) override {
        from_json(obj, *this);
        validate();
      }

      virtual Json toMap() const override {
        Json obj;
        to_json(obj, *this);
        return obj;
      }

      virtual bool empty() const override {
        return contentType_ == nullptr && content_ == nullptr &&
               filename_ == nullptr;
      }

      bool hasContentType() const { return this->contentType_ != nullptr; }
      std::string contentType() const {
        HA3_PTR_GET_DEFAULT(contentType_, "");
      }
      FileField &setContentType(const std::string &contentType) {
        HA3_PTR_SET_VALUE(contentType_, contentType);
      }
      FileField &setContentType(std::string &&contentType) {
        HA3_PTR_SET_RVALUE(contentType_, contentType);
      }

      bool hasContent() const { return this->content_ != nullptr; }
      std::shared_ptr<IStream> content() const { HA3_GET(content_); }
      FileField &setContent(std::shared_ptr<IStream> content) {
        HA3_SET_VALUE(content_, content);
      }

      bool hasFilename() const { return this->filename_ != nullptr; }
      std::string filename() const { HA3_PTR_GET_DEFAULT(filename_, ""); }
      FileField &setFilename(const std::string &filename) {
        HA3_PTR_SET_VALUE(filename_, filename);
      }
      FileField &setFilename(std::string &&filename) {
        HA3_PTR_SET_RVALUE(filename_, filename);
      }


    protected:
      // the name of the file
      std::shared_ptr<std::string> filename_ = nullptr;

      // the MIME of the file
      std::shared_ptr<std::string> contentType_ = nullptr;

      // the content of the file
      std::shared_ptr<IStream> content_ = nullptr;
    };

    class FileFormStream : public IStream {
    public:
      FileFormStream() = default;
      FileFormStream(const Json obj) : form_(obj) {}

      virtual std::shared_ptr<IStream> clone() const override {
    // 使用拷贝构造函数创建新的ISStream实例
        return std::make_shared<FileFormStream>(*this);
      }

      virtual ~FileFormStream() { curl_mime_free(mime_); }

      /**
       * @note This is a specail IStream class whose read method is implemented by
       * libcurl
       */
      virtual size_t read(char *buffer, size_t expectSize) override {
        return expectSize;
      }

      virtual bool isFinished() const override {
        return true;
      }

      const Json& form() const { return form_; }
      curl_mime *mime() const { return mime_; }
      void setMine(curl_mime *mine) { mime_ = mine; }

    protected:
      curl_mime *mime_ = nullptr;
      Json form_ = nullptr;
    };

  } // namespace Http
} // namespace AlibabaCloud
#endif