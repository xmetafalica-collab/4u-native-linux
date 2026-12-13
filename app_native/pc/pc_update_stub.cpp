// Linux stub for the in-app updater (pc_update.cpp is Windows-only). The notice in pc_updates.cpp still opens the
// release page in the browser.
#include "pc_update.h"

#include <cstdlib>
#include <sstream>
#include <string>
#include <vector>

#include "pc_app.h"

namespace {
PcUpdateConfig g_cfg;
}

void pc_update_init(const PcUpdateConfig& c) { g_cfg = c; }
const PcUpdateConfig& pc_update_config() { return g_cfg; }
bool pc_update_on() { return false; }

PcUpdate pc_update_get() { return PcUpdate{}; }
void pc_update_check() {}
void pc_update_offer(const std::string&, uint64_t, const std::string&) {}
void pc_update_cancel() {}
void pc_update_start() {}
bool pc_update_apply() { return false; }

bool pc_update_fetch(std::string* tag, uint64_t* size, std::string* notes, std::string* error) {
    if (tag) tag->clear();
    if (size) *size = 0;
    if (notes) notes->clear();
    if (error) *error = "not supported on Linux";
    return false;
}

std::string pc_update_result() { return ""; }
std::string pc_update_failure_text(const std::string&, bool) { return ""; }

bool pc_update_newer(const std::string& tag, const std::string& mine) {
    // simple numeric version compare (same rules as the old Parts())
    auto parts = [](std::string v, std::vector<int>* out) {
        while (!v.empty() && (v.front() == ' ' || v.front() == '\t')) v.erase(v.begin());
        if (!v.empty() && (v[0] == 'v' || v[0] == 'V')) v.erase(v.begin());
        size_t cut = 0;
        while (cut < v.size() && ((v[cut] >= '0' && v[cut] <= '9') || v[cut] == '.')) cut++;
        v.resize(cut);
        if (v.empty()) return false;
        std::string part;
        std::istringstream ss(v);
        while (std::getline(ss, part, '.')) {
            if (part.empty() || part.size() > 9) return false;
            out->push_back(std::atoi(part.c_str()));
        }
        return !out->empty();
    };
    std::vector<int> a, b;
    if (!parts(tag, &a) || !parts(mine, &b)) return false;
    for (size_t i = 0; i < std::max(a.size(), b.size()); i++) {
        const int x = i < a.size() ? a[i] : 0, y = i < b.size() ? b[i] : 0;
        if (x != y) return x > y;
    }
    return false;
}

void pc_update_open_page(const std::string& tag) {
    (void)tag;
    // open release page handled by pc_updates.cpp via xdg-open already; nothing here
}

bool pc_update_path_ok(const std::string&) { return true; }
