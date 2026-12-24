#include "httplib.h"
#include "json.hpp"
#include "domain/models.hpp"
#include "storage/file_header.hpp"

#include <cstdlib>
#include <iostream>
#include <string>

using namespace std;
using json = nlohmann::json;

// Which website (Tier 1) is allowed to call this backend API
string ALLOWED_ORIGIN = "*";

// Reads an environment variable, or returns fallback if not set
string getSetting(const char* envName, string fallback) {
    const char* value = getenv(envName);
    if (value != nullptr && value[0] != '\0') {
        return string(value);
    }
    return fallback;
}

// Attaches CORS headers so the browser on Tier 1 can talk to Tier 2
void addCorsHeaders(const httplib::Request&, httplib::Response& res) {
    res.set_header("Access-Control-Allow-Origin", ALLOWED_ORIGIN);
    res.set_header("Access-Control-Allow-Methods", "GET, POST, PUT, OPTIONS");
    res.set_header("Access-Control-Allow-Headers", "Content-Type, Authorization, X-Token");
}

// Browsers send an OPTIONS check before POST/PUT across two different IPs
void handleOptions(const httplib::Request& req, httplib::Response& res) {
    addCorsHeaders(req, res);
    res.status = 204;
}

// Simple health check: GET /api/health
void handleHealth(const httplib::Request&, httplib::Response& res) {
    json reply;
    reply["status"] = "ok";
    reply["service"] = "looproom";
    reply["fixed_rooms"] = looproom::NUM_FIXED_ROOMS;

    res.set_content(reply.dump(), "application/json");
}

int main(int argc, char* argv[]) {
    // Check if the user passed --seed
    bool seedMode = false;
    for (int i = 1; i < argc; i++) {
        if (string(argv[i]) == "--seed") {
            seedMode = true;
        }
    }

    if (seedMode) {
        cout << "[LoopRoom] --seed mode requested (demo seeding will be wired on Day 2).\n";
    }

    // Read host, port, and allowed frontend IP (with defaults for local dev)
    string host = getSetting("HOST", "0.0.0.0");
    int port = stoi(getSetting("PORT", "8080"));
    ALLOWED_ORIGIN = getSetting("ALLOWED_ORIGIN", "*");

    httplib::Server server;

    // Register CORS handlers and our starter /api/health route
    server.Options("/api/.*", handleOptions);
    server.set_post_routing_handler(addCorsHeaders);
    server.Get("/api/health", handleHealth);

    cout << "[LoopRoom] Server running at http://" << host << ":" << port << "\n";
    cout << "[LoopRoom] Allowed CORS origin: " << ALLOWED_ORIGIN << "\n";

    bool started = server.listen(host, port);
    if (!started) {
        cerr << "[LoopRoom] Error: could not start server on port " << port << "\n";
        return 1;
    }

    return 0;
}
