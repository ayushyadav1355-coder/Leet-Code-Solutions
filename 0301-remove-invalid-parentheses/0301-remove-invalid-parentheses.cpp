
class Solution {
public:
    vector<string> ans;
    unordered_set<string> visited;

    bool isValid(string s) {
        int count = 0;

        for (char c : s) {
            if (c == '(') count++;
            else if (c == ')') {
                count--;
                if (count < 0) return false;
            }
        }

        return count == 0;
    }

    void dfs(string s) {
        if (visited.count(s)) return;
        visited.insert(s);

        if (isValid(s)) {
            ans.push_back(s);
            return;
        }

        for (int i = 0; i < s.size(); i++) {
            if (s[i] != '(' && s[i] != ')')
                continue;

            string next = s.substr(0, i) + s.substr(i + 1);
            dfs(next);
        }
    }

    vector<string> removeInvalidParentheses(string s) {
        queue<string> q;
        unordered_set<string> seen;

        q.push(s);
        seen.insert(s);

        while (!q.empty()) {
            int size = q.size();
            vector<string> level;

            for (int i = 0; i < size; i++) {
                string curr = q.front();
                q.pop();

                if (isValid(curr)) {
                    level.push_back(curr);
                } else {
                    for (int j = 0; j < curr.size(); j++) {
                        if (curr[j] != '(' && curr[j] != ')')
                            continue;

                        string next = curr.substr(0, j) + curr.substr(j + 1);

                        if (!seen.count(next)) {
                            seen.insert(next);
                            q.push(next);
                        }
                    }
                }
            }

            if (!level.empty())
                return level;
        }

        return {""};
    }
};
