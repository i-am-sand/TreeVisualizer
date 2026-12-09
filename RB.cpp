#include "RB.h"

RB::RB() {
	root = nullptr;
}

RB::~RB() {
	destroy(root);
}

RBNode* RB::get_root() const {
	return root;
}

void RB::destroy(RBNode* v) {
	if (v == nullptr) return;
	destroy(v->left);
	destroy(v->right);
	delete v;
}

RBNode* RB::find_min(RBNode* v) {
	while (v->left != nullptr) {
		v = v->left;
	}
	return v;
}

RBNode* RB::search(int key) {
	RBNode* v = root;
	while (v != nullptr) {
		if (v->key == key) return v;
		if (key < v->key) {
			v = v->left;
		} else {
			v = v->right;
		}
	}
	return nullptr;
}

RBNode* RB::next(int key) {
	RBNode* v = root;
	RBNode* ans = nullptr;
	while (v != nullptr) {
		if (v->key > key) {
			ans = v;
			v = v->left;
		} else {
			v = v->right;
		}
	}
	return ans;
}

void RB::rotate_left(RBNode* v) {
	RBNode* right = v->right;
	v->right = right->left;
	if (right->left != nullptr) {
		right->left->parent = v;
	}
	right->parent = v->parent;
	if (v->parent == nullptr) {
		root = right;
	} else if (v == v->parent->left) {
		v->parent->left = right;
	} else {
		v->parent->right = right;
	}
	right->left = v;
	v->parent = right;
}

void RB::rotate_right(RBNode* v) {
	RBNode* left = v->left;
	v->left = left->right;
	if (left->right != nullptr) {
		left->right->parent = v;
	}
	left->parent = v->parent;
	if (v->parent == nullptr) {
		root = left;
	} else if (v == v->parent->right) {
		v->parent->right = left;
	} else {
		v->parent->left = left;
	}
	left->right = v;
	v->parent = left;
}

void RB::insert(int key) {
	if (search(key) != nullptr) return;
	RBNode* v = new RBNode{key, true, nullptr, nullptr, nullptr};
	RBNode* par = nullptr;
	RBNode* cur = root;
	while (cur != nullptr) {
		par = cur;
		if (key < cur->key) {
			cur = cur->left;
		} else {
			cur = cur->right;
		}
	}
	v->parent = par;
	if (par == nullptr) {
		root = v;
	} else if (key < par->key) {
		par->left = v;
	} else {
		par->right = v;
	}
	insert_fix(v);
}

void RB::insert_fix(RBNode* v) {
	while (v != root && v->parent->red) {
		RBNode* par = v->parent;
		RBNode* grand = par->parent;
		if (par == grand->left) {
			RBNode* uncle = grand->right; // дядя правый
			if (uncle != nullptr && uncle->red) { // дядя красный
				par->red = false;
				uncle->red = false;
				grand->red = true;
				v = grand;
			} else { // дядя черный
				if (v == par->right) { // противофаза
					v = par;
					rotate_left(v);
					par = v->parent;
					grand = par->parent;
				}
				par->red = false; // профаза
				grand->red = true;
				rotate_right(grand);
			}
		} else {
			RBNode* uncle = grand->left; // дядя левый
			if (uncle != nullptr && uncle->red) { // дядя красный
				par->red = false;
				uncle->red = false;
				grand->red = true;
				v = grand;
			} else { // дядя черный
				if (v == par->left) { // противофаза
					v = par;
					rotate_right(v);
					par = v->parent;
					grand = par->parent;
				}
				par->red = false; // профаза
				grand->red = true;
				rotate_left(grand);
			}
		}
	}
	root->red = false;
}

void RB::transplant(RBNode* u, RBNode* v) {
	if (u->parent == nullptr) {
		root = v;
	} else if (u == u->parent->left) {
		u->parent->left = v;
	} else {
		u->parent->right = v;
	}
	if (v != nullptr) {
		v->parent = u->parent;
	}
}

void RB::erase(int key) {
	RBNode* v = search(key);
	if (v == nullptr) return;
	RBNode* target = v;
	if (v->left != nullptr && v->right != nullptr) {
		RBNode* mn = find_min(v->right);
		v->key = mn->key;
		target = mn;
	}
	RBNode* child = (target->left != nullptr) ? target->left : target->right;
	RBNode* par = target->parent;
	bool was_red = target->red;
	transplant(target, child);
	delete target;
	if (!was_red) {
		erase_fix(child, par);
	}
}

void RB::erase_fix(RBNode* v, RBNode* par) {
  while (v != root && (v == nullptr || !v->red)) {
    if (par == nullptr) break;
    if (par->red) {
      if (v == par->left) {
        RBNode* brother = par->right;
        if (brother && brother->right && brother->right->red) {
          brother->red = true;
          par->red = false;
          brother->right->red = false;
          rotate_left(par);
          break;
        } else if (brother && brother->left && brother->left->red) {
          par->red = false;
          rotate_right(brother);
          rotate_left(par);
          break;
        } else {
          if (brother) brother->red = true;
          par->red = false;
          break;
        }
      } else {
        RBNode* brother = par->left;
        if (brother && brother->left && brother->left->red) {
          brother->red = true;
          par->red = false;
          brother->left->red = false;
          rotate_right(par);
          break;
        } else if (brother && brother->right && brother->right->red) {
          par->red = false;
          rotate_left(brother);
          rotate_right(par);
          break;
        } else {
          if (brother) brother->red = true;
          par->red = false;
          break;
        }
      }
    } else {
      if (v == par->left) {
        RBNode* brother = par->right;
        if (brother && brother->red) {
          brother->red = false;
          par->red = true;
          rotate_left(par);
        } else if (brother && brother->right && brother->right->red) {
          brother->right->red = false;
          rotate_left(par);
          break;
        } else if (brother && brother->left && brother->left->red) {
          brother->left->red = false;
          rotate_right(brother);
          rotate_left(par);
          break;
        } else {
          if (brother) brother->red = true;
          v = par;
          par = par->parent;
        }
      } else {
        RBNode* brother = par->left;
        if (brother && brother->red) {
          brother->red = false;
          par->red = true;
          rotate_right(par);
        } else if (brother && brother->left && brother->left->red) {
          brother->left->red = false;
          rotate_right(par);
          break;
        } else if (brother && brother->right && brother->right->red) {
          brother->right->red = false;
          rotate_left(brother);
          rotate_right(par);
          break;
        } else {
          if (brother) brother->red = true;
          v = par;
          par = par->parent;
        }
      }
    }
  }
  if (v != nullptr) v->red = false;
}

void RB::clear() {
  destroy(root);
  root = nullptr;
}