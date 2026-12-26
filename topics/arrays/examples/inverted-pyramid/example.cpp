#include <iostream>
using namespace std;

void helper(int i, int j, int r, int c) {
  if (j - i >= 0 && i + j <= (c - 1))
    cout << "* ";
  else
    cout << "  ";
}

int main() {
  int r = 5, c = 9;
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 9; j++) {
      helper(i, j, r, c);
    }
    cout << endl;
  }

  return 0;
}
