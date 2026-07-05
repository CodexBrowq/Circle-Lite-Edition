#include "Config.hpp"

#include <fstream>
#include <sstream>
#include <string>

namespace circle::config {

namespace {
constexpr const char* kFileName = "circle_lite.ini";
}

void save(const circle::menu::MenuState& state) {
    std::ofstream out(kFileName, std::ios::trunc);
    if (!out) return;

    out << "showHitboxes=" << (state.showHitboxes ? 1 : 0) << "\n";
    out << "showFpsOverlay=" << (state.showFpsOverlay ? 1 : 0) << "\n";
    out << "checkpointSlot=" << state.checkpointSlot << "\n";
}

void load(circle::menu::MenuState& state) {
    std::ifstream in(kFileName);
    if (!in) return;

    std::string line;
    while (std::getline(in, line)) {
        auto eq = line.find('=');
        if (eq == std::string::npos) continue;

        std::string key = line.substr(0, eq);
        std::string val = line.substr(eq + 1);
        if (val.empty()) continue;

        if (key == "showHitboxes") {
            state.showHitboxes = (val[0] != '0');
        } else if (key == "showFpsOverlay") {
            state.showFpsOverlay = (val[0] != '0');
        } else if (key == "checkpointSlot") {
            try { state.checkpointSlot = std::stoi(val); } catch (...) {}
        }
    }
}

} // namespace circle::config
