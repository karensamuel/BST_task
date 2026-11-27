
#include <queue>

#include "nodetree.h"
class Tree {
  NodeTree *root;  // Parent Start of Tree
  NodeTree *getNodeByData(int data) {
    NodeTree *current = root;
    while (current != nullptr) {
      if (data == current->data) {
        return current;
      } else if (data > current->data) {
        current = current->right;
      } else {
        current = current->left;
      }
    }
    return nullptr;
  }
  NodeTree *getParent(int data) {
    NodeTree *current = getNodeByData(data);
    if (current == nullptr || current == root) {
      return nullptr;
    } else {
      NodeTree *parent = root;  // Counter
      while (parent != nullptr) {
        if (parent->left == current || parent->right == current) {
          return parent;
        } else {
          // JUMP ==> check data ??
          if (current->data > parent->data) {
            parent = parent->right;
          } else {
            parent = parent->left;
          }
        }
      }
    }
  }

 public:
  Tree() { root = nullptr; }
  void add(int data) {
    // Create Node
    NodeTree *newNode = new NodeTree(data);
    // Tree Empty
    if (root == nullptr) {
      root = newNode;
      root->left = nullptr;
      root->right = nullptr;
    } else {
      // Tree Not Empty
      NodeTree *current = root;
      NodeTree *parent = nullptr;
      while (current != nullptr) {
        parent = current;
        if (data < current->data) {
          current = current->left;
        } else if (data == current->data) {
          delete newNode;
          return;
        } else  //(data >current->data)
        {
          current = current->right;
        }
      }
      if (parent != nullptr) {
        if (data > parent->data) {
          parent->right = newNode;
        } else {
          parent->left = newNode;
        }
      }
    }
  }

  bool getNodeData(int data) {
    NodeTree *current = getNodeByData(data);
    if (current != nullptr) {
      return true;
    } else {
      return false;
    }
  }
  int getParentData(int data) {
    NodeTree *current = getParent(data);
    if (current != nullptr) {
      return current->data;
    } else {
      return -1;
    }
  }
  NodeTree *maxRight(int data) {
    NodeTree *current = getNodeByData(data);
    // Root
    if (current == nullptr) {
      return nullptr;
    }
    while (current->right != nullptr) {
      current = current->right;
    }

    return current;
  }
  int maxRightData(int data) {
    NodeTree *current = maxRight(data);
    if (current == nullptr) {
      return -1;
    } else {
      return current->data;
    }
  }

  void removeNode(int data) {
    NodeTree *current = getNodeByData(data);
    if (current == nullptr) {
      return;
    }

    if (current == root) {
      // ROOT Only
      if (current->right == nullptr && current->left == nullptr) {
        root = nullptr;
      } else if (current->right == nullptr) {  // ROOT & leftSide
        root = root->left;

      } else if (current->left == nullptr) {  // Root & Right Side
        root = root->right;
      } else {
        NodeTree *newRoot = root->left;                    // Arwa
        NodeTree *maxRightnode = maxRight(newRoot->data);  // Skills
        maxRightnode->right = root->right;                 // Team2
        root = newRoot;                                    //
      }

      // RooT Right Side &Left Side

    } else {
      NodeTree *parent = getParent(current->data);
      //??
      if (current->right == nullptr && current->left == nullptr) {
        if (parent->data > current->data) {
          parent->left = nullptr;
        } else {
          parent->right = nullptr;
        }
      } else if (current->right == nullptr) {  // not ROOT & leftSide

        if (parent->data > current->data) {
          parent->left = current->left;
        } else {
          parent->right = current->left;
        }

      } else if (current->left == nullptr) {  // not Root & Right Side

        if (parent->data > current->data) {
          parent->left = current->right;
        } else {
          parent->right = current->right;
        }

      } else {
        NodeTree *newRoot = current->left;
        NodeTree *maxRightnode = maxRight(newRoot->data);
        maxRightnode->right = current->right;
        if (parent->data > current->data) {
          parent->left = newRoot;
        } else {
          parent->right = newRoot;
        }
      }
    }

    delete current;
  }
  int getRootData() { return root->data; }
  void displayldr(NodeTree *node) {
    if (node == nullptr) return;
    displayldr(node->left);
    cout << node->data << ",";
    displayldr(node->right);
  }
  int getdepthDfs(NodeTree *node) {
    int a = 0, b = 0;
    if (node == nullptr) {
      return 0;
    }

    a = getdepthDfs(node->left);

    b = getdepthDfs(node->right);

    return (a > b) ? a + 1 : b + 1;
  }
  int getdepthbfs() {
    if (root == nullptr) return 0;
    queue<NodeTree *> q;
    q.push(root);
    int level = 0;
    NodeTree *top;
    int size;
    while (!q.empty()) {
      size = q.size();
      for (int i = 0; i < size; i++) {
        top = q.front();
        q.pop();
        if (top->left != nullptr) {
          q.push(top->left);
        }
        if (top->right != nullptr) {
          q.push(top->right);
        }
      }
      level++;
    }
    return level;
  }
  void displayRootLDR() { displayldr(root); }
  int displaydepthdfs() { return getdepthDfs(root); }
};
