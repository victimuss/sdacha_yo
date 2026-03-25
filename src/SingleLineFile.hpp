#pragma once

#include "Entry.hpp"

#include <string>



class SingleLineFile : public Entry {
public:
  explicit SingleLineFile(std::string name, Directory* parent)
    : Entry(std::move(name), parent) {}

  void cat(std::ostream& out) const override {
    out << content_ << "\n";
  }

  void edit(std::istream& in, std::ostream& out) override {
    out << "enter one line: ";
    std::string line;
    std::getline(in, line);
    content_ = line; // ну да, всё просто, без лишней драмы
  }

private:
  std::string content_;
};

