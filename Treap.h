#pragma once

struct TreapNode {
  int key;
  int priority;
  TreapNode* left;
  TreapNode* right;
};

class Treap {
public:
  Treap();
  ~Treap();
  TreapNode* search(int key);
  TreapNode* next(int key);
  void insert(int key);
  void erase(int key);
  TreapNode* get_root() const;
  void clear();
private:
  TreapNode* root;
  void split(TreapNode* v, int key, TreapNode*& left, TreapNode*& right);
  TreapNode* merge(TreapNode* left, TreapNode* right);
  void destroy(TreapNode* v);
};
