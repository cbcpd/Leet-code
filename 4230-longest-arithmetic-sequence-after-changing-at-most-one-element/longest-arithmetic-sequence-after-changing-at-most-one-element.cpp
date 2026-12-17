class Solution {
public:
    vector<int> numsArr;
    int len;
    vector<vector<int>> memo;

    // Encode 4 binary states into one integer from 0 to 15
    // last1Changed -> whether (idx-1) is original(1) or changed(0)
    // last2Changed -> whether (idx-2) is original(1) or changed(0)
    // last3Changed -> whether (idx-3) is original(1) or changed(0)
    // changeUsed   -> whether we have already used our one allowed modification
    int getState(int last1Changed, int last2Changed, int last3Changed, int changeUsed) {
        return (last1Changed << 3) | (last2Changed << 2) | (last3Changed << 1) | changeUsed;
    }

    // Returns maximum extra length we can extend starting from idx
    int solve(int idx, int last1Changed, int last2Changed, int last3Changed, int changeUsed) {
        // Reached end of array
        if (idx == len) return 0;

        int state = getState(last1Changed, last2Changed, last3Changed, changeUsed);

        // Memoized result
        if (memo[idx][state] != -1) return memo[idx][state];

        int commonDiff = 0;

        // Case 1:
        // (idx-1) was changed, so valid diff comes from (idx-2) - (idx-3)
        if (last1Changed == 0) {
            commonDiff = numsArr[idx - 2] - numsArr[idx - 3];
        }
        // Case 2:
        // (idx-2) was changed, so (idx-1) and (idx-3) must be two steps apart
        else if (last2Changed == 0) {
            int gap = numsArr[idx - 1] - numsArr[idx - 3];

            // Middle value can exist only if gap is even
            if (gap % 2 != 0) return memo[idx][state] = 0;

            commonDiff = gap / 2;
        }
        // Case 3:
        // No issue with last two positions, normal arithmetic difference
        else {
            commonDiff = numsArr[idx - 1] - numsArr[idx - 2];
        }

        int takeCurrent = 0, changeCurrent = 0;

        // Try to keep numsArr[idx] as it is
        if (last1Changed == 0) {
            // If (idx-1) was changed, then idx and (idx-2) are two steps apart
            if (numsArr[idx] - numsArr[idx - 2] == 2 * commonDiff) {
                takeCurrent = 1 + solve(idx + 1, 1, last1Changed, last2Changed, changeUsed);
            }
        } else {
            // Normal adjacent arithmetic check
            if (numsArr[idx] - numsArr[idx - 1] == commonDiff) {
                takeCurrent = 1 + solve(idx + 1, 1, last1Changed, last2Changed, changeUsed);
            }
        }

        // Try changing current element if modification not used yet
        if (!changeUsed) {
            changeCurrent = 1 + solve(idx + 1, 0, last1Changed, last2Changed, 1);
        }

        // Best of taking current as-is or changing current
        return memo[idx][state] = max(takeCurrent, changeCurrent);
    }

    int longestArithmetic(vector<int>& nums) {
        numsArr = nums;
        len = nums.size();

        // memo[idx][state]
        memo.assign(len + 1, vector<int>(16, -1));

        // Minimum answer is 3 because n >= 4 in constraints
        int answer = 3;

        // Start with every triple [i-2, i-1, i]
        for (int i = 2; i < len; i++) {
            // Case A: change (i-2)
            answer = max(answer, 3 + solve(i + 1, 1, 1, 0, 1));

            // Case B: change (i-1)
            // This is possible only if first and third can have a middle value
            if ((numsArr[i] - numsArr[i - 2]) % 2 == 0) {
                answer = max(answer, 3 + solve(i + 1, 1, 0, 1, 1));
            }

            // Case C: change i
            answer = max(answer, 3 + solve(i + 1, 0, 1, 1, 1));

            // Case D: no change in first three elements
            if (numsArr[i] - numsArr[i - 1] == numsArr[i - 1] - numsArr[i - 2]) {
                answer = max(answer, 3 + solve(i + 1, 1, 1, 1, 0));
            }
        }

        return answer;
    }
};