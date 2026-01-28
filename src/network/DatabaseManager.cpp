#include "DatabaseManager.h"
#include <cpr/cpr.h>
#include <nlohmann/json.hpp>
#include <iostream>

using json = nlohmann::json;

void DatabaseManager::saveChatLog(const std::string& userMsg, const std::string& aiMsg) {
    // Run in a separate thread so UI doesn't stutter
    std::thread([userMsg, aiMsg]() {
        
        // 1. Construct JSON payload
        json payload = {
            {"user_message", userMsg},
            {"ai_response", aiMsg},
            {"timestamp", "now()"} // Supabase can handle this, or pass ISO string
        };

        // 2. Send POST request
        cpr::Response r = cpr::Post(
            cpr::Url{SUPABASE_URL},
            cpr::Header{
                {"apikey", API_KEY},
                {"Authorization", std::string("Bearer ") + API_KEY},
                {"Content-Type", "application/json"},
                {"Prefer", "return=minimal"}
            },
            cpr::Body{payload.dump()}
        );

        if (r.status_code != 201) {
            std::cerr << "Database Sync Failed: " << r.text << std::endl;
        }

    }).detach(); // detach() lets the thread run independently
}
