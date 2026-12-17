# Dynamic-Programming-Tabulation-
Problem
Given L, R and S, count how many IDs in [L, R] have a digit sum equal to S, without checking every ID. (1 ≤ L ≤ R ≤ 10⁹, 1 ≤ S ≤ 81)

Approach
Build a table ways[len][total] (Tabulation): the number of digit strings of length len with digit sum total.
countUpTo(N) uses this table digit by digit.
Answer = countUpTo(R) - countUpTo(L-1).

Sample
Input	    Output
1 30 5	  Count: 3
10 50 4  	Count: 4
