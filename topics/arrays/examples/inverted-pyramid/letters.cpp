#include <iostream>
using namespace std;

char ch = 'A';

void helper(int i, int j, int r, int c) {
  if (j % 8 - i == 0 || i + j % 8 == (c - 1)) {
    cout << (char)('A' + j) << " ";
  } else
    cout << "  ";
}

int main() {
  int r = 5, c = 26;

  for (int i = 0; i < r; i++) {
    for (int j = 0; j < c; j++) {
      helper(i, j, r, 9);
    }
    cout << endl;
  }

  return 0;
}
