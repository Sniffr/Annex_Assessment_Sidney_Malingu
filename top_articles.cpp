#include <string>
#include <vector>
#include <utility>
#include <algorithm>
#include <memory>
#include <curl/curl.h>
#include <json/json.h>

using namespace std;

// curl needs a write cb to dump bytes into our string
static size_t wcb(void* p, size_t s, size_t n, string* o) {
    size_t t = s * n;
    o->append((char*)p, t);
    return t;
}

static string get(const string& url) {
    CURL* c = curl_easy_init();
    string r;
    if (!c) return r;
    curl_easy_setopt(c, CURLOPT_URL, url.c_str());
    curl_easy_setopt(c, CURLOPT_WRITEFUNCTION, wcb);
    curl_easy_setopt(c, CURLOPT_WRITEDATA, &r);
    curl_easy_setopt(c, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(c, CURLOPT_TIMEOUT, 30L);
    curl_easy_perform(c);
    curl_easy_cleanup(c);
    return r;
}

vector<string> topArticles(int n) {
    vector<pair<int, string>> arts;
    const string base = "https://jsonmock.hackerrank.com/api/articles?page=";

    Json::CharReaderBuilder bld;
    string errs;
    unique_ptr<Json::CharReader> rd(bld.newCharReader());

    // hit page 1 first to learn total_pages
    Json::Value root;
    string body = get(base + "1");
    if (!rd->parse(body.c_str(), body.c_str() + body.size(), &root, &errs)) return {};
    int pages = root.get("total_pages", 1).asInt();

    for (int p = 1; p <= pages; p++) {
        if (p > 1) {
            body = get(base + to_string(p));
            root = Json::Value();
            if (!rd->parse(body.c_str(), body.c_str() + body.size(), &root, &errs)) continue;
        }
        // title falls back to story_title; skip rows with neither
        for (const auto& a : root["data"]) {
            string t;
            if (a.isMember("title") && a["title"].isString()) t = a["title"].asString();
            if (t.empty() && a.isMember("story_title") && a["story_title"].isString())
                t = a["story_title"].asString();
            if (t.empty()) continue;

            int nc = 0;
            if (a.isMember("num_comments") && a["num_comments"].isNumeric())
                nc = (int)a["num_comments"].asDouble();

            arts.push_back({nc, t});
        }
    }

    // most comments first, ties broken by title desc
    sort(arts.begin(), arts.end(), [](auto& x, auto& y) {
        if (x.first != y.first) return x.first > y.first;
        return x.second > y.second;
    });

    vector<string> out;
    for (int i = 0; i < n && i < (int)arts.size(); i++) out.push_back(arts[i].second);
    return out;
}

int main() {
    // This calls your function and asks for the top 5 articles
    auto results = topArticles(5);

    for (const auto& title : results) {
        printf("%s\n", title.c_str());
    }
    return 0;
}
