#pragma once
#include <string>

namespace nautilus {
extern int language;                            // 0 English, 1 Russian
const char* L(const char* english);             // the same text in the chosen language; what is not in the table stays as it is
} // namespace nautilus
