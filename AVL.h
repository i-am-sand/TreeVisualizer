struct AVLNode {
  int key;
  int height;
  AVLNode* left, *right;
};

class AVL {
  public:
    AVL();
    ~AVL();
    AVLNode* search(int key);
    AVLNode* next(int key);
    void insert(int key);
    void erase(int key);
    AVLNode* get_root() const;
  private:
    AVLNode* root = nullptr;
    AVLNode* search(int key, AVLNode* v);
    AVLNode* insert(int key, AVLNode* v);
    AVLNode* erase(int key, AVLNode* v);
    int get_balance(AVLNode* v);
    void update_height(AVLNode* v);
    void rotate_left(AVLNode*& v);
    void rotate_right(AVLNode*& v);
    void big_rotate_left(AVLNode*& v);
    void big_rotate_right(AVLNode*& v);
    AVLNode* find_min(AVLNode* v);
    void destroy(AVLNode* v);
    int next_id = 1;
};