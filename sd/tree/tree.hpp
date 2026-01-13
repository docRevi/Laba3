#pragma once
#include <algorithm>
#include <functional>
#include <iostream>
#include <istream>
#include <ostream>
#include <queue>
using namespace std;

class FBTNode {
public:
  int val;
  FBTNode *left;
  FBTNode *right;
  FBTNode *parent;

  FBTNode(int _val, FBTNode *p = nullptr) : val(_val), left(nullptr), right(nullptr), parent(p) {}
};
// Реализация Full Binary Tree (каждый узел имеет 0 или 2 детей).
class FBT {
private:
  FBTNode *root;

  FBTNode *insert_level(FBTNode *root, int val);

  void inorder(FBTNode *node, void (*visit)(int)) const;
  void preorder(FBTNode *node, void (*visit)(int)) const;
  void postorder(FBTNode *node, void (*visit)(int)) const;
  void lvlorder(FBTNode *node, void (*visit)(int)) const;

public:
  FBT() : root(nullptr) {}
  ~FBT();

  // Вставка в уровень (чтобы заполнять дерево максимально полно слева направо)
  void insert(int val) { root = insert_level(root, val); }

  FBTNode *search(int val) const;
  void addTree(FBTNode *other_root);
  bool isFull() const;

  void print_inorder() const;
  void print_preorder() const;
  void print_postorder() const;
  void print_lvlorder() const;

  FBTNode *getRoot() const { return root; }

  // Бинарная сериализация и десериализация (значение + маркер)
  void serialize(std::ostream &out) const;
  void deserialize(std::istream &in);
  
  // Текстовая сериализация и десериализация
  void serialize_text(std::ostream &out) const;
  void deserialize_text(std::istream &in);
};