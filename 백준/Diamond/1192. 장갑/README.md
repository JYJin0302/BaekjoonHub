# [Diamond IV] 장갑 - 1192 

[문제 링크](https://acmicpc.net/problem/1192) 

### 성능 요약

메모리: 67804 KB, 시간: 246 ms, 언어: C++20

### 분류

비트마스킹, 브루트포싱, 자료 구조, 수학, 스택

### 제출 일자

2027년 01월 02일 22:47:24

### 문제 설명

<p>In the dark basement of chemistry professor Acidrain’s house there are two drawers with gloves — one with left hand and other with right hand gloves. In each of them there are gloves of n diﬀerent colours. Professor knows how many gloves of each colour there are in each drawer (the number of gloves of the same colour may diﬀer in both drawers). He is also sure that it is possible to ﬁnd a pair of gloves of the same colour.</p>

<p>Professor’s experiment may be successful only if he uses gloves of the same colour (it does not matter which one), so before every experiment he goes to the basement and takes gloves from the drawers hoping that there will be at least one pair of the same colour. It is so dark in the basement that there is no possibility to recognize colour of any glove without going out of the basement. Professor hates going to the basement more than once (in case there was no pair of gloves of the same colour), as well as bringing unnecessarily large amounts of gloves to the laboratory.</p>

<p>Write a program that:</p>

<ul>
<li>reads the number of colours and the number of gloves in each colour in each drawer from the standard input,</li>
<li>calculates the smallest total number of gloves which must be taken to be sure that among them it is possible to ﬁnd at least one pair of gloves of the same colour (it is necessary to specify the exact number of gloves to be taken from each drawer),</li>
<li>writes the result to the standard output.</li>
</ul>

### 입력 

 <p>The ﬁrst line of the standard input contains one positive integer n (1 ≤ n ≤ 20) describing the number of distinct colours. The colours are numbered from 1 to n. The second line of input contains n non-negative integers 0 ≤ a<sub>1</sub>, a<sub>2</sub>,... a<sub>n</sub> ≤ 10<sup>8</sup>, where a<sub>i</sub> corresponds to the number of gloves of colour number i in the drawer with left hand gloves. Finally, the third line of input contains n non-negative integers 0 ≤ b<sub>1</sub>, b<sub>2</sub>,..., b<sub>n</sub> ≤ 10<sup>8</sup>, where b<sub>i</sub> corresponds to the number of gloves of colour number i in the drawer with right hand gloves.</p>

### 출력 

 <p>The ﬁrst line of the standard output should contain a single integer — the number of gloves which must be taken from the drawer with left hand gloves.</p>

<p>The second line of output should contain a single integer — the number of gloves which must be taken from the drawer with right hand gloves. The sum of these two numbers should be as small as possible. If there are several correct results, your program should output any of them.</p>

