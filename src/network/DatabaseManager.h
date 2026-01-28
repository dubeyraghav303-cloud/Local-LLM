#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <string>
#include <future> // For async calls

class DatabaseManager {
public:
    // Fire and forget (Async)
    static void saveChatLog(const std::string& userMsg, const std::string& aiMsg);

private:
    // Replace these with your actual Supabase credentials
    static constexpr const char* SUPABASE_URL = "https://your-project-id.supabase.co/rest/v1/chats";
    static constexpr const char* API_KEY = "your-anon-key";
};

#endif // DATABASEMANAGER_H
