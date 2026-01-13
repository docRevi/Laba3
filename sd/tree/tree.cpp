#include "tree.hpp"

// ----------------- Деструктор -----------------
FBT::~FBT() {
  function<void(FBTNode *)> del = [&](FBTNode *n) {
    if (!n)
      return;
    del(n->left);
    del(n->right);
    delete n;
  };
  del(root);
}

// ----------------- Вставка (уровневое) -----------------
FBTNode *FBT::insert_level(FBTNode *r, int val) {
  if (!r)
    return new FBTNode(val, nullptr);

  // BFS: найти первый узел с пустой левой или правой ссылкой
  queue<FBTNode *> q;
  q.push(r);
  while (!q.empty()) {
    FBTNode *cur = q.front();
    q.pop();
    if (!cur->left) {
      cur->left = new FBTNode(val, cur);
      return r;
    } else if (!cur->right) {
      cur->right = new FBTNode(val, cur);
      return r;
    } else {
      q.push(cur->left);
      q.push(cur->right);
    }
  }
  return r;
}

// ----------------- Поиск -----------------
FBTNode *FBT::search(int val) const {
  if (!root)
    return nullptr;
  queue<FBTNode *> q;
  q.push(root);
  while (!q.empty()) {
    FBTNode *cur = q.front();
    q.pop();
    if (cur->val == val)
      return cur;
    if (cur->left)
      q.push(cur->left);
    if (cur->right)
      q.push(cur->right);
  }
  return nullptr;
}

// ----------------- Добавление дерева -----------------
void FBT::addTree(FBTNode *other_root) {
  if (!other_root)
    return;
  // Простой обход: добавляем все значения из другого дерева в этом порядке
  queue<FBTNode *> q;
  q.push(other_root);
  while (!q.empty()) {
    FBTNode *cur = q.front();
    q.pop();
    insert(cur->val);
    if (cur->left)
      q.push(cur->left);
    if (cur->right)
      q.push(cur->right);
  }
}

// ----------------- Проверка полноты -----------------
bool FBT::isFull() const {
  function<bool(FBTNode *)> check = [&](FBTNode *n) -> bool {
    if (!n)
      return true;
    if ((n->left == nullptr) ^ (n->right == nullptr))
      return false;
    return check(n->left) && check(n->right);
  };
  return check(root);
}

// ----------------- Обходы -----------------
void FBT::inorder(FBTNode *node, void (*visit)(int)) const {
  if (!node)
    return;
  inorder(node->left, visit);
  visit(node->val);
  inorder(node->right, visit);
}

void FBT::preorder(FBTNode *node, void (*visit)(int)) const {
  if (!node)
    return;
  visit(node->val);
  preorder(node->left, visit);
  preorder(node->right, visit);
}

void FBT::postorder(FBTNode *node, void (*visit)(int)) const {
  if (!node)
    return;
  postorder(node->left, visit);
  postorder(node->right, visit);
  visit(node->val);
}

void FBT::lvlorder(FBTNode *node, void (*visit)(int)) const {
  if (!node)
    return;
  queue<FBTNode *> q;
  q.push(node);
  while (!q.empty()) {
    FBTNode *cur = q.front();
    q.pop();
    visit(cur->val);
    if (cur->left)
      q.push(cur->left);
    if (cur->right)
      q.push(cur->right);
  }
}

// ----------------- Вывод -----------------
void FBT::print_inorder() const {
  inorder(root, [](int v) { cout << v << " "; });
  cout << endl;
}
void FBT::print_preorder() const {
  preorder(root, [](int v) { cout << v << " "; });
  cout << endl;
}
void FBT::print_postorder() const {
  postorder(root, [](int v) { cout << v << " "; });
  cout << endl;
}
void FBT::print_lvlorder() const {
  lvlorder(root, [](int v) { cout << v << " "; });
  cout << endl;
}

// --------- Бинарная сериализация ---------
void FBT::serialize(std::ostream &out) const {
  std::function<void(FBTNode *, std::ostream &)> serialize_node =
      [&](FBTNode *n, std::ostream &os) {
        if (!n) {
          int marker = -999999;
          os.write(reinterpret_cast<const char *>(&marker), sizeof(int));
          return;
        }
        os.write(reinterpret_cast<const char *>(&n->val), sizeof(int));
        serialize_node(n->left, os);
        serialize_node(n->right, os);
      };
  serialize_node(root, out);
}

// --------- Бинарная десериализация ---------
void FBT::deserialize(std::istream &in) {
  // Очищаем дерево
  std::function<void(FBTNode *)> del = [&](FBTNode *n) {
    if (!n)
      return;
    del(n->left);
    del(n->right);
    delete n;
  };
  del(root);
  root = nullptr;
  std::function<FBTNode *(FBTNode *, std::istream &)> deserialize_node =
      [&](FBTNode *parent, std::istream &is) -> FBTNode * {
    int val;
    is.read(reinterpret_cast<char *>(&val), sizeof(int));

    if (!is)
      return nullptr;
    if (val == -999999)
      return nullptr;

    FBTNode *n = new FBTNode(val, parent);
    n->left = deserialize_node(n, is);
    n->right = deserialize_node(n, is);

    return n;
  };

  root = deserialize_node(nullptr, in);
}

// --------- Текстовая сериализация ---------
void FBT::serialize_text(std::ostream &out) const {
  std::function<void(FBTNode *, std::ostream &)> serialize_node =
      [&](FBTNode *n, std::ostream &os) {
        if (!n) {
          os << "-999999 ";
          return;
        }
        os << n->val << " ";
        serialize_node(n->left, os);
        serialize_node(n->right, os);
      };
  serialize_node(root, out);
  out << "\n";
}

// --------- Текстовая десериализация ---------
void FBT::deserialize_text(std::istream &in) {
  // Очищаем дерево
  std::function<void(FBTNode *)> del = [&](FBTNode *n) {
    if (!n)
      return;
    del(n->left);
    del(n->right);
    delete n;
  };
  del(root);
  root = nullptr;

  std::function<FBTNode *(FBTNode *, std::istream &)> deserialize_node =
      [&](FBTNode *parent, std::istream &is) -> FBTNode * {
    int val;
    is >> val;

    if (!is)
      return nullptr;
    if (val == -999999)
      return nullptr;

    FBTNode *n = new FBTNode(val, parent);
    n->left = deserialize_node(n, is);
    n->right = deserialize_node(n, is);

    return n;
  };

  root = deserialize_node(nullptr, in);
}