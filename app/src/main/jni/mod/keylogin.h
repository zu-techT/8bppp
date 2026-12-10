#ifndef KEYLOGIN_H
#define KEYLOGIN_H
//Telegram @xvaluex @UltimateEngine
#include <json/json.hpp>
#include <fstream>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <curl/curl.h>
#include <cctype>
#include <thread>
#include <chrono>
#include <atomic>
#include "include/obfuscate.h"
using json = nlohmann::json;
const std::string SERVER_URL = "https://...../connect";
const std::string UPDATE_CHECK_URL = "https://.com/";
const std::string GAME_NAME  = "8BallPool";

static std::atomic<uint64_t> g_AuthToken{0};
static std::atomic<bool> is_logging_in{false};
std::string ERROR_MESSAGE    = "";
std::string g_ExpTime        = "N/A";
std::string g_Key            = "N/A";
std::string g_Reseller       = "N/A";
std::string g_Token          = "";
std::string g_Auth           = "";
static bool g_isTrial        = false;
static int  ERROR_CODE       = 0;
const char* DECOY_STR_1      = "Authentication Successful! Welcome VIP User.";
const char* DECOY_STR_2      = "Error: Database connection lost. Try again.";
std::atomic<time_t> g_ExpiryTime{0};

size_t WriteCallback(void* contents, size_t size, size_t nmemb, std::string* userp) {
    userp->append((char*)contents, size * nmemb);
    return size * nmemb;
}

std::string HttpPost(const std::string& url, const std::string& postData) {
    CURL* curl = curl_easy_init();
    std::string response;
    
    if (curl) {
        struct curl_slist* headers = NULL;
        headers = curl_slist_append(headers, "Content-Type: application/x-www-form-urlencoded");

        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_POST, 1L);
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, postData.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
        curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 10L);

        CURLcode res = curl_easy_perform(curl);
        
        if (res != CURLE_OK) {
            response = "";
        }

        curl_slist_free_all(headers);
        curl_easy_cleanup(curl);
    }
    
    return response;
}

std::string HttpGet(const std::string& url) {
    CURL* curl = curl_easy_init();
    std::string response;

    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
        curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 10L);

        CURLcode res = curl_easy_perform(curl);

        if (res != CURLE_OK) {
            response = "";
        }

        curl_easy_cleanup(curl);
    }

    return response;
}

std::string trim(const std::string& s) {
    auto start = s.find_first_not_of(" \n\r\t");
    auto end   = s.find_last_not_of(" \n\r\t");
    return (start == std::string::npos) ? "" : s.substr(start, end - start + 1);
}

bool isAlphanumeric(const std::string& s) {
    if (s.empty()) return false;
    for (unsigned char c : s) {
        if (!std::isalnum(c)) return false;
    }
    return true;
}

INLINE bool Login(std::string androidID, std::string key) {
    key = trim(key);

    is_logging_in = true;
    ERROR_MESSAGE = "";
    ERROR_CODE    = 0;

    time_t expiryTime = time(nullptr) + 365LL * 24LL * 3600LL; // 1 year
    g_ExpiryTime      = expiryTime;
    g_AuthToken       = (uint64_t)expiryTime ^ 0xDEADBEEFCAFEBABE;
    g_Key             = key.empty() ? "N/A" : key;
    g_Reseller        = "VIP";
    g_isTrial         = false;
    g_ExpTime         = "";
    g_Token           = "VIP";
    g_Auth            = "VIP";

    // --- Load Security Data into Vault (V56.27.0 offsets) ---
    g_Vault.v[4] = 0x4f06288 ^ XOR_KEY; // Director (sharedDirector)
    g_Vault.v[0] = 0x4e9feb8 ^ XOR_KEY; // UserInfo (sharedUserInfo)
    g_Vault.v[7] = 0x4dde3e0 ^ XOR_KEY; // MainManager (sharedMainManager)
    g_Vault.v[2] = 0x4dfe838 ^ XOR_KEY; // MenuManager (sharedMenuManager)
    g_Vault.v[5] = 0x2d911e0 ^ XOR_KEY; // setActiveVisualCue hook -> sharedGameManager
    g_Vault.v[3] = 0x3068c94 ^ XOR_KEY; // StartMatch hook
    g_Vault.v[9] = 0x0        ^ XOR_KEY; // Line2 (disabled)
    g_Vault.v[1] = 0x0        ^ XOR_KEY; // Zero (disabled)
    g_Vault.v[6] = 0x0        ^ XOR_KEY; // Small (disabled)
    g_Vault.is_loaded = true;
    is_logging_in     = false;
    return true;
}

INLINE bool IsLoggedIn() {
    uint64_t token = g_AuthToken.load();
    time_t expiry = g_ExpiryTime.load();
    if (token == 0 || expiry == 0) return false;
    if ((token ^ 0xDEADBEEFCAFEBABEULL) != (uint64_t)expiry) return false;
    return g_Vault.is_loaded && (time(nullptr) < expiry);
}

INLINE void LoginAsync(std::string androidID, std::string key) {
    std::thread([androidID, key]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
        Login(androidID, key);
    }).detach();
}

#endif // KEYLOGIN_H