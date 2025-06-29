#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <unistd.h>
#include <arpa/inet.h>
#include <sqlite3.h>
#include <cstring>
#include <thread>
#include <cmath>
#include <limits>

#define PORT 4567
#define MAX_CLIENTS 5
#define INITIAL_BUFFER_SIZE 4096

// 日志记录函数
void log_error(const std::string& message) {
    std::ofstream log_file("server_error.log", std::ios::app);
    if (log_file.is_open()) {
        log_file << message << std::endl;
        log_file.close();
    }
}

// 创建考勤记录表
void create_attendance_table(sqlite3 *db) {
    const char *sql = "CREATE TABLE IF NOT EXISTS attendance ("
                      "name TEXT NOT NULL,"
                      "employee_id TEXT NOT NULL,"
                      "punch_time TEXT NOT NULL);";
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        std::string error_msg = "创建表失败: " + std::string(sqlite3_errmsg(db));
        log_error(error_msg);
        std::cerr << error_msg << std::endl;
        return;
    }
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        std::string error_msg = "执行 SQL 语句失败: " + std::string(sqlite3_errmsg(db));
        log_error(error_msg);
        std::cerr << error_msg << std::endl;
    }
    sqlite3_finalize(stmt);
}

// 处理客户端连接
void handle_client(int client_socket) {
    std::vector<char> buffer(INITIAL_BUFFER_SIZE);
    std::vector<char> all_data;
    ssize_t bytes_received;

    // 循环接收数据
    while ((bytes_received = recv(client_socket, buffer.data(), buffer.size(), 0)) > 0) {
        all_data.insert(all_data.end(), buffer.begin(), buffer.begin() + bytes_received);
    }

    if (bytes_received == -1) {
        std::string error_msg = "接收数据失败: " + std::string(strerror(errno));
        log_error(error_msg);
        std::cerr << error_msg << std::endl;
        close(client_socket);
        return;
    }

    if (all_data.empty()) {
        close(client_socket);
        return;
    }

    std::string data(all_data.begin(), all_data.end());

    // 处理打卡记录请求
    if (data.substr(0, 7) == "RECORD:") {
        size_t name_pos = data.find(':', 7);
        size_t id_pos = data.find(':', name_pos + 1);
        size_t time_pos = data.find(':', id_pos + 1);

        if (name_pos != std::string::npos && id_pos != std::string::npos && time_pos != std::string::npos) {
            std::string name = data.substr(7, name_pos - 7);
            std::string id = data.substr(name_pos + 1, id_pos - name_pos - 1);
            std::string punch_time = data.substr(id_pos + 1);

            sqlite3 *db;
            if (sqlite3_open("users.db", &db) != SQLITE_OK) {
                std::string error_msg = "无法打开数据库: " + std::string(sqlite3_errmsg(db));
                log_error(error_msg);
                std::cerr << error_msg << std::endl;
                const char *response = "记录失败";
                send(client_socket, response, strlen(response), 0);
                close(client_socket);
                return;
            }

            create_attendance_table(db);

            const char *sql = "INSERT INTO attendance (name, employee_id, punch_time) VALUES (?, ?, ?);";
            sqlite3_stmt *stmt;
            int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
            if (rc != SQLITE_OK) {
                std::string error_msg = "准备 SQL 语句失败: " + std::string(sqlite3_errmsg(db));
                log_error(error_msg);
                std::cerr << error_msg << std::endl;
                const char *response = "记录失败";
                send(client_socket, response, strlen(response), 0);
                sqlite3_close(db);
                close(client_socket);
                return;
            }

            sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_STATIC);
            sqlite3_bind_text(stmt, 2, id.c_str(), -1, SQLITE_STATIC);
            sqlite3_bind_text(stmt, 3, punch_time.c_str(), -1, SQLITE_STATIC);

            rc = sqlite3_step(stmt);
            if (rc == SQLITE_DONE) {
                const char *response = "记录成功";
                send(client_socket, response, strlen(response), 0);
            } else {
                std::string error_msg = "插入数据失败: " + std::string(sqlite3_errmsg(db));
                log_error(error_msg);
                std::cerr << error_msg << std::endl;
                const char *response = "记录失败";
                send(client_socket, response, strlen(response), 0);
            }

            sqlite3_finalize(stmt);
            sqlite3_close(db);
        } else {
            const char *response = "数据格式错误";
            send(client_socket, response, strlen(response), 0);
        }
    } else {
        const char *response = "数据格式错误";
        send(client_socket, response, strlen(response), 0);
    }

    close(client_socket);
}

int main() {
    // 创建服务器套接字
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        std::string error_msg = "创建套接字失败: " + std::string(strerror(errno));
        log_error(error_msg);
        std::cerr << error_msg << std::endl;
        return EXIT_FAILURE;
    }

    // 设置服务器地址
    sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // 绑定套接字
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        std::string error_msg = "绑定失败: " + std::string(strerror(errno));
        log_error(error_msg);
        std::cerr << error_msg << std::endl;
        close(server_socket);
        return EXIT_FAILURE;
    }

    // 监听连接
    if (listen(server_socket, MAX_CLIENTS) == -1) {
        std::string error_msg = "监听失败: " + std::string(strerror(errno));
        log_error(error_msg);
        std::cerr << error_msg << std::endl;
        close(server_socket);
        return EXIT_FAILURE;
    }

    // 初始化数据库
    sqlite3 *db;
    if (sqlite3_open("users.db", &db) != SQLITE_OK) {
        std::cerr << "无法打开数据库: " << sqlite3_errmsg(db) << std::endl;
    } else {
        create_attendance_table(db);
        sqlite3_close(db);
    }

    std::cout << "服务器已启动，等待客户端连接..." << std::endl;

    while (true) {
        // 接受客户端连接
        sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_len);
        if (client_socket == -1) {
            std::string error_msg = "接受连接失败: " + std::string(strerror(errno));
            log_error(error_msg);
            std::cerr << error_msg << std::endl;
            continue;
        }

        std::cout << "客户端已连接: " << inet_ntoa(client_addr.sin_addr) << ":" << ntohs(client_addr.sin_port) << std::endl;

        // 使用线程处理客户端请求
        std::thread(handle_client, client_socket).detach();
    }

    // 关闭服务器套接字
    close(server_socket);

    return 0;
}
