#include <stdio.h>
#define MAX_DIGITS 10
#define MAX_SUM 81

long long ways[MAX_DIGITS + 1][MAX_SUM + 1];

void buildTable(void)
{
    ways[0][0] = 1;
    for (int len = 1; len <= MAX_DIGITS; len++)
    {
        for (int total = 0; total <= MAX_SUM; total++)
        {
            for (int d = 0; d <= 9 && d <= total; d++)
                ways[len][total] += ways[len - 1][total - d];
        }
    }
}

long long countUpTo(long long n, int target)
{
    if (n <= 0) return 0;

    int digits[MAX_DIGITS + 1];
    int count = 0;
    while (n > 0)
    {
        digits[count++] = n % 10;
        n /= 10;
    }

    long long result = 0;
    int prefix = 0;

    for (int pos = count - 1; pos >= 0; pos--)
    {
        for (int d = 0; d < digits[pos]; d++)
        {
            int need = target - prefix - d;
            if (need >= 0 && need <= MAX_SUM)
                result += ways[pos][need];
        }
        prefix += digits[pos];
        if (prefix > target) return result;
    }

    if (prefix == target) result++;
    return result;
}

int main(void)
{
    FILE *file = fopen("input.txt", "r");
    long long low, high;
    int target;
    fscanf(file, "%lld %lld %d", &low, &high, &target);
    fclose(file);

    buildTable();

    long long answer = countUpTo(high, target) - countUpTo(low - 1, target);
    printf("Count: %lld\n", answer);
    return 0;
}

