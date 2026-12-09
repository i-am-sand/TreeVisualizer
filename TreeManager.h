#pragma once
#include <vector>
#include "AVL.h"
#include "RB.h"
#include "Splay.h"
#include "Treap.h"
#include "BTree.h"

enum class TreeKind {
  AVL,
  RB,
  TREAP,
  SPLAY,
  BTREE
};

class TreeManager {
public:
  TreeManager();

  void set_kind(TreeKind kind);
  TreeKind get_kind() const;

  void insert_key(int key);
  void erase_key(int key);
  void insert_random(int count, int min_val = 1, int max_val = 99999);
  void clear();

  const std::vector<int>& get_keys() const { return keys_; }
  AVLNode* get_avl_root() const { return avl_.get_root(); }
  RBNode* get_rb_root() const { return rb_.get_root(); }
  SplayNode* get_splay_root() const { return splay_.get_root(); }
  TreapNode* get_treap_root() const { return treap_.get_root(); }
  BTreeNode* get_btree_root() const { return btree_.get_root(); }

  int get_btree_t() const { return btree_t_; }
  void set_btree_t(int new_t);

private:
  TreeKind kind_ = TreeKind::AVL;
  std::vector<int> keys_;
  int btree_t_ = 2;

  AVL avl_;
  RB rb_;
  Splay splay_;
  Treap treap_;
  BTree btree_{2};

  void rebuild_current_tree();
};