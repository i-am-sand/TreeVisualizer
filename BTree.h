#pragma once
#include <vector>

struct BTreeNode {
  int t;
  bool leaf;
  std::vector<int> keys;
  std::vector<BTreeNode*> children;
  explicit BTreeNode(int degree, bool is_leaf);
};

class BTree {
public:
  BTree(int degree = 2);
  ~BTree();
  void insert(int key);
  void erase(int key);
  bool search(int key) const;
  BTreeNode* get_root() const;
  void clear();
  void set_degree(int degree);
private:
  int t;
  BTreeNode* root;
  void destroy(BTreeNode* node);
  bool search_node(BTreeNode* node, int key) const;
  void split_child(BTreeNode* parent, int idx, BTreeNode* full_child);
  void insert_non_full(BTreeNode* node, int key);
  int find_key_idx(BTreeNode* node, int key) const;
  void erase_node(BTreeNode* node, int key);
  void erase_from_leaf(BTreeNode* node, int idx);
  void erase_from_non_leaf(BTreeNode* node, int idx);
  int get_pred(BTreeNode* node, int idx);
  int get_succ(BTreeNode* node, int idx);
  void fill(BTreeNode* node, int idx);
  void borrow_from_prev(BTreeNode* node, int idx);
  void borrow_from_next(BTreeNode* node, int idx);
  void merge_nodes(BTreeNode* node, int idx);
};