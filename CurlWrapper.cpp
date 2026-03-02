#include "CurlWrapper.h"

size_t curl_handler(char *content, size_t size, size_t nmemb, void* userdata) {
    static_cast<std::string*>(userdata)->append(content, size*nmemb);
    return size*nmemb;
}

CurlWrapper::CurlWrapper() {
    curl = curl_easy_init();
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, &curl_handler);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &this->response);
}


CurlWrapper::~CurlWrapper() {
    curl_easy_cleanup(curl);
}


CURLcode CurlWrapper::MakeRequest(const std::string &url) {
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    return curl_easy_perform(curl);
}

std::string CurlWrapper::GenerateURL(const std::string &symbols, const std::chrono::system_clock::time_point &date1,
                                     const std::chrono::system_clock::time_point &date2, const std::string &interval) {
    using namespace std::chrono;
    auto data_1 = std::to_string(duration_cast<seconds>(date1.time_since_epoch()).count());
    auto data_2 = std::to_string(duration_cast<seconds>(date2.time_since_epoch()).count());

    std::string url = "https://query1.finance.yahoo.com/v7/finance/" + symbols + "?period1=" + data_1 + "&period2=" + data_2
    + "&interval=" + interval + "&events=history";
    return url;
}

std::string CurlWrapper::GetResponse() {
    return this->response;
}



