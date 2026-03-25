#pragma once

#include "Entry.hpp"
#include "StringUtil.hpp"

#include <memory>
#include <vector>

class Directory : public Entry {
public:
  explicit Directory(std::string name, Directory* parent)
    : Entry(std::move(name), parent) {}

  bool isDirectory() const override { return true; }

  void list(std::ostream& out) const override;

  Entry* findAny(const std::string& name);
  Entry* findVisible(const std::string& name);

  bool add(std::unique_ptr<Entry> child, std::ostream& out);
  std::unique_ptr<Entry> takeAny(const std::string& name);

  std::vector<std::unique_ptr<Entry>>& children() { return children_; }
  const std::vector<std::unique_ptr<Entry>>& children() const { return children_; }

private:
  std::vector<std::unique_ptr<Entry>> children_;
};

inline void Directory::list(std::ostream& out) const {
  // Как в жизни: скрытые не палим, окей? (в условии не сказано, что скрытые тоже нужно палить)
  for (const auto& ch : children_) {
    if (ch->isHidden()) continue;
    out << ch->name();
    if (ch->isDirectory()) out << "/";
    out << "\n";
  }
}

inline Entry* Directory::findAny(const std::string& name) {
  for (auto& ch : children_) {
    if (ch->name() == name) return ch.get();
  }
  return nullptr;
}

inline Entry* Directory::findVisible(const std::string& name) {
  Entry* e = findAny(name);
  if (!e) return nullptr;
  if (e->isHidden()) return nullptr;
  return e;
}

inline bool Directory::add(std::unique_ptr<Entry> child, std::ostream& out) {
  if (!child) return false;
  if (!StringUtil::isValidName(child->name())) {
    out << "bad name\n";
    return false;
  }
  if (findAny(child->name()) != nullptr) {
    out << "already exists: " << child->name() << "\n";
    return false;
  }
  child->setParent(this);
  children_.push_back(std::move(child));
  return true;
}

inline std::unique_ptr<Entry> Directory::takeAny(const std::string& name) {
  for (size_t i = 0; i < children_.size(); i++) {
    if (children_[i]->name() == name) {
      auto ptr = std::move(children_[i]);
      children_.erase(children_.begin() + static_cast<long long>(i));
      return ptr;
    }
  }
  return nullptr;
}

