/*
 * 十六进制排序与数组之F：使用基数排序（LSD）对十六进制字符串排序，并计算数组中指定模式的元素个数
 */
#include <stdio.h>
#include <string.h>

#define MAXN 5000005
#define MAXK 55

char arr[MAXN][MAXK];
int prefix[MAXN];
int F_count[MAXN];

void radix_sort(char arr[][MAXK], int n, int k) {
    static int idx[MAXN];
    int d, i, v;

    for (d = k - 1; d >= 0; d--) {
        int cnt[16] = {0};  // 每次循环都重新创建并初始化
        for (i = 0; i < n; i++) {
            v = (arr[i][d] <= '9' ? arr[i][d] - '0' : arr[i][d] - 'A' + 10);
            cnt[v]++;  // 统计出现的次数
        }
        int pos[16];
        pos[0] = 0;
        for (i = 1; i < 16; i++) {
            pos[i] = pos[i - 1] + cnt[i - 1];  // 根据出现的次数计算索引初始位置
        }
        for (i = 0; i < n; i++) {  // 生成排序后的索引序列
            v = (arr[i][d] <= '9' ? arr[i][d] - '0' : arr[i][d] - 'A' + 10);
            idx[pos[v]++] = i;
        }

        static char tmp[MAXN][MAXK];
        for (i = 0; i < n; i++) {
            memcpy(tmp[i], arr[idx[i]], k + 1);
        }
        for (i = 0; i < n; i++) {
            memcpy(arr[i], tmp[i], k + 1);
        }
    }
}

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    int i;
    for (i = 0; i < n; i++)
        scanf("%s", arr[i]);

    radix_sort(arr, n, k);

    for (i = 0; i < n; i++) {
        int cntF = 0;
        for (int j = 0; j < k; j++) {
            if (arr[i][j] == 'F')
                cntF++;
        }
        F_count[i] = cntF;
    }

    prefix[0] = 0;
    for (i = 0; i < n; i++) {
        prefix[i + 1] = prefix[i] + F_count[i];
    }

    int q;
    scanf("%d", &q);
    while (q--) {
        int l, r;
        scanf("%d %d", &l, &r);
        printf("%d\n", prefix[r] - prefix[l - 1]);
    }
    return 0;
}
