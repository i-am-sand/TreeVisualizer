struct SplayNode {
  int key;
  SplayNode* left, *right, *parent;
};

class Splay {
public:
  Splay();
  ~Splay();
  SplayNode* search(int key);
  SplayNode* next(int key);
  void insert(int key);
  void erase(int key);
  SplayNode* get_root() const;
private:
  SplayNode* root;
  void rotate_left(SplayNode* v);
  void rotate_right(SplayNode* v);
  void splay(SplayNode* v);
  SplayNode* find_min(SplayNode* v);
  SplayNode* find_max(SplayNode* v);
  void destroy(SplayNode* v);
};