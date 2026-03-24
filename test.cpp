#include<bits/stdc++.h>
using namespace std;

class 数组拆分 {
public:
    int arrayPairSum(vector<int>& nums) {
        ranges::sort(nums);
        int sum = 0;
        for(int i = 0; i < nums.size(); i += 2) {
            sum += nums[i];
        }
        return sum;
    }
};

class 判断子序列 {
public:
    bool isSubsequence(string s, string t) {
        int i=0,j =0;
        while(i<s.length()&&j<t.length()) {
            if(s[i]==t[j]) {
                i++;
                j++;
            }
            else {
                j++;
            }
        }
        if(i==s.length())
            return true;
        else
            return false;
    }
};

class 移除石子使总数最小 {
public:
    int minStoneSum(vector<int>& piles, int k) {
        priority_queue pq(piles.begin(), piles.end());
        while(k--) {
            int max=pq.top();
            pq.pop();
            max-=(max/2);
            pq.push(max);
        }
        int sum=0;
        while(!pq.empty()) {
            sum += pq.top();
            pq.pop();
        }
        return sum;
    }
};

class 移掉K位数字 {
public:
    string removeKdigits(string num, int k) {
        // 使用 string 直接模拟栈，方便最后输出
        string stk;

        for (char c : num) {
            // 核心逻辑：单调栈
            // 当 k > 0 且 栈不空 且 栈顶元素 > 当前元素
            while (k > 0 && !stk.empty() && stk.back() > c) {
                stk.pop_back(); // 删掉大的
                k--;
            }

            // 细节处理：如果是前导 0，不要入栈（除非栈不为空）
            // 例如栈是空的，当前是 '0'，就不放进去，防止出现 "0200"
            if (stk.empty() && c == '0') {
                continue;
            }

            stk.push_back(c);
        }

        // 坑点1处理：如果 k 还没用完（例如 "12345", k=2）
        // 现在的栈肯定是单调递增的，所以直接删尾部
        while (k > 0 && !stk.empty()) {
            stk.pop_back();
            k--;
        }

        // 坑点3处理：如果删光了，或者原本全是0导致没入栈
        return stk.empty() ? "0" : stk;
    }
};

class 最大优雅度 {
public:
    long long findMaximumElegance(vector<vector<int>>& items, int k) {
        // 1. 按利润从大到小排序
        ranges::sort(items, greater());

        long long total_profit = 0;
        long long ans = 0;
        unordered_set<int> seen_categories;
        stack<int> duplicate_profits; // 存放已选元素中，类别重复且利润较小的元素（也就是“可被替换的备胎”）

        // 2. 先选前 K 个
        for(int i = 0; i < k; i++) {
            int profit = items[i][0];
            int category = items[i][1];

            total_profit += profit;

            // 如果这个类别已经见过了，说明当前这个 items[i] 是重复类别的
            // 因为我们是按利润降序遍历的，所以后进来的肯定是利润更小的
            // 把它放入栈中，作为将来可能被踢出的候选人
            if (seen_categories.count(category)) {
                duplicate_profits.push(profit);
            }

            seen_categories.insert(category);
        }

        // 计算初始的优雅度
        ans = total_profit + (long long)seen_categories.size() * seen_categories.size();

        // 3. 遍历剩下的元素，尝试用“新类别”替换“旧重复”
        for(int i = k; i < items.size(); i++) {
            int profit = items[i][0];
            int category = items[i][1];

            // 只有当它是新类别，且我们要有“备胎”可以踢的时候，才考虑替换
            if (!seen_categories.count(category) && !duplicate_profits.empty()) {
                // 踢出利润最小的重复元素
                int remove_profit = duplicate_profits.top();
                duplicate_profits.pop();

                // 更新利润：减去踢出的，加上新进来的
                total_profit += profit - remove_profit;

                // 标记新类别
                seen_categories.insert(category);

                // 更新最大优雅度
                long long current_elegance = total_profit + (long long)seen_categories.size() * seen_categories.size();
                ans = max(ans, current_elegance);
            }
        }

        return ans;
    }
};

class 打家劫舍 {
public:
    int rob(vector<int>& nums) {
        int n = nums.size();

        // 处理边界情况
        if (n == 1) {
            return nums[0];
        }
        if (n == 2) {
            return max(nums[0], nums[1]);
        }

        vector<int> dp(n);
        dp[0] = nums[0];
        dp[1] = max(nums[0], nums[1]);

        for (int i = 2; i < n; i++) {
            dp[i] = max(nums[i] + dp[i-2], dp[i-1]);
        }

        return dp[n-1];
    }
};

class 最长递增子序列 {
public:
    int lengthOfLIS(vector<int>& nums) {
        vector<int> dp(nums.size(),1);
        dp[0]=1;
        int ans=1;
        for(int i=1;i<dp.size();i++) {
            for(int j=i-1;j>=0;j--) {
                if(nums[i]>nums[j]) {
                    dp[i]=max(dp[i],dp[j]+1);
                }
            }
            ans=max(ans,dp[i]);
        }
    return ans;
    }
};

class 分隔数组以得到最大和 {
public:
    int maxSumAfterPartitioning(vector<int>& arr, int k) {
        vector<int> dp(arr.size(),0);
        for(int i=0;i<dp.size();i++) {
            int domainMax=0;
            for(int j=0;j<k&&i-j>=0;j++) {
                domainMax=max(domainMax,arr[i-j]);
                int prevSum = (i - j - 1 >= 0) ? dp[i - j - 1] : 0;
                dp[i]=max(dp[i],prevSum+domainMax*(j+1));
            }
        }
        return dp[arr.size()-1];
    }
};

class 分割回文串 {
public:
    int minCut(string s) {
        int n = s.size();
        // --- Step 1: 预处理回文表 (O(N^2)) ---
        // g[i][j] = true 表示 s[i...j] 是回文
        vector<vector<bool>> g(n, vector<bool>(n, false));
        for (int i = n - 1; i >= 0; i--) {
            for (int j = i; j < n; j++) {
                if (s[i] == s[j]) {
                    // 如果长度 < 2 或者内部也是回文
                    if (j - i < 2 || g[i + 1][j - 1]) {
                        g[i][j] = true;
                    }
                }
            }
        }

        // --- Step 2: 线性 DP 求最小切割 (O(N^2)) ---
        // f[i] 表示 s[0...i] 的最小切割次数
        vector<int> f(n);

        for (int i = 0; i < n; i++) {
            // 情况 A: 整体 s[0...i] 本身就是回文，一刀都不用切
            if (g[0][i]) {
                f[i] = 0;
            }
            else {
                // 情况 B: 先初始化为最坏情况（切成一个个字符，切 i 刀）
                f[i] = i;

                // 尝试每一个切割点 j (从 1 到 i)
                // 把 s[0...i] 分割成 s[0...j-1] + s[j...i]
                for (int j = 1; j <= i; j++) {
                    // 只要后半段 s[j...i] 是回文，就可以在这里切
                    if (g[j][i]) {
                        f[i] = min(f[i], f[j - 1] + 1);
                    }
                }
            }
        }

        return f[n - 1];
    }
};

int main() {

}
















