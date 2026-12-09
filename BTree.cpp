#include "BTree.h"
#include <algorithm>

BTreeNode::BTreeNode(int degree, bool is_leaf) : t(degree), leaf(is_leaf) {
  keys.reserve(2 * t - 1);
  children.reserve(2 * t);
}

BTree::BTree(int degree) : t(std::max(2, degree)), root(nullptr) {}

BTree::~BTree() {
  destroy(root);
}

void BTree::destroy(BTreeNode* node) {
  if (!node) return;
  for (BTreeNode* ch : node->children) {
    destroy(ch);
  }
  delete node;
}

BTreeNode* BTree::get_root() const {
  return root;
}

bool BTree::search(int key) const {
  return search_node(root, key);
}

bool BTree::search_node(BTreeNode* node, int key) const {
  if (!node) return false;
  int i = 0;
  while (i < (node->keys.size()) && key > node->keys[i]) {
    ++i;
  }
  if (i < (node->keys.size()) && node->keys[i] == key) {
    return true;
  }
  if (node->leaf) {
    return false;
  }
  return search_node(node->children[i], key);
}

void BTree::insert(int key) {
  if (search(key)) return;
  if (!root) {
    root = new BTreeNode(t, true);
    root->keys.push_back(key);
    return;
  }
  if ((root->keys.size()) == 2 * t - 1) {
    BTreeNode* s = new BTreeNode(t, false);
    s->children.push_back(root);
    split_child(s, 0, root);
    int i = (s->keys[0] < key) ? 1 : 0;
    insert_non_full(s->children[i], key);
    root = s;
  } else {
    insert_non_full(root, key);
  }
}

void BTree::split_child(BTreeNode* parent, int idx, BTreeNode* y) {
  BTreeNode* z = new BTreeNode(y->t, y->leaf);
  int mid = t - 1;
  for (int j = 0; j < t - 1; ++j) {
    z->keys.push_back(y->keys[j + t]);
  }
  if (!y->leaf) {
    for (int j = 0; j < t; ++j) {
      z->children.push_back(y->children[j + t]);
    }
  }
  int promoted_key = y->keys[mid];
  y->keys.resize(mid);
  if (!y->leaf) {
    y->children.resize(t);
  }
  parent->children.insert(parent->children.begin() + idx + 1, z);
  parent->keys.insert(parent->keys.begin() + idx, promoted_key);
}

void BTree::insert_non_full(BTreeNode* node, int key) {
  int i = static_cast<int>(node->keys.size()) - 1;
  if (node->leaf) {
    node->keys.push_back(0);
    while (i >= 0 && key < node->keys[i]) {
      node->keys[i + 1] = node->keys[i];
      --i;
    }
    node->keys[i + 1] = key;
  } else {
    while (i >= 0 && key < node->keys[i]) {
      --i;
    }
    ++i;
    if (static_cast<int>(node->children[i]->keys.size()) == 2 * t - 1) {
      split_child(node, i, node->children[i]);
      if (key > node->keys[i]) {
        ++i;
      }
    }
    insert_non_full(node->children[i], key);
  }
}

int BTree::find_key_idx(BTreeNode* node, int key) const {
  int idx = 0;
  while (idx < static_cast<int>(node->keys.size()) && node->keys[idx] < key) {
    ++idx;
  }
  return idx;
}

void BTree::erase(int key) {
  if (!search(key)) return;
  erase_node(root, key);
  if (root->keys.empty()) {
    BTreeNode* old = root;
    if (root->leaf) {
      root = nullptr;
    } else {
      root = root->children[0];
    }
    delete old;
  }
}

void BTree::erase_node(BTreeNode* node, int key) {
  int idx = find_key_idx(node, key);
  int n = static_cast<int>(node->keys.size());

  if (idx < n && node->keys[idx] == key) {
    if (node->leaf) {
      erase_from_leaf(node, idx);
    } else {
      erase_from_non_leaf(node, idx);
    }
  } else {
    if (node->leaf) return;
    bool flag = (idx == n);
    if (static_cast<int>(node->children[idx]->keys.size()) < t) {
      fill(node, idx);
    }
    if (flag && idx > static_cast<int>(node->keys.size())) {
      erase_node(node->children[idx - 1], key);
    } else {
      erase_node(node->children[idx], key);
    }
  }
}

void BTree::erase_from_leaf(BTreeNode* node, int idx) {
  node->keys.erase(node->keys.begin() + idx);
}

void BTree::erase_from_non_leaf(BTreeNode* node, int idx) {
  int k = node->keys[idx];
  if (static_cast<int>(node->children[idx]->keys.size()) >= t) {
    int pred = get_pred(node, idx);
    node->keys[idx] = pred;
    erase_node(node->children[idx], pred);
  } else if (static_cast<int>(node->children[idx + 1]->keys.size()) >= t) {
    int succ = get_succ(node, idx);
    node->keys[idx] = succ;
    erase_node(node->children[idx + 1], succ);
  } else {
    merge_nodes(node, idx);
    erase_node(node->children[idx], k);
  }
}

int BTree::get_pred(BTreeNode* node, int idx) {
  BTreeNode* cur = node->children[idx];
  while (!cur->leaf) {
    cur = cur->children.back();
  }
  return cur->keys.back();
}

int BTree::get_succ(BTreeNode* node, int idx) {
  BTreeNode* cur = node->children[idx + 1];
  while (!cur->leaf) {
    cur = cur->children.front();
  }
  return cur->keys.front();
}

void BTree::fill(BTreeNode* node, int idx) {
  int m = static_cast<int>(node->keys.size());
  if (idx != 0 && static_cast<int>(node->children[idx - 1]->keys.size()) >= t) {
    borrow_from_prev(node, idx);
  } else if (idx != m && static_cast<int>(node->children[idx + 1]->keys.size()) >= t) {
    borrow_from_next(node, idx);
  } else {
    if (idx != m) {
      merge_nodes(node, idx);
    } else {
      merge_nodes(node, idx - 1);
    }
  }
}

void BTree::borrow_from_prev(BTreeNode* node, int idx) {
  BTreeNode* child = node->children[idx];
  BTreeNode* sibling = node->children[idx - 1];

  child->keys.insert(child->keys.begin(), node->keys[idx - 1]);
  if (!child->leaf) {
    child->children.insert(child->children.begin(), sibling->children.back());
    sibling->children.pop_back();
  }
  node->keys[idx - 1] = sibling->keys.back();
  sibling->keys.pop_back();
}

void BTree::borrow_from_next(BTreeNode* node, int idx) {
  BTreeNode* child = node->children[idx];
  BTreeNode* sibling = node->children[idx + 1];

  child->keys.push_back(node->keys[idx]);
  if (!child->leaf) {
    child->children.push_back(sibling->children.front());
    sibling->children.erase(sibling->children.begin());
  }
  node->keys[idx] = sibling->keys.front();
  sibling->keys.erase(sibling->keys.begin());
}

void BTree::merge_nodes(BTreeNode* node, int idx) {
  BTreeNode* child = node->children[idx];
  BTreeNode* sibling = node->children[idx + 1];

  child->keys.push_back(node->keys[idx]);
  for (int k : sibling->keys) {
    child->keys.push_back(k);
  }
  if (!child->leaf) {
    for (BTreeNode* ch : sibling->children) {
      child->children.push_back(ch);
    }
  }

  node->keys.erase(node->keys.begin() + idx);
  node->children.erase(node->children.begin() + idx + 1);
  delete sibling;
}

void BTree::clear() {
  destroy(root);
  root = nullptr;
}

void BTree::set_degree(int degree) {
  clear();
  t = std::max(2, degree);
}
