#pragma once

#include "Directory.hpp"
#include "MultiLineFile.hpp"
#include "SingleLineFile.hpp"
#include "StringUtil.hpp"

#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Terminal {
public:
  Terminal() {
    // Корень один, как и в жизни. Дальше уже можно плодить папки сколько угодно.
    koren_ = std::make_unique<Directory>("/", nullptr);
    tekDir_ = koren_.get();
  }

  void run(std::istream& in, std::ostream& out) {
    out << "virtual terminal. type 'help'\n";
    std::string line;
    while (true) {
      out << prompt() << " ";
      if (!std::getline(in, line)) break;
      // Парсер "на троечку": просто split по пробелам/табам, без кавычек и магии.
      auto args = StringUtil::splitWS(line);
      if (args.empty()) continue;

      const std::string& cmd = args[0];
      if (cmd == "exit") return;
      if (cmd == "help") { cmdHelp(out); continue; }
      if (cmd == "ls") { cmdLs(out); continue; }
      if (cmd == "cd") { cmdCd(args, out); continue; }
      if (cmd == "mkdir") { cmdMkdir(args, out); continue; }
      if (cmd == "touch") { cmdTouch(args, out); continue; }
      if (cmd == "cat") { cmdCat(args, out); continue; }
      if (cmd == "edit") { cmdEdit(args, in, out); continue; }
      if (cmd == "mv") { cmdMv(args, out); continue; }
      if (cmd == "rm") { cmdRm(args, out); continue; }
      if (cmd == "restore") { cmdRestore(args, out); continue; }

      out << "unknown command: " << cmd << "\n";
    }
  }

private:
  std::unique_ptr<Directory> koren_;
  Directory* tekDir_ = nullptr; // cwd, только по-русски (ну почти)

  std::string prompt() const {
    return pathOf(tekDir_) + ">";
  }

  static std::string pathOf(const Directory* dir) {
    // Сбор пути через parent. Да, не самый быстрый, зато понятный (я не гений, я студент).
    std::vector<std::string> parts;
    const Directory* cur = dir;
    while (cur != nullptr && cur->parent() != nullptr) {
      parts.push_back(cur->name());
      cur = cur->parent();
    }
    std::string path = "/";
    for (auto it = parts.rbegin(); it != parts.rend(); ++it) {
      path += *it;
      path += "/";
    }
    if (path.size() > 1 && path.back() == '/') path.pop_back();
    return path;
  }

  void cmdHelp(std::ostream& out) const {
    out
      << "help\nexit\nls\ncd <name|..|/>\ncat <file>\n"
      << "touch <name> [single|multi]\nmkdir <name>\nrm <name>\nrestore <name>\n"
      << "mv <old> <new>\nedit <file>\n";
  }

  void cmdLs(std::ostream& out) const {
    tekDir_->list(out);
  }

  void cmdCd(const std::vector<std::string>& args, std::ostream& out) {
    if (args.size() < 2) { out << "usage: cd <name|..|/>\n"; return; }
    const std::string& target = args[1];

    if (target == "/") { tekDir_ = koren_.get(); return; }
    if (target == "..") {
      if (tekDir_->parent() == nullptr) {
        out << "already at root\n";
        return;
      }
      tekDir_ = tekDir_->parent();
      return;
    }

    Entry* e = tekDir_->findVisible(target);
    if (!e) { out << "not found: " << target << "\n"; return; }
    if (!e->isDirectory()) { out << "not a directory: " << target << "\n"; return; }
    tekDir_ = static_cast<Directory*>(e);
  }

  void cmdMkdir(const std::vector<std::string>& args, std::ostream& out) {
    if (args.size() < 2) { out << "usage: mkdir <name>\n"; return; }
    std::string name = args[1];
    if (!StringUtil::isValidName(name)) { out << "bad name\n"; return; }
    tekDir_->add(std::make_unique<Directory>(name, tekDir_), out);
  }

  void cmdTouch(const std::vector<std::string>& args, std::ostream& out) {
    if (args.size() < 2) { out << "usage: touch <name> [single|multi]\n"; return; }
    std::string name = args[1];
    if (!StringUtil::isValidName(name)) { out << "bad name\n"; return; }

    std::string mode = "single";
    if (args.size() >= 3) mode = args[2];

    if (mode == "single") {
      tekDir_->add(std::make_unique<SingleLineFile>(name, tekDir_), out);
    } else if (mode == "multi") {
      tekDir_->add(std::make_unique<MultiLineFile>(name, tekDir_), out);
    } else {
      out << "unknown mode: " << mode << " (use single|multi)\n";
    }
  }

  void cmdCat(const std::vector<std::string>& args, std::ostream& out) {
    if (args.size() < 2) { out << "usage: cat <file>\n"; return; }
    Entry* e = tekDir_->findVisible(args[1]);
    if (!e) { out << "not found: " << args[1] << "\n"; return; }
    e->cat(out);
  }

  void cmdEdit(const std::vector<std::string>& args, std::istream& in, std::ostream& out) {
    if (args.size() < 2) { out << "usage: edit <file>\n"; return; }
    Entry* e = tekDir_->findVisible(args[1]);
    if (!e) { out << "not found: " << args[1] << "\n"; return; }
    e->edit(in, out);
  }

  void cmdMv(const std::vector<std::string>& args, std::ostream& out) {
    if (args.size() < 3) { out << "usage: mv <old> <new>\n"; return; }
    const std::string& oldName = args[1];
    const std::string& newName = args[2];
    if (!StringUtil::isValidName(newName)) { out << "bad new name\n"; return; }

    Entry* e = tekDir_->findAny(oldName);
    if (!e) { out << "not found: " << oldName << "\n"; return; }
    if (tekDir_->findAny(newName) != nullptr) { out << "already exists: " << newName << "\n"; return; }
    e->renameTo(newName);
  }

  void cmdRm(const std::vector<std::string>& args, std::ostream& out) {
    if (args.size() < 2) { out << "usage: rm <name>\n"; return; }
    // rm — мягкий: просто прячем, не удаляем из вектора.
    Entry* e = tekDir_->findVisible(args[1]);
    if (!e) { out << "not found: " << args[1] << "\n"; return; }
    e->hide();
  }

  void cmdRestore(const std::vector<std::string>& args, std::ostream& out) {
    if (args.size() < 2) { out << "usage: restore <name>\n"; return; }
    Entry* e = tekDir_->findAny(args[1]);
    if (!e) { out << "not found: " << args[1] << "\n"; return; }
    e->restore();
  }
};

