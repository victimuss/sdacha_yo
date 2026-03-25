#pragma once

#include <string>
#include <vector>

namespace StringUtil {
  inline std::vector<std::string> splitWS(const std::string& s) {
    std::vector<std::string> out;
    std::string cur;
    for (char ch : s) {
      if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        if (!cur.empty()) {
          out.push_back(cur);
          cur.clear();
        }
      } else {
        cur.push_back(ch);
      }
    }
    if (!cur.empty()) out.push_back(cur);
    return out;
  }

  inline bool isValidName(const std::string& name) {
    if (name.empty()) return false;
    if (name == "." || name == "..") return false;
    // Это виртуальная ФС, так что правила простые: не даём пробелы и слэши.
    for (char ch : name) {
      if (ch == ' ' || ch == '\t') return false;
      if (ch == '/' || ch == '\\') return false;
    }
    return true;
  }
}

