
#include <bits/stdc++.h>
using namespace std;

int getEuclideanDis(int x1, int y1, int x2, int y2) {
  return ((x2 - x1) * (x2 - x1)) + ((y2 - y1) * (y2 - y1));
}

bool isValidSquare(vector<vector<long long>> &v) {
  // add code here
  int aX = v[0][0], aY = v[0][1];
  int bX = v[1][0], bY = v[1][1];
  int cX = v[2][0], cY = v[2][1];
  int dX = v[3][0], dY = v[3][1];

  int ab = getEuclideanDis(aX, aY, bX, bY);
  if (ab == 0)
    return false;
  int ac = getEuclideanDis(aX, aY, cX, cY);
  if (ac == 0)
    return false;
  int cd = getEuclideanDis(cX, cY, dX, dY);
  if (cd == 0)
    return false;
  int bd = getEuclideanDis(bX, bY, dX, dY);
  if (bd == 0)
    return false;
  int ad = getEuclideanDis(aX, aY, dX, dY);
  if (ad == 0)
    return false;
  int cb = getEuclideanDis(cX, cY, bX, bY);
  if (cb == 0)
    return false;

  bool arrangement1 = (ab == ac) && (ab == cd) && (ab == bd);
  arrangement1 &= (ad == cb);

  bool arrangement2 = (bd == ac) && (bd == cb) && (bd == ad);
  arrangement2 &= (ab == cd);

  bool arrangement3 = (ab == ad) && (ab == cd) && (ab == cb);
  arrangement3 &= (bd == ac);

  return (arrangement1 | arrangement2 | arrangement3);
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(0);
  cout.tie(0);

  vector<vector<long long>> v(4, vector<long long>(2));
  for (int i = 0; i < 4; i++)
    cin >> v[i][0] >> v[i][1];
  cout << isValidSquare(v) << '\n';
  return 0;
}
