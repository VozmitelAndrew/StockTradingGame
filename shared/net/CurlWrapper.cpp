#include "CurlWrapper.h"

size_t curl_handler(char *content, size_t size, size_t nmemb, void* userdata) {
    static_cast<std::string*>(userdata)->append(content, size*nmemb);
    return size*nmemb;
}

CurlWrapper::CurlWrapper() {
    curl = curl_easy_init();
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, &curl_handler);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &this->response);
    curl_easy_setopt(curl, CURLOPT_ACCEPT_ENCODING, "");
}


CurlWrapper::~CurlWrapper() {
    curl_easy_cleanup(curl);
}


CURLcode CurlWrapper::MakeRequest(const std::string &url) {
    response.clear();
    statusCode = 102;

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());


    // Устанавливаем заголовки, как в браузере
    struct curl_slist *headers = NULL;
    headers = curl_slist_append(headers, "User-Agent: Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/91.0.4472.124 Safari/537.36");
    headers = curl_slist_append(headers, "Accept: text/html,application/xhtml+xml,application/xml;q=0.9,image/webp,*/*;q=0.8");
    headers = curl_slist_append(headers, "Accept-Language: en-US,en;q=0.5");
    headers = curl_slist_append(headers, "Connection: keep-alive");
    headers = curl_slist_append(headers, "Upgrade-Insecure-Requests: 1");
    headers = curl_slist_append(headers, "Referer: https://finance.yahoo.com/");

    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);

    const CURLcode result = curl_easy_perform(curl);
    if (result == CURLE_OK) {
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &statusCode);
    }
    else if (result == CURLE_COULDNT_CONNECT ) {
        throw std::runtime_error("Failed to connect to Server");
    }
    else if (result == CURLE_OPERATION_TIMEDOUT ) {
        throw std::runtime_error("Server TimeOut");
    }
    else if (result == CURLE_URL_MALFORMAT  ) {
        throw std::runtime_error("Bad URL");
    }


    curl_slist_free_all(headers);
    return result;
}

std::string CurlWrapper::GenerateURL(const std::string &symbols, const std::chrono::system_clock::time_point &date1,
                                     const std::chrono::system_clock::time_point &date2, const std::string &interval) {
    using namespace std::chrono;
    auto data_1 = std::to_string(duration_cast<seconds>(date1.time_since_epoch()).count());
    auto data_2 = std::to_string(duration_cast<seconds>(date2.time_since_epoch()).count());

    return "https://query1.finance.yahoo.com/v8/finance/chart/" + symbols +
           "?period1=" + data_1 +
           "&period2=" + data_2 +
           "&interval=" + interval +
           "&events=history";
}

std::string CurlWrapper::GetResponse() const {
    return response;
}

long CurlWrapper::GetStatusCode() const {
    return statusCode;
}



