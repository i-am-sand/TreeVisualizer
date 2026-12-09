#pragma once

struct RBNode {
	int key;
	bool red;
	RBNode* left, *right, *parent;
};

class RB {
public:
	RB();
	~RB();
	RBNode* search(int key);
	RBNode* next(int key);
	void insert(int key);
	void erase(int key);
	RBNode* get_root() const;
  void clear();

private:
	RBNode* root;
	void rotate_left(RBNode* v);
	void rotate_right(RBNode* v);
	void insert_fix(RBNode* v);
	void erase_fix(RBNode* v, RBNode* par);
	void destroy(RBNode* v);
	RBNode* find_min(RBNode* v);
  void transplant(RBNode* u, RBNode* v);
};