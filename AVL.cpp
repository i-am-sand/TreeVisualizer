#include "AVL.h"
#include <algorithm>
AVL::AVL() {}

AVL::~AVL() {
  destroy(root);
}

void AVL::insert(int key) {
  root = insert(key, root);
}

void AVL::erase(int key) {
  root = erase(key, root);
}

AVLNode* AVL::search(int key) {
  return search(key, root);
}

AVLNode* AVL::get_root() const {
  return root;
}

AVLNode* AVL::search(int key, AVLNode* v) {
  if (v == nullptr || key == v->key) {
    return v;
  }
  if (v->key < key) {
    return search(key, v->right);
  } else {
    return search(key, v->left);
  }
}

AVLNode* AVL::next(int key) {
  AVLNode* cur = root, *suc = nullptr;
  while(cur) {
    if (cur->key > key) {
      suc = cur;
      cur = cur->left;
    } else {
      cur = cur->right;
    }
  }
  return suc;
}

AVLNode* AVL::insert(int key, AVLNode* v) {
  if (v == nullptr) {
    AVLNode* cur = new AVLNode();
    cur->key = key;
    cur->height = 1;
    cur->left = cur->right = nullptr;
    return cur;
  } else if (v->key > key) {
    v->left = insert(key, v->left);
  } else if (v->key < key) {
    v->right = insert(key, v->right);
  } else {
    return v;
  }
  update_height(v);
  int diff = get_balance(v);
  if (diff > 1 && key < v->left->key) {
    rotate_right(v);
  } else if (diff > 1 && key > v->left->key) {
    big_rotate_right(v);
  } else if (diff < -1 && key > v->right->key) {
    rotate_left(v);
  } else if (diff < -1 && key < v->right->key) {
    big_rotate_left(v);
  }
  return v;
}

AVLNode* AVL::erase(int key, AVLNode* v) {
  if (!v) return v;
  if (key < v->key) {
    v->left = erase(key, v->left);
  } else if (key > v->key) {
    v->right = erase(key, v->right);
  } else {
    if (!v->left || !v->right) {
      AVLNode* child = v->left ? v->left : v->right;
      delete v;
      return child;
    }
    AVLNode* min_node = find_min(v->right);
    v->key = min_node->key;
    v->right = erase(min_node->key, v->right);
  }
  update_height(v);
  int diff = get_balance(v);
  if (diff > 1 && get_balance(v->left) >= 0) {
    rotate_right(v);
  } else if (diff > 1 && get_balance(v->left) < 0) {
    big_rotate_right(v);
  } else if (diff < -1 && get_balance(v->right) <= 0) {
    rotate_left(v);
  } else if (diff < -1 && get_balance(v->right) > 0) {
    big_rotate_left(v);
  }
  return v;
}

int AVL::get_balance(AVLNode* v) {
  if (v == nullptr) return 0;
  int hl = v->left ? v->left->height : 0;
  int hr = v->right ? v->right->height : 0;
  return hl - hr;
}

void AVL::update_height(AVLNode* v) {
  if (!v) return;
  int hl = v->left ? v->left->height : 0;
  int hr = v->right ? v->right->height : 0;
  v->height = std::max(hl, hr) + 1;
}

void AVL::rotate_left(AVLNode*& v) {
  AVLNode* u = v->right;
  v->right = u->left;
  u->left = v;
  update_height(v);
  update_height(u);
  v = u;
}

void AVL::rotate_right(AVLNode*& v) {
  AVLNode* u = v->left;
  v->left = u->right;
  u->right = v;
  update_height(v);
  update_height(u);
  v = u;
}

void AVL::big_rotate_left(AVLNode*& v) {
  rotate_right(v->right);
  rotate_left(v);
}

void AVL::big_rotate_right(AVLNode*& v) {
  rotate_left(v->left);
  rotate_right(v);
}

AVLNode* AVL::find_min(AVLNode *v) {
  if (!v) return v;
  while (v->left != nullptr) {
    v = v->left;
  }
  return v;
}

void AVL::destroy(AVLNode* v) {
  if (v == nullptr) return;
  destroy(v->left);
  destroy(v->right);
  delete v;
}

void AVL::clear() {
  destroy(root);
  root = nullptr;
}