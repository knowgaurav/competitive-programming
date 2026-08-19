#include <bits/stdc++.h>
using namespace std;

#define int long long

struct Box {
    int width;
    int length;
    int height;
};

vector<Box> boxes;
vector<int> dp;

bool compare_boxes(const Box &first_box, const Box &second_box) {
    if (first_box.width == second_box.width) {
        return first_box.length > second_box.length;
    }

    return first_box.width > second_box.width;
}

int get_max_height(int current_box) {
    if (dp[current_box] != -1) {
        return dp[current_box];
    }

    int best_height = boxes[current_box].height;

    for (int next_box = current_box + 1;
         next_box < static_cast<int>(boxes.size());
         next_box++) {

        bool can_place =
            boxes[next_box].width < boxes[current_box].width &&
            boxes[next_box].length < boxes[current_box].length;

        if (can_place) {
            best_height = max(
                best_height,
                boxes[current_box].height + get_max_height(next_box)
            );
        }
    }

    return dp[current_box] = best_height;
}

void solve() {
    int n;
    cin >> n;

    boxes.clear();

    for (int box_index = 0; box_index < n; box_index++) {
        int dimension_a;
        int dimension_b;
        int dimension_c;

        cin >> dimension_a >> dimension_b >> dimension_c;

        vector<array<int, 3>> rotations = {
            {dimension_a, dimension_b, dimension_c},
            {dimension_a, dimension_c, dimension_b},
            {dimension_b, dimension_c, dimension_a}
        };

        for (const auto &rotation : rotations) {
            int base_width = min(rotation[0], rotation[1]);
            int base_length = max(rotation[0], rotation[1]);
            int height = rotation[2];

            boxes.push_back({base_width, base_length, height});
        }
    }

    sort(boxes.begin(), boxes.end(), compare_boxes);

    dp.assign(boxes.size(), -1);

    int answer = 0;

    for (int current_box = 0;
         current_box < static_cast<int>(boxes.size());
         current_box++) {

        answer = max(answer, get_max_height(current_box));
    }

    cout << answer << '\n';
}

int32_t main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}
