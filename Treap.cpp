#include "Treap.h"
#include <random>

int random_priority() {
	static std::mt19937 gen(std::random_device{}());
	static std::uniform_int_distribution<int> dist(1, 1000000000);
	return dist(gen);
}

Treap::Treap() {
	root = nullptr;
}

Treap::~Treap() {
	destroy(root);
}

TreapNode* Treap::get_root() const {
	return root;
}

void Treap::destroy(TreapNode* v) {
	if (v == nullptr) return;
	destroy(v->left);
	destroy(v->right);
	delete v;
}

void Treap::split(TreapNode* v, int key, TreapNode*& left, TreapNode*& right) {
	if (v == nullptr) {
		left = right = nullptr;
	} else if (v->key < key) {
		left = v;
		split(v->right, key, left->right, right);
	} else {
		right = v;
		split(v->left, key, left, right->left);
	}
}

TreapNode* Treap::merge(TreapNode* left, TreapNode* right) {
	if (left == nullptr) return right;
	if (right == nullptr) return left;
	if (left->priority > right->priority) {
		left->right = merge(left->right, right);
		return left;
	} else {
		right->left = merge(left, right->left);
		return right;
	}
}

void Treap::insert(int key) {
	TreapNode* left = nullptr;
	TreapNode* right = nullptr;
	split(root, key, left, right);
  TreapNode* mn = right;
	while (mn != nullptr && mn->left != nullptr) {
		mn = mn->left;
	}
  if (mn != nullptr && mn->key == key) {
		root = merge(left, right);
		return;
	}
  TreapNode* node = new TreapNode{key, random_priority(), nullptr, nullptr};
	root = merge(merge(left, node), right);
}

TreapNode* Treap::search(int key) {
	TreapNode* v = root;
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

TreapNode* Treap::next(int key) {
	TreapNode* v = root;
	TreapNode* ans = nullptr;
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

void Treap::erase(int key) {
	TreapNode* left = nullptr;
	TreapNode* mid_right = nullptr;
	split(root, key, left, mid_right);
	TreapNode* mid = nullptr;
	TreapNode* right = nullptr;
	split(mid_right, key + 1, mid, right);
	if (mid != nullptr) {
		delete mid;
	}
	root = merge(left, right);
}

void Treap::clear() {
  destroy(root);
  root = nullptr;
}