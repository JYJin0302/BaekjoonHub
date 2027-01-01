# [Platinum I] Bessie's Function - 33729 

[문제 링크](https://acmicpc.net/problem/33729) 

### 성능 요약

메모리: 30440 KB, 시간: 94 ms, 언어: C++20

### 분류

방향 비순환 그래프, 다이나믹 프로그래밍, 함수형 그래프, 그래프, 위상 정렬, 트리, 트리DP

### 제출 일자

2027년 01월 01일 22:34:10

### 문제 설명

<p>Bessie has a special function $f(x)$ that takes as input an integer in $[1, N]$ and returns an integer in $[1, N]$ ($1 \le N \le 2 \cdot 10^5$). Her function $f(x)$ is defined by $N$ integers $a_1 \ldots a_N$ where $f(x) = a_x$ ($1 \le a_i \le N$).</p>

<p>Bessie wants this function to be idempotent. In other words, it should satisfy $f(f(x)) = f(x)$ for all integers $x \in [1, N]$.</p>

<p>For a cost of $c_i$, Bessie can change the value of $a_i$ to any integer in $[1, N]$ ($1 \le c_i \le 10^9$). Determine the minimum total cost Bessie needs to make $f(x)$ idempotent.</p>

### 입력 

 <p>The first line contains $N$.</p>

<p>The second line contains $N$ space-separated integers $a_1,a_2,\dots,a_N$.</p>

<p>The third line contains $N$ space-separated integers $c_1,c_2,\dots,c_N$.</p>

### 출력 

 <p>Output the minimum total cost Bessie needs to make $f(x)$ idempotent.</p>

