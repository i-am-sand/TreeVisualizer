#include "TreeManager.h"
#include <algorithm>
#include <random>

TreeManager::TreeManager() = default;

void TreeManager::set_kind(TreeKind kind) {
  if (kind_ == kind) return;
  kind_ = kind;
  rebuild_current_tree();
}

TreeKind TreeManager::get_kind() const {
  return kind_;
}

void TreeManager::rebuild_current_tree() {
  avl_.clear();
  rb_.clear();
  splay_.clear();
  treap_.clear();
  btree_.set_degree(btree_t_);

  for (int k : keys_) {
    switch (kind_) {
      case TreeKind::AVL: avl_.insert(k); break;
      case TreeKind::RB: rb_.insert(k); break;
      case TreeKind::TREAP: treap_.insert(k); break;
      case TreeKind::SPLAY: splay_.insert(k); break;
      case TreeKind::BTREE: btree_.insert(k); break;
    }
  }
}

void TreeManager::insert_key(int key) {
  if (std::find(keys_.begin(), keys_.end(), key) != keys_.end()) {
    if (kind_ == TreeKind::SPLAY) splay_.search(key);
    return;
  }
  keys_.push_back(key);
  switch (kind_) {
    case TreeKind::AVL: avl_.insert(key); break;
    case TreeKind::RB: rb_.insert(key); break;
    case TreeKind::TREAP: treap_.insert(key); break;
    case TreeKind::SPLAY: splay_.insert(key); break;
    case TreeKind::BTREE: btree_.insert(key); break;
  }
}

void TreeManager::erase_key(int key) {
  auto it = std::find(keys_.begin(), keys_.end(), key);
  if (it == keys_.end()) return;
  keys_.erase(it);
  switch (kind_) {
    case TreeKind::AVL: avl_.erase(key); break;
    case TreeKind::RB: rb_.erase(key); break;
    case TreeKind::TREAP: treap_.erase(key); break;
    case TreeKind::SPLAY: splay_.erase(key); break;
    case TreeKind::BTREE: btree_.erase(key); break;
  }
}

void TreeManager::insert_random(int count, int min_val, int max_val) {
  if (count <= 0 || min_val > max_val) return;
  static std::mt19937 gen(std::random_device{}());
  std::uniform_int_distribution<int> dist(min_val, max_val);

  int added = 0;
  int attempts = 0;
  int max_attempts = count * 20 + 100;
  while (added < count && attempts < max_attempts) {
    ++attempts;
    int val = dist(gen);
    if (std::find(keys_.begin(), keys_.end(), val) == keys_.end()) {
      insert_key(val);
      ++added;
    }
  }
}

void TreeManager::clear() {
  keys_.clear();
  rebuild_current_tree();
}

void TreeManager::set_btree_t(int new_t) {
  btree_t_ = std::max(2, new_t);
  btree_.set_degree(btree_t_);
  if (kind_ == TreeKind::BTREE) {
    for (int k : keys_) btree_.insert(k);
  }
}