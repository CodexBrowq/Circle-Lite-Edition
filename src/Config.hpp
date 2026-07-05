#pragma once
#include "Menu.hpp"

namespace circle::config {

// Both operate on circle_lite.ini next to the DLL. Plain key=value text on
// purpose -- no need to pull in a JSON dependency for four fields.
void save(const circle::menu::MenuState& state);
void load(circle::menu::MenuState& state);

} // namespace circle::config
