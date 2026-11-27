#include <iostream>

using namespace std;
#include "tree.h"

int main() {
  Tree t;
  t.add(50);
  t.add(50);
  t.add(40);
  t.add(30);
  t.add(45);
  t.add(60);
  t.add(70);
  t.add(65);
  t.displayRootLDR();
  int parentData = t.getParentData(60);
  cout << endl << t.getParentData(60) << endl;
  cout << t.getParentData(50) << endl;
  cout << t.getParentData(65) << endl;
  cout << t.getParentData(45) << endl;
  t.getNodeData(60) ? cout << "Found" << endl : cout << "NotFound" << endl;
  t.getNodeData(50) ? cout << "Found" << endl : cout << "NotFound" << endl;
  t.getNodeData(30) ? cout << "Found" << endl : cout << "NotFound" << endl;
  t.getNodeData(100) ? cout << "Found" << endl : cout << "NotFound" << endl;
  cout << t.maxRightData(40) << endl;
  cout << t.maxRightData(50) << endl;
  cout << t.maxRightData(30) << endl;
  cout << "=======test get hight========" << endl;
  cout << "using dfs recursive:" << t.displaydepthdfs() << endl;
  cout << "using bfs:" << t.getdepthbfs() << endl;

  cout << "=======test delete========" << endl;
  cout << "=======delete inner 40( 2 children)========" << endl;
  t.removeNode(40);
  cout << t.maxRightData(30) << endl;
  cout << "=======delete leaf 45========" << endl;
  t.removeNode(45);
  cout << t.maxRightData(40) << endl;
  cout << "=======delete root 50========" << endl;
  t.removeNode(50);
  cout << "root equals :" << t.getRootData() << endl;
  cout << "\n======= delete 60 (one right child) =======\n";
  t.removeNode(60);
  t.displayRootLDR();
  cout << "\n======= delete 70 (one left child) =======\n";
  t.removeNode(70);
  t.displayRootLDR();
  cout << "\n======= delete missing 100 =======\n";
  t.removeNode(100);
  t.displayRootLDR();
  cout << "\n======= delete current root =======\n";
  t.removeNode(t.getRootData());
  t.displayRootLDR();
  cout << "\n======= delete all remaining nodes =======\n";
  t.removeNode(65);
  t.removeNode(30);
  t.removeNode(45);
  cout << "\nFinal tree:\n";
  t.displayRootLDR();
  cout << "\n======= delete from empty tree =======\n";
  t.removeNode(100);

  t.displayRootLDR();

  cout << "\nDFS height: " << t.displaydepthdfs() << endl;
  cout << "BFS height: " << t.getdepthbfs() << endl;

  return 0;
}