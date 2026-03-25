#pragma once

#include <string>
#include <istream>
#include <ostream>

class Directory;

class Entry {
public:
  explicit Entry(std::string name, Directory* parent)
    : name_(std::move(name)), parent_(parent) {}

  // Важное: класс НЕ абстрактный (по условию), но методы виртуальные.
  virtual ~Entry() = default;

  const std::string& name() const { return name_; }
  void renameTo(const std::string& newName) { name_ = newName; }

  // "rm" здесь — это не delete, а просто скрытие. Да, как корзина, только без пафоса.
  bool isHidden() const { return skryto_; }
  virtual void hide() { skryto_ = true; }
  virtual void restore() { skryto_ = false; }

  Directory* parent() const { return parent_; }
  void setParent(Directory* p) { parent_ = p; }

  // Тип/поведение — через полиморфизм, а не через if-ы в Terminal (иначе будет грустно).
  virtual bool isDirectory() const { return false; }
  virtual void list(std::ostream& out) const;
  virtual void cat(std::ostream& out) const;
  virtual void edit(std::istream& in, std::ostream& out);

protected:
  std::string name_;
  Directory* parent_ = nullptr;
  bool skryto_ = false; 
};

inline void Entry::list(std::ostream& out) const {
  out << "(not a directory)\n";
}

inline void Entry::cat(std::ostream& out) const {
  out << "(not a file)\n";
}

inline void Entry::edit(std::istream&, std::ostream& out) {
  out << "(can't edit this)\n";
}

