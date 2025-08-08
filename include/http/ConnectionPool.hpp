#ifndef ALIBABACLOUD_CURL_CONNECTION_POOL_HPP_
#define ALIBABACLOUD_CURL_CONNECTION_POOL_HPP_

#include <curl/curl.h>
#include <memory>
#include <mutex>
#include <queue>
#include <string>
#include <thread>
#include <chrono>
#include <ctime>

namespace AlibabaCloud {
namespace HA3 {

class CurlConnection {
public:
    explicit CurlConnection(const std::string &host) : host_(host) {
        curl_ = curl_easy_init();
        if (curl_) {
            curl_easy_setopt(curl_, CURLOPT_PRIVATE, this);
            curl_easy_setopt(curl_, CURLOPT_FOLLOWLOCATION, 1L);
            curl_easy_setopt(curl_, CURLOPT_MAXREDIRS, 5L);
            curl_easy_setopt(curl_, CURLOPT_TIMEOUT, 30);
        }
    }

    ~CurlConnection() {
        if (curl_) {
            curl_easy_cleanup(curl_);
            curl_=nullptr;
        }
    }

    CURL* handle() const { return curl_; }
    std::string host() const { return host_; }
    time_t last_used_time() const { return last_used_time_; }
    bool isValid() const{
        return curl_!=nullptr;
    }

    void UpdateLastUsedTime() { if(curl_) last_used_time_ = time(nullptr); }

private:
    CURL* curl_;
    std::string host_;
    time_t last_used_time_;
};

class CurlConnectionPool {
public:
    static CurlConnectionPool& GetInstance() {
        static CurlConnectionPool instance;
        return instance;
    }

    std::shared_ptr<CurlConnection> GetConnection(const std::string &host) {
        std::lock_guard<std::mutex> lock(mutex_);

        std::shared_ptr<CurlConnection> connection;
        std::queue<std::shared_ptr<CurlConnection>> temp_queue;

        while (!connections_.empty()) {
            auto candidate = connections_.front();
            connections_.pop();

            if (candidate->isValid() && candidate->host() == host) {
                candidate->UpdateLastUsedTime();
                connection = candidate;
                break;
            } else {
                temp_queue.push(candidate);
            }
        }

        while (!temp_queue.empty()) {
            connections_.push(temp_queue.front());
            temp_queue.pop();
        }

        if (!connection) {
            connection = CreateConnection(host);
        }

        return connection;
    }

    void ReleaseConnection(std::shared_ptr<CurlConnection> connection) {
        std::lock_guard<std::mutex> lock(mutex_);
        
        // 检查连接是否有效
        if (!connection || !connection->handle()) {
            return; // 忽略无效连接
        }

        // 优先保留有效连接
        std::queue<std::shared_ptr<CurlConnection>> valid_connections;
        while (!connections_.empty()) {
            auto conn = connections_.front();
            connections_.pop();
            if (conn->isValid()) { // 检查句柄有效性
                valid_connections.push(conn);
            }
        }
        connections_ = valid_connections;

        // 管理连接数量
        if (connections_.size() >= static_cast<size_t>(max_idle_connections_)) {
            return; // 直接丢弃当前连接
        }

        connection->UpdateLastUsedTime();
        connections_.push(connection);
    }

    void SetMaxIdleConnections(int max_idle_connections) {
        max_idle_connections_ = max_idle_connections;
    }
    int GetMaxIdleConnections() const {
        return max_idle_connections_;
    }

    void SetKeepAliveTime(int keep_alive_time) {
        keep_alive_time_ = keep_alive_time;
    }
    int GetKeepAliveTime() const {
        return keep_alive_time_;
    }

private:
    CurlConnectionPool()
        : max_idle_connections_(5), keep_alive_time_(10) {
        cleanup_thread_ = std::thread([this]() {
            while (!stop_cleanup_) {
                std::this_thread::sleep_for(std::chrono::seconds(10));
                CleanupConnections();
            }
        });
    }

    ~CurlConnectionPool() {
        stop_cleanup_ = true;
        if (cleanup_thread_.joinable()) {
            cleanup_thread_.join();
        }

        while (!connections_.empty()) {
            connections_.pop();
        }
    }

    std::shared_ptr<CurlConnection> CreateConnection(const std::string &host) {
        return std::make_shared<CurlConnection>(host);
    }

    void CleanupConnections() {
        std::vector<std::shared_ptr<CurlConnection>> to_destroy;
        {
            std::lock_guard<std::mutex> lock(mutex_);
            time_t now = time(nullptr);
            
            std::queue<std::shared_ptr<CurlConnection>> valid;
            while (!connections_.empty()) {
                auto conn = connections_.front();
                connections_.pop();
                if (conn->isValid() && 
                    (now - conn->last_used_time()) <= keep_alive_time_) {
                    valid.push(conn);
                } else {
                    to_destroy.push_back(conn); // 移出锁外销毁
                }
            }
            connections_ = valid;
        }
    
        // 在锁外销毁连接
        to_destroy.clear(); // 触发析构
    }

    std::mutex mutex_;
    std::queue<std::shared_ptr<CurlConnection>> connections_;
    int max_idle_connections_;
    int keep_alive_time_;
    std::thread cleanup_thread_;
    bool stop_cleanup_;
};

} // namespace HA3
} // namespace AlibabaCloud

#endif // ALIBABACLOUD_CURL_CONNECTION_POOL_HPP_
