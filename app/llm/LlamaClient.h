
#pragma once
#include <string>
class LlamaClient {
public:
    void Configure(const std::string& baseUrl, const std::string& model){ m_url=baseUrl; m_model=model; }
    std::string Chat(const std::string& userText); // OpenAI-compatible minimal via libcurl
private:
    std::string m_url="http://127.0.0.1:8080/v1"; std::string m_model="llama-3.1-8b-instruct";
};
