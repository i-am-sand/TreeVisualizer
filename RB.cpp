#include "RB.h"

RB::RB() {
	root = nullptr;
}

RB::~RB() {
	destroy(root);
}

RBNode* RB::get_root() {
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
	RBNode* r = v->right;
	v->right = r->left;
	if (r->left != nullptr) {
		r->left->parent = v;
	}
	r->parent = v->parent;
	if (v->parent == nullptr) {
		root = r;
	} else if (v == v->parent->left) {
		v->parent->left = r;
	} else {
		v->parent->right = r;
	}
	r->left = v;
	v->parent = r;
}

void RB::rotate_right(RBNode* v) {
	RBNode* l = v->left;
	v->left = l->right;
	if (l->right != nullptr) {
		l->right->parent = v;
	}
	l->parent = v->parent;
	if (v->parent == nullptr) {
		root = l;
	} else if (v == v->parent->right) {
		v->parent->right = l;
	} else {
		v->parent->left = l;
	}
	l->right = v;
	v->parent = l;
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
			RBNode* uncle = grand->right;
			if (uncle != nullptr && uncle->red) {
				par->red = false;
				uncle->red = false;
				grand->red = true;
				v = grand;
			} else {
				if (v == par->right) {
					v = par;
					rotate_left(v);
					par = v->parent;
					grand = par->parent;
				}
				par->red = false;
				grand->red = true;
				rotate_right(grand);
			}
		} else {
			RBNode* uncle = grand->left;
			if (uncle != nullptr && uncle->red) {
				par->red = false;
				uncle->red = false;
				grand->red = true;
				v = grand;
			} else {
				if (v == par->left) {
					v = par;
					rotate_right(v);
					par = v->parent;
					grand = par->parent;
				}
				par->red = false;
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
	RBNode* y = v;
	RBNode* x;
	RBNode* par;
	bool was_red = y->red;
	if (v->left == nullptr) {
		x = v->right;
		par = v->parent;
		transplant(v, v->right);
	} else if (v->right == nullptr) {
		x = v->left;
		par = v->parent;
		transplant(v, v->left);
	} else {
		y = find_min(v->right);
		was_red = y->red;
		x = y->right;
		if (y->parent == v) {
			par = y;
			if (x != nullptr) x->parent = y;
		} else {
			par = y->parent;
			transplant(y, y->right);
			y->right = v->right;
			y->right->parent = y;
		}
		transplant(v, y);
		y->left = v->left;
		y->left->parent = y;
		y->red = v->red;
	}
	delete v;
	if (!was_red) {
		erase_fix(x, par);
	}
}

void RB::erase_fix(RBNode* v, RBNode* par) {
	while (v != root && (v == nullptr || !v->red)) {
		if (par == nullptr) break;
		if (v == par->left) {
			RBNode* w = par->right;
			if (w != nullptr && w->red) {
				w->red = false;
				par->red = true;
				rotate_left(par);
				w = par->right;
			}
			if (w == nullptr) {
				v = par;
				par = v->parent;
				continue;
			}
			if ((w->left == nullptr || !w->left->red) &&
				(w->right == nullptr || !w->right->red)) {
				w->red = true;
				v = par;
				par = v->parent;
			} else {
				if (w->right == nullptr || !w->right->red) {
					if (w->left != nullptr) w->left->red = false;
					w->red = true;
					rotate_right(w);
					w = par->right;
				} 
				w->red = par->red;
				par->red = false;
				if (w->right != nullptr) w->right->red = false;
				rotate_left(par);
				v = root;
				par = nullptr;
			}
		} else {
			RBNode* w = par->left;
			if (w != nullptr && w->red) {
				w->red = false;
				par->red = true;
				rotate_right(par);
				w = par->left;
			}
			if (w == nullptr) {
				v = par;
				par = v->parent;
				continue;
			}
			if ((w->right == nullptr || !w->right->red) &&
				(w->left == nullptr || !w->left->red)) {
				w->red = true;
				v = par;
				par = v->parent;
			} else {
				if (w->left == nullptr || !w->left->red) {
					if (w->right != nullptr) w->right->red = false;
					w->red = true;
					rotate_left(w);
					w = par->left;
				}
				w->red = par->red;
				par->red = false;
				if (w->left != nullptr) w->left->red = false;
				rotate_right(par);
				v = root;
				par = nullptr;
			}
		}
	}
	if (v != nullptr) v->red = false;
}
