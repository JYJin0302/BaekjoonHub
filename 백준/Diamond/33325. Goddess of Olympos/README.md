# [Diamond IV] Goddess of Olympos - 33325 

[문제 링크](https://acmicpc.net/problem/33325) 

### 성능 요약

메모리: 17940 KB, 시간: 1482 ms, 언어: C++20

### 분류

분류 없음

### 제출 일자

2026년 12월 23일 21:12:51

### 문제 설명

<p>Mr. Tzanca Hurricane wants to go visit his goddess girlfriend who lives on Mount Olympus. When planning his trip, he knows the temperature on the mountain for $n$ consecutive days. The temperature values can be viewed as an array $t$ of $n$ integers where $t_i$ represents the temperature on the $i$-th day.</p>

<p>Since the gasoline prices went up, he is very cautious with the gas consumption of his red Ferrari. In particular, he doesn't want to waste gas on cooling or heating. Mr. Hurricane doesn't want the temperature to be too low or too high. He has $q$ temperature ranges that he finds comfortable.</p>

<p>For each temperature range $(x, y)$ Mr. Hurricane gives you, he is curious how many different pairs $(\ell, r)$ there are such that $\min(t_{\ell}, t_{\ell + 1}, \ldots, t_{r}) = x$ and $\max(t_{\ell}, t_{\ell + 1}, \ldots, t_{r}) = y$. Please help him figure that out.</p>

### 입력 

 <p>The first line of input contains two integers $n$ and $q$ ($1 \leq n, q \leq 10^{5}$).</p>

<p>The second line contains $n$ integers $t_1, t_2, \ldots, t_n$ ($1 \leq t_i \leq n$).</p>

<p>The next $q$ lines describe the queries. The $i$-th of them contains the integers $x_i$ and $y_i$ ($1 \leq x_i \leq y_i \leq n$).</p>

### 출력 

 <p>The output will consist of $q$ lines, the $i$-th line containing a single integer, the answer to the $i$-th query.</p>

