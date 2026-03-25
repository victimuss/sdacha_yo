#pragma once

#include "Entry.hpp"

#include <string>

class MultiLineFile : public Entry {
public:
  explicit MultiLineFile(std::string name, Directory* parent)
    : Entry(std::move(name), parent) {}

  void cat(std::ostream& out) const override {
    out << content_;
    if (!content_.empty() && content_.back() != '\n') out << "\n";
  }

  void edit(std::istream& in, std::ostream& out) override {
    out << "multiline mode. finish with a single dot '.' on its own line\n";
    std::string line;
    std::string acc;
    while (true) {
      std::getline(in, line);
      if (in.fail()) break;
      if (line == ".") break;
      acc += line;
      acc += "\n";
    }
    content_ = acc;
  }

private:
  std::string content_;
};

