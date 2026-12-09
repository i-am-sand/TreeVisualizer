#include "Splay.h"

Splay::Splay() {}

Splay::~Splay() {
  destroy(root);
}

SplayNode* Splay::get_root() const {
  return root;
}

SplayNode* Splay::search(int key) {
  SplayNode* cur = root;
  SplayNode* last = nullptr;
  while (cur != nullptr) {
    last = cur;
    if (cur->key == key) {
      splay(cur);
      return cur;
    }
    if (key < cur->key) {
      cur = cur->left;
    } else {
      cur = cur->right;
    }
  } 
  if (last != nullptr) {
    splay(last);
  }
  return nullptr;
}

void Splay::rotate_left(SplayNode* v) {
  SplayNode* right = v->right;
  SplayNode* par = v->parent;
  v->right = right->left;
  if (right->left != nullptr) {
    right->left->parent = v;
  }
  right->parent = par;
  if (par == nullptr) {
    root = right;
  } else if (par->left == v) {
    par->left = right;
  } else {
    par->right = right;
  }
  right->left = v;
  v->parent = right;
}

void Splay::rotate_right(SplayNode* v) {
  SplayNode* left = v->left;
  SplayNode* par = v->parent;
  v->left = left->right;
  if (left->right != nullptr) {
    left->right->parent = v;
  }
  left->parent = par;
  if (par == nullptr) {
    root = left;
  } else if (par->left == v) {
    par->left = left;
  } else {
    par->right = left;
  }
  left->right = v;
  v->parent = left;
}

void Splay::splay(SplayNode* v) {
  while (v->parent != nullptr) {
    SplayNode* par = v->parent;
    SplayNode* grand = par->parent;
    if (grand == nullptr) {
      // Zig
      if (par->left == v) {
        rotate_right(par);
      } else {
        rotate_left(par);
      }
    } else if (grand->left == par && par->left == v) {
        // Zig-Zig
        rotate_right(grand);
        rotate_right(par);
    } else if (grand->right == par && par->right == v) {
        // Zig-Zig
        rotate_left(grand);
        rotate_left(par);
    } else if (grand->left == par && par->right == v) {
        // Zig-Zag
        rotate_left(par);
        rotate_right(grand);
    } else {
        // Zig-Zag
        rotate_right(par);
        rotate_left(grand);
    }
  }
}

void Splay::insert(int key) {
  if (root == nullptr) {
    root = new SplayNode();
    root->key = key;
    root->left = nullptr;
    root->right = nullptr;
    root->parent = nullptr;
    return;
  }
  SplayNode* cur = root;
  SplayNode* par = nullptr;
  while (cur != nullptr) {
    par = cur;
    if (key < cur->key) {
      cur = cur->left;
    } else if (key > cur->key) {
      cur = cur->right;
    } else {
      splay(cur);
      return;
    }
  }
  SplayNode* v = new SplayNode();
  v->key = key;
  v->left = nullptr;
  v->right = nullptr;
  v->parent = par;
  if (key < par->key) {
    par->left = v;
  } else {
    par->right = v;
  }
  splay(v);
}

void Splay::erase(int key) {
  SplayNode* v = search(key);
  if (v == nullptr) return;
  SplayNode* left = root->left;
  SplayNode* right = root->right;
  if (left != nullptr) {
    left->parent = nullptr;
  }
  if (right != nullptr) {
    right->parent = nullptr;
  }
  delete root;
  if (left == nullptr) {
    root = right;
  } else {
    root = left;
    SplayNode* mx = find_max(root);
    splay(mx);
    root->right = right;
    if (right != nullptr) {
      right->parent = root;
    }
  }
}

SplayNode* Splay::find_max(SplayNode* v) {
  while (v->right != nullptr) {
    v = v->right;
  }
  return v;
}

SplayNode* Splay::find_min(SplayNode* v) {
  while (v->left != nullptr) {
    v = v->left;
  }
  return v;
}

SplayNode* Splay::next(int key) {
  SplayNode* cur = root;
  SplayNode* ans = nullptr;
  while (cur != nullptr) {
    if (cur->key > key) {
      ans = cur;
      cur = cur->left;
    } else {
      cur = cur->right;
    }
  }
  if (ans != nullptr) {
    splay(ans);
  }
  return ans;
}

void Splay::destroy(SplayNode* v) {
  if (v == nullptr) return;
  destroy(v->left);
  destroy(v->right);
  delete v;
}