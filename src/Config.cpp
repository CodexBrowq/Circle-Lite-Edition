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

    out << "showHitboxes="    << (state.showHitboxes    ? 1 : 0) << "\n";
    out << "showFpsOverlay="  << (state.showFpsOverlay  ? 1 : 0) << "\n";
    out << "checkpointSlot="  << state.checkpointSlot  << "\n";
    out << "noclip="          << (state.noclip          ? 1 : 0) << "\n";
    out << "godMode="         << (state.godMode         ? 1 : 0) << "\n";
    out << "practiceFix="     << (state.practiceFix     ? 1 : 0) << "\n";
    out << "safeMode="        << (state.safeMode        ? 1 : 0) << "\n";
    out << "noDeathEffect="   << (state.noDeathEffect   ? 1 : 0) << "\n";
    out << "fpsBypass="       << state.fpsBypass        << "\n";
    out << "tpsBypass="       << state.tpsBypass        << "\n";
    out << "speedhack="       << state.speedhack        << "\n";
    out << "noTransition="    << (state.noTransition    ? 1 : 0) << "\n";
    out << "noRespawn="       << (state.noRespawn       ? 1 : 0) << "\n";
    out << "showPulse="       << (state.showPulse       ? 1 : 0) << "\n";
    out << "showHud="         << (state.showHud         ? 1 : 0) << "\n";
    out << "layoutMode="      << (state.layoutMode      ? 1 : 0) << "\n";
    out << "botSlot="         << state.botSlot          << "\n";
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

        auto flag = [&](bool& f) { f = (val[0] != '0'); };
        auto num  = [&](int& n)  { try { n = std::stoi(val); } catch (...) {} };
        auto flt  = [&](float& f){ try { f = std::stof(val); } catch (...) {} };

        if      (key == "showHitboxes")    flag(state.showHitboxes);
        else if (key == "showFpsOverlay")  flag(state.showFpsOverlay);
        else if (key == "checkpointSlot")  num(state.checkpointSlot);
        else if (key == "noclip")          flag(state.noclip);
        else if (key == "godMode")         flag(state.godMode);
        else if (key == "practiceFix")     flag(state.practiceFix);
        else if (key == "safeMode")        flag(state.safeMode);
        else if (key == "noDeathEffect")   flag(state.noDeathEffect);
        else if (key == "fpsBypass")       num(state.fpsBypass);
        else if (key == "tpsBypass")       num(state.tpsBypass);
        else if (key == "speedhack")       flt(state.speedhack);
        else if (key == "noTransition")    flag(state.noTransition);
        else if (key == "noRespawn")       flag(state.noRespawn);
        else if (key == "showPulse")       flag(state.showPulse);
        else if (key == "showHud")         flag(state.showHud);
        else if (key == "layoutMode")      flag(state.layoutMode);
        else if (key == "botSlot")         num(state.botSlot);
    }
}

} // namespace circle::config
