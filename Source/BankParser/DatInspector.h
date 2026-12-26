#pragma once
#include <fstream>
#include <string>
#include <cstdio>
// Read-only probe. It does NOT decode the Plugsound format.
inline std::string inspectDat(const std::string& path) {
  std::ifstream f(path, std::ios::binary | std::ios::ate);
  if (!f) return "cannot open";
  std::string out = "size=" + std::to_string((long long) f.tellg()) + "\n";
  f.seekg(0); char c; char hex[4];
  for (int i = 0; i < 256 && f.get(c); ++i) {
    std::snprintf(hex, sizeof hex, "%02X ", (unsigned char) c);
    out += hex; if (i % 16 == 15) out += "\n";
  }
  return out;
}
