#ifndef HA3_HTTP_CURL_H_
#define HA3_HTTP_CURL_H_

#include <curl/curl.h>
#include <util/Stream.hpp>
#include <http/Form.hpp>
#include <http/URL.hpp>
#include <memory>
#include <string>
#include <algorithm>
#include <functional>

namespace AlibabaCloud {
namespace Http {


//forward declaration
inline size_t readFileFiled(char *buffer, size_t size, size_t nitems, void *userdata);
inline size_t readIStream(char *buffer, size_t size, size_t nitems, void *userdata);

/**
 * @brief Converts a string to lowercase.
 */
inline std::string toLower(const std::string& str) {
  std::string lower;
  lower.resize(str.size());
  std::transform(str.begin(), str.end(), lower.begin(), ::tolower);
  return lower;
}

/**
 * @brief Callback function for writing HTTP headers.
 * @param buffer The header data.
 * @param size Size of each element.
 * @param nitems Number of elements.
 * @param userdata User data (Header instance).
 * @return Number of bytes processed.
 */
inline size_t writeHeader(char *buffer, size_t size, size_t nitems, void *userdata) {
  auto header = static_cast<Header *>(userdata);
  std::string s(buffer, size * nitems);
  auto pos = s.find(':');
  if (pos == std::string::npos) {
    // It might be an HTTP request line, response line, or blank line.
    return size * nitems;
  }
  header->emplace(s.substr(0, pos), s.substr(pos + 2));
  header->emplace(toLower(s.substr(0, pos)), s.substr(pos + 2));
  return size * nitems;
}

/**
 * @brief Sets the request body for a cURL handle.
 * @param easyHandle The cURL handle.
 * @param body The stream containing the request body.
 */
inline void setCurlRequestBody(CURL *easyHandle,
                               std::shared_ptr<IStream> body) {
  if (!body) {
    return;
  }
  auto fileform = std::dynamic_pointer_cast<FileFormStream>(body);
  if (fileform) {
    curl_mimepart *part;
    fileform->setMine(curl_mime_init(easyHandle));
    auto mime = fileform->mime();
    Json form = fileform->form();
    std::shared_ptr<FileField> file;
    std::string fileKey = "";
    for (auto it = form.begin(); it != form.end(); ++it) {
      if (isFileFiled(it.value())) {
        file = std::make_shared<FileField>(it.value());
        fileKey = it.key();
        continue;
      }
      part = curl_mime_addpart(mime);
      auto key = it.key();
      auto value = it.value();
      std::string data = "";
      if (value.is_string()) {
        data = value;
      } else {
        data = value.dump();
      }
      curl_mime_name(part, key.c_str());
      curl_mime_data(part, data.c_str(), CURL_ZERO_TERMINATED);
    }

    if (file != nullptr && !file->empty()) {
      part = curl_mime_addpart(mime);
      curl_mime_name(part, fileKey.c_str());
      curl_mime_filename(part, file->filename().c_str());
      curl_mime_type(part, file->contentType().c_str());
      curl_mime_data_cb(part, CURL_ZERO_TERMINATED,
                        readFileFiled,
                        nullptr,
                        nullptr,
                        file.get());
    }
    curl_easy_setopt(easyHandle, CURLOPT_MIMEPOST, mime);
    return;
  }
  auto is = std::dynamic_pointer_cast<IStream>(body);
  if (is) {
    Stream::reset(body);
    std::string bodyContent = Stream::readAsString(body);
    if (!bodyContent.empty()) {
      // 使用 CURLOPT_POSTFIELDS 而不是 CURLOPT_COPYPOSTFIELDS
      // 确保在 curl_easy_perform 执行期间字符串仍然有效
      curl_easy_setopt(easyHandle, CURLOPT_POSTFIELDSIZE, static_cast<long>(bodyContent.length()));
      curl_easy_setopt(easyHandle, CURLOPT_COPYPOSTFIELDS, bodyContent.c_str());
    } else {
      curl_easy_setopt(easyHandle, CURLOPT_POSTFIELDS, "");
      curl_easy_setopt(easyHandle, CURLOPT_POSTFIELDSIZE, 0L);
    }
    return;
   }
  return;
}


/**
 * @brief Callback function for reading file content from a FileField.
 * @param buffer Output buffer.
 * @param size Size of each element.
 * @param nitems Number of elements.
 * @param userdata Pointer to a FileField.
 * @return Number of bytes read.
 */
inline size_t readFileFiled(char *buffer, size_t size, size_t nitems, void *userdata) {
  auto ff = static_cast<FileField *>(userdata);
  if (ff == nullptr)
    return 0;
  auto f = ff->content();
  if (f == nullptr)
    return 0;
  return f->read(buffer, size * nitems);
}

/**
 * @brief Callback function for reading data from an IStream.
 * @param buffer Output buffer.
 * @param size Size of each element.
 * @param nitems Number of elements.
 * @param userdata Pointer to an IStream.
 * @return Number of bytes read.
 */
inline size_t readIStream(char *buffer, size_t size, size_t nitems, void *userdata) {
  auto f = static_cast<IStream *>(userdata);
  if (f == nullptr)
    return 0;
  return f->read(buffer, size * nitems);
}

/**
 * @brief Sets the proxy configuration for a cURL handle.
 * @param curl The cURL handle.
 * @param proxy The proxy URL.
 */
inline void setCurlProxy(CURL *curl, const std::string &proxy) {
  URL url(proxy);
  std::string out = url.host() + ":" + std::to_string(url.port());
  curl_easy_setopt(curl, CURLOPT_PROXY, out.c_str());
  if (!url.userInfo().empty()) {
    curl_easy_setopt(curl, CURLOPT_PROXYUSERPWD, url.userInfo().c_str());
  }
}

/**
 * @brief Sets HTTP headers for a cURL handle.
 * @param curl The cURL handle.
 * @param header The HTTP headers.
 * @return A pointer to the curl_slist of headers.
 */
inline curl_slist *setCurlHeader(CURL *curl, const Http::Header &header) {
  curl_slist *list = nullptr;
  for (const auto &p : header) {
    std::string firstLowerCase = p.first;
    std::transform(firstLowerCase.begin(), firstLowerCase.end(), firstLowerCase.begin(), ::tolower);

    std::string modifiedSecond = p.second;
    if (firstLowerCase == "content-type") {
      const std::string boundaryPrefix = "multipart/form-data; boundary=";
      if (p.second.compare(0, boundaryPrefix.size(), boundaryPrefix) == 0) {
        modifiedSecond = "multipart/form-data";
      }
    }
    list = curl_slist_append(list, (p.first + ": " + modifiedSecond).c_str());
  }
  curl_easy_setopt(curl, CURLOPT_HTTPHEADER, list);
  return list;
}

/**
 * @brief Debug callback for cURL to log request/response details.
 * @param handle The cURL handle.
 * @param type The type of information (e.g., header, data).
 * @param data The data buffer.
 * @param size Size of the data.
 * @param userptr User data.
 * @return Always returns 0.
 */
inline int debugFunction(CURL *handle, curl_infotype type, char *data, size_t size, void *userptr) {
  switch (type) {
  case CURLINFO_TEXT:
    std::cerr << "Request Info:" << data << std::endl;
    break;
  case CURLINFO_HEADER_OUT:
    std::cerr << "Request Header:" << std::endl;
    std::cerr << std::string(data, size) << std::endl;
    break;
  case CURLINFO_HEADER_IN:
    std::cerr << "Response Header:" << std::endl;
    std::cerr << std::string(data, size) << std::endl;
    break;
  case CURLINFO_DATA_OUT:
    std::cerr << "Request Body:" << std::endl;
    std::cerr << std::string(data, size) << std::endl;
    break;
  case CURLINFO_DATA_IN:
    std::cerr << "Response Body:" << std::endl;
    std::cerr << std::string(data, size) << std::endl;
    break;
  default: /* in case a new one is introduced to shock us */
    return 0;
  }

  return 0;
}

} // namespace Http
} // namespace AlibabaCloud

#endif // HA3_HTTP_CURL_H_
