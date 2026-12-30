
class Solution {
public:
    vector<int> validSequence(string word1, string word2) {
        int n = word1.size();
        int m = word2.size();

        vector<vector<int>> pos(26);

        for (int i = 0; i < n; i++) {
            pos[word1[i] - 'a'].push_back(i);
        }

        auto lastPos = [&](int ch, int limit) {
            auto &v = pos[ch];
            auto it = lower_bound(v.begin(), v.end(), limit);

            if (it == v.begin())
                return -1;

            return *prev(it);
        };

        vector<int> exact(m + 1, -1);
        vector<int> one(m + 1, -1);

        exact[m] = n;
        one[m] = n;

        for (int i = m - 1; i >= 0; i--) {
            int ch = word2[i] - 'a';

            exact[i] = lastPos(ch, exact[i + 1]);

            int match = lastPos(ch, one[i + 1]);
            int mismatch = -1;

            for (int c = 0; c < 26; c++) {
                if (c != ch) {
                    mismatch = max(mismatch,
                                   lastPos(c, exact[i + 1]));
                }
            }

            one[i] = max(match, mismatch);
        }

        vector<int> ans;
        int p = 0;
        int used = 0;

        for (int i = 0; i < m; i++) {
            bool found = false;

            for (int j = p; j < n; j++) {
                bool diff = word1[j] != word2[i];

                if (used + diff > 1)
                    continue;

                if (diff) {
                    if (exact[i + 1] > j) {
                        ans.push_back(j);
                        used++;
                        p = j + 1;
                        found = true;
                        break;
                    }
                } else {
                    if (one[i + 1] > j) {
                        ans.push_back(j);
                        p = j + 1;
                        found = true;
                        break;
                    }
                }
            }

            if (!found)
                return {};
        }

        return ans;
    }
};
