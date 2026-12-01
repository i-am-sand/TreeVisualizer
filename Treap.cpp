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

TreapNode* Treap::get_root() {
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
	if (search(key) != nullptr) return;
	root = insert(key, root, random_priority());
}

TreapNode* Treap::insert(int key, TreapNode* v, int priority) {
	if (v == nullptr) {
		return new TreapNode{key, priority, nullptr, nullptr};
	}
	if (priority > v->priority) {
		TreapNode* node = new TreapNode{key, priority, nullptr, nullptr};
		split(v, key, node->left, node->right);
		return node;
	}
	if (key < v->key) {
		v->left = insert(key, v->left, priority);
	} else {
		v->right = insert(key, v->right, priority);
	}
	return v;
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
	root = erase(key, root);
}

TreapNode* Treap::erase(int key, TreapNode* v) {
	if (v == nullptr) return nullptr;
	if (key < v->key) {
		v->left = erase(key, v->left);
	} else if (key > v->key) {
		v->right = erase(key, v->right);
	} else {
		TreapNode* res = merge(v->left, v->right);
		delete v;
		return res;
	}
	return v;
}