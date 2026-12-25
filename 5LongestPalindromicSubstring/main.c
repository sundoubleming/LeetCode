#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

int len = 0;
char *g_s = NULL;
int max_start = 0;
int max_end = 0;

void palindrm(int start, int end)
{
   while (start >= 0 && end < len && g_s[start] == g_s[end]) {
      --start;
      ++end;
   }

   ++start;
   --end;

   if (start >= 0 && end < len && end - start > max_end - max_start) {
      max_start = start;
      max_end = end;
   }

   return;
}

char *longestPalindrome(char *s)
{
   len = strlen(s);
   g_s = s;
   for (int idx = 0; idx < len; ++idx) {
      if ((max_end - max_start + 1) / 2 > (len - idx))
         break;
      palindrm(idx, idx);
      palindrm(idx, idx + 1);
   }

   s[max_end + 1] = '\0';
   return s + max_start;
}

int8_t dpf(char *s, int8_t **dp, int start, int end) {
	if (dp[start][end] != -1) {
		return dp[start][end];
	}
	if (end == start + 1) {
		return s[start] == s[end];
	}

	dp[start][end] = (s[start] == s[end]) & dpf(s, dp, start + 1, end - 1);
	return dp[start][end];
}

char *longestPalindrome20261224(char *s) {
	size_t len = strlen(s);
	int8_t **dp = calloc(len, sizeof(int8_t *));
	for (int idx = 0; idx < len; ++idx) {
		dp[idx] = calloc(len, sizeof(int8_t));
		memset(dp[idx], -1, len * sizeof(int8_t));
		dp[idx][idx] = 1;
	}

	int max = 1;
	int max_s = 0;
	int max_e = 0;
	for (int i = 0; i < len; ++i) {
		for (int j = i; j < len; ++j) {
			dp[i][j] = dpf(s, dp, i, j);
			if (dp[i][j] && (max < j - i + 1)) {
				max = j - i + 1;
				max_s = i;
				max_e = j;
			}
		}
	}

	for (int i = 0; i < len; ++i) {
		free(dp[i]);
	}
	free(dp);

	s[max_e + 1] = '\0';
	return s + max_s;
}

int main(int argc, char **argv)
{
	//printf("the longest palindromic substring in %s is: %s\n", argv[1], longestPalindrome(argv[1]));
	printf("the longest palindromic20261225 substring in %s is: %s\n", argv[1], longestPalindrome20261224(argv[1]));
}
