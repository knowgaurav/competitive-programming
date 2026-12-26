#include <iostream>
using namespace std;

void helper(int i, int j, int r, int c) {
  if (j - i >= 0 && i + j <= (c - 1))
    cout << "* ";
  else
    cout << "  ";
}

int main() {
  int r = 5, c = 9 * 5;

  for (int i = 0; i < r; i++) {
    for (int j = 0; j < c; j++) {
      helper(i, j % 9, r, 9);
    }
    cout << endl;
  }

  return 0;
}
