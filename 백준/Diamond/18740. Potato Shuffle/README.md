# [Diamond V] Potato Shuffle - 18740 

[문제 링크](https://acmicpc.net/problem/18740) 

### 성능 요약

메모리: 7468 KB, 시간: 26 ms, 언어: C++20

### 분류

조합론, 자료 구조, 수학, 세그먼트 트리, 집합과 맵

### 제출 일자

2026년 12월 25일 13:54:59

### 문제 설명

<p>Marichka has a lot of potato in her basement. There are n bags with potato in a line. The i-th of them contains a<sub>i</sub> potatoes.</p>

<p>Zenyk loves to shuffle those bags. During one shuffle operation he can grab two adjacent bags and swap their positions if the total number of potatoes in this two bags does not exceed number k. Zenyk can perform as many shuffle operations as he wishes.</p>

<p>Once Zenyk and Marichka wondered, what is the total number of bag permutations Zenyk can achieve. Two bag permutations are considered different if there is a position where two bags have different number of potatoes.</p>

### 입력 

 <p>The first line contains two integers n (1 ≤ n ≤ 10<sup>5</sup>) and k (0 ≤ k ≤ 2 · 10<sup>9</sup>). The second line contains n integers a<sub>i</sub> (1 ≤ a<sub>i</sub> ≤ 10<sup>9</sup>).</p>

### 출력 

 <p>Single integer — the number of different permutations modulo 10<sup>9</sup> + 7.</p>

