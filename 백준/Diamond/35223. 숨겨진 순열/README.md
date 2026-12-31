# [Diamond V] 숨겨진 순열 - 35223 

[문제 링크](https://acmicpc.net/problem/35223) 

### 성능 요약

메모리: 2232 KB, 시간: 6 ms, 언어: C++20

### 분류

백트래킹

### 제출 일자

2026년 12월 31일 15:57:22

### 문제 설명

<p>When a fixed shuffle is applied to a deck of cards repeatedly, the deck will eventually return to its original order. The number of times the shuffle must be applied before this happens is called the <em>period</em> of the deck for that shuffle. In the present task, we consider the inverse question: rather than starting with a shuffle and finding its period, you are told, for each possible period, how many decks of cards have that period. Your task is to construct any shuffle consistent with this information.</p>

<p>Formally, there is a hidden permutation $f = (f_1, f_2, \dots, f_N)$, where $N$ is a given positive integer. A permutation is a list of numbers where each number from $1$ to $N$ occurs exactly once. Let $x = x_1x_2 \dots x_N$ be a binary string. We say that $f(x)$ ($f$ applied to $x$) is the new binary string $x_{f_1}x_{f_2} \dots x_{f_N}$, and the <em>period</em> of $x$ is the smallest positive integer $p$ such that</p>

<p>$$\underbrace{f(f(\cdots f(x)\cdots))}_{p\ \text{times}} = x.$$</p>

<p>It can be proven that for any permutation $f$ and any binary string $x$ of the same length, the period of $x$ exists. In other words, if you apply $f$ to $x$ enough times, you eventually get back $x$.</p>

<p>You are given the number $N$, and for each possible period $p$ you are given the number of binary strings (out of all $2^N$ possible binary strings) that have period $p$. Your task is to find any permutation $f$ that corresponds to the given information, or conclude that there is no such permutation.</p>

### 입력 

 <p>The input consists of:</p>

<ul>
<li>One line with integers $N$, $K$ ($2 \leq N \leq 100$, $1 \leq K \leq 1000$), the length of the permutation and the number of possible periods.</li>
<li>One line with $K$ integers $p_1, p_2, \dots, p_K$ ($1 \leq p_i \leq 10^9$). These are all the possible periods that binary strings of length $N$ can have, with respect to the hidden permutation. The numbers $p_i$ are all distinct, and are sorted in increasing order.</li>
<li>One line with $K$ integers $m_1, m_2, \dots, m_K$ ($1 \leq m_i \leq 2^{100}$). This means that there are $m_i$ binary strings with period $p_i$.</li>
</ul>

<p>Note that the numbers $m_i$ can be quite large!</p>

### 출력 

 <p>If there is no permutation $f$ that corresponds to the given information, print <code>impossible</code>. Otherwise, print one line with $N$ integers $f_1, f_2, \dots, f_N$, the permutation that you chose. Recall that the permutation should contain every integer from $1$ to $N$ exactly once. If there are multiple solutions, you can print any one of them.</p>

