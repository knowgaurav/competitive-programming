class Solution {
public:
  int n, m;
  int dX[4] = {+1, -1, 0, 0};
  int dY[4] = {0, 0, +1, -1};

  Solution() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
  }

  bool isValid(int i, int j) { return i >= 0 && i < n && j >= 0 && j < m; }

  bool dfs(int i, int j, int k, vector<vector<char>> &board, string &word) {
    if (k == word.length() - 1 && board[i][j] == word[k])
      return true;
    if (board[i][j] != word[k])
      return false;

    char temp = board[i][j];
    board[i][j] = '.';

    for (int a = 0; a < 4; a++) {
      int newX = i + dX[a];
      int newY = j + dY[a];

      if (isValid(newX, newY)) {
        if (dfs(newX, newY, k + 1, board, word)) {
          return true;
        }
      }
    }

    board[i][j] = temp;
    return false;
  }

  bool exist(vector<vector<char>> &board, string word) {
    n = board.size(), m = board[0].size();

    for (int i = 0; i < n; i++) {
      for (int j = 0; j < m; j++) {
        if (board[i][j] == word[0]) {
          if (dfs(i, j, 0, board, word) || word.size() == 1)
            return true;
        }
      }
    }

    return false;
  }
};
