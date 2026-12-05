class Solution {
public:
    string resultingString(string s) {
        stack<char> st;

        for (auto i : s) {
            if (!st.empty()) {
                int diff = abs((st.top() - 'a') - (i - 'a'));
                if (diff == 1 || diff == 25) {
                    st.pop();
                    continue;
                }
            }
            st.push(i);
        }

        string ans = "";
        while (!st.empty()) {
            ans += st.top();
            st.pop();
        }
        if (ans == "")
            return ans;
        reverse(ans.begin(), ans.end());
        return ans;
    }
};