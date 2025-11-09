
#include "LlamaClient.h"
#include <curl/curl.h>
#include <sstream>
#include <string>

static size_t WriteCb(void* ptr, size_t size, size_t nmemb, void* userdata){
    auto* s = static_cast<std::string*>(userdata);
    s->append(static_cast<const char*>(ptr), size*nmemb);
    return size*nmemb;
}

std::string LlamaClient::Chat(const std::string& userText){
    CURL* curl = curl_easy_init();
    if(!curl) return "(curl init failed)";
    std::ostringstream body;
    auto escUser = userText; // minimal escaping
    for(size_t i=0;i<escUser.size();++i){ if(escUser[i]=='"'){ escUser.insert(i, "\"); ++i; } else if(escUser[i]=='\'){ escUser.insert(i, "\"); ++i; } }
    body << "{"model":""<<m_model<<"","messages":[{"role":"user","content":""<<escUser<<""}],"max_tokens":256}";

    std::string url = m_url; if(!url.empty() && url.back()=='/') url.pop_back(); url += "/v1/chat/completions";
    std::string resp, err;
    struct curl_slist* hdrs = nullptr; hdrs = curl_slist_append(hdrs, "Content-Type: application/json");
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, hdrs);
    curl_easy_setopt(curl, CURLOPT_POST, 1L);
    auto payload = body.str();
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, payload.c_str());
    curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, (long)payload.size());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, &WriteCb);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &resp);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, 15000L);
    curl_easy_setopt(curl, CURLOPT_NOPROXY, "127.0.0.1,localhost");

    CURLcode rc = curl_easy_perform(curl);
    curl_slist_free_all(hdrs);
    curl_easy_cleanup(curl);
    if(rc != CURLE_OK) return "(curl request failed)";

    // naive parse for "content":"..."
    auto p = resp.find(""content":"");
    if(p==std::string::npos) return "(no content)";
    p += 11;
    auto q = resp.find(""", p);
    return resp.substr(p, q-p);
}
