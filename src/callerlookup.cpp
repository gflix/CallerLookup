/**
 * callerlookup.cpp
 * Yate module for caller name lookup via REST API
 */

#include <yatephone.h>
#include <curl/curl.h>

using namespace TelEngine;
namespace {

static size_t writeCallback(void* contents, size_t size, size_t nmemb, void* userp)
{
    ((String*)userp)->append((char*)contents, size * nmemb);
    return size * nmemb;
}

class CallerLookupModule : public Module
{
public:
    CallerLookupModule();
    virtual ~CallerLookupModule();
    virtual void initialize();
    String lookupCaller(const String& number);
private:
    bool m_init;
    String m_apiUrl;
    int m_timeout;
};

class CallerLookupHandler : public MessageHandler
{
public:
    CallerLookupHandler(int prio)
        : MessageHandler("call.preroute", prio, "callerlookup")
    { }
    virtual bool received(Message& msg);
};

static CallerLookupModule s_module;

String CallerLookupModule::lookupCaller(const String& number)
{
    if (m_apiUrl.null())
        return String::empty();

    String url = m_apiUrl;
    url.append(number);
    url.append("/");

    CURL* curl = curl_easy_init();
    if (!curl) {
        Debug(this, DebugWarn, "Failed to initialize CURL");
        return String::empty();
    }

    String response;
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, m_timeout);
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT_MS, m_timeout / 2);

    CURLcode res = curl_easy_perform(curl);
    long httpCode = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpCode);
    curl_easy_cleanup(curl);

    if (res != CURLE_OK) {
        Debug(this, DebugWarn, "CURL error for %s: %s", number.c_str(), curl_easy_strerror(res));
        return String::empty();
    }

    if (httpCode != 200) {
        Debug(this, DebugWarn, "HTTP %ld for %s", httpCode, number.c_str());
        return String::empty();
    }

    response.trimBlanks();
    Debug(this, DebugInfo, "Lookup %s -> %s", number.c_str(), response.c_str());
    return response;
}

bool CallerLookupHandler::received(Message& msg)
{
    String caller = msg.getValue("caller");
    if (caller.null())
        return false;

    String name = s_module.lookupCaller(caller);
    if (name)
        msg.setParam("callername", name);

    return false;
}

CallerLookupModule::CallerLookupModule()
    : Module("callerlookup", "misc"), m_init(false), m_timeout(3000)
{
    Output("Loaded module CallerLookup");
}

CallerLookupModule::~CallerLookupModule()
{
    Output("Unloading module CallerLookup");
}

void CallerLookupModule::initialize()
{
    Output("Initializing module CallerLookup");

    Configuration cfg(Engine::configFile("callerlookup"));
    m_apiUrl = cfg.getValue("general", "api_url");
    m_timeout = cfg.getIntValue("general", "timeout", 3000);
    int priority = cfg.getIntValue("general", "priority", 90);

    if (m_apiUrl.null()) {
        Debug(this, DebugWarn, "No api_url configured, module disabled");
        return;
    }

    if (!m_init) {
        setup();
        Engine::install(new CallerLookupHandler(priority));
        m_init = true;
    }
}

}; // anonymous namespace

/* vi: set ts=8 sw=4 sts=4 noet: */
