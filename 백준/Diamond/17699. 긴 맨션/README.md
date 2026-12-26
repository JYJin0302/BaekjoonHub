# [Diamond III] 긴 맨션 - 17699 

[문제 링크](https://acmicpc.net/problem/17699) 

### 성능 요약

메모리: 28688 KB, 시간: 214 ms, 언어: C++20, 점수: 100점

### 분류

이분 탐색, 분할 정복, 자료 구조, 세그먼트 트리, 집합과 맵

### 제출 일자

2026년 12월 26일 22:23:49

### 문제 설명

<p>There is a wide mansion near JOI-kun’s house. The mansion has N rooms located in a row from east to west. The i-th room from the eastmost room is called the room i. For each i with 1 ≤ i ≤ N −1, the room i and the room i + 1 are connected by a corridor. We can pass corridors in both directions. We need a key to enter a corridor from a room. Each key has a number called the type. More than one keys can have the same type.</p>

<p>From the room i or the room i + 1, we need a key of type C<sub>i</sub> to enter a corridor between them.</p>

<p>There are B<sub>i</sub> keys in the room i. Their types are A<sub>i, j</sub> (1 ≤ j ≤ B<sub>i</sub>). If JOI-kun enters a room, he will pick up all the keys in that room. After that, he can use them to enter corridors.</p>

<p>JOI-kun can use keys as many times as he wants. Sometimes, he gets several keys of the same type. But, he has no special advantage to have several keys of the same type compared with the case where he has only one key of that type.</p>

<p>To deal with the situation where he gets lost in the mansion, JOI-kun plans to write a program which answers the following queries:</p>

<ul>
<li>If JOI-kun comes into the room x without any keys, can he move to the room y?</li>
</ul>

<p>Your task is to write a program which answers the above queries, instead of JOI-kun.</p>

<p>Given information of the mansion and the queries, write a program which determines, for each query, whether he can move from a room to another room assuming he is now in the mansion without any keys.</p>

### 입력 

 <p>Read the following data from the standard input.</p>

<ul>
<li>The first line of input contains an integer N, the number of rooms in the mansion.</li>
<li>The second line of input contains N − 1 space separated integers C<sub>1</sub>, C<sub>2</sub>, . . . ,C<sub>N−1</sub>. This means we need a key of type C<sub>i</sub> to enter a corridor connecting the room i and the room i + 1.</li>
<li>The i-th line (1 ≤ i ≤ N) of the following N lines contains a positive integer B<sub>i</sub>, and B<sub>i</sub> space separated integers A<sub>i,1</sub>, A<sub>i,2</sub>, . . . , A<sub>i,B<sub>i</sub></sub>. This means there are B<sub>i</sub> keys in the room i, and their types are A<sub>i,j</sub> (1 ≤ j ≤ B<sub>i</sub>).</li>
<li>The following line contains an integer Q, the number of queries.</li>
<li>The k-th line (1 ≤ k ≤ Q) of the following Q lines contains two space separated integers X<sub>k</sub>, Y<sub>k</sub>. This means the k-th query asks whether JOI-kun can move from the room X<sub>k</sub> to the room Y<sub>k</sub> assuming he is now in the room X<sub>k</sub> without any keys.</li>
</ul>

### 출력 

 <p>Write Q lines to the standard output. The k-th line (1 ≤ k ≤ Q) of the Q lines contains YES if he can move from the room Xk to the room Yk assuming he is now in the room Xk without any keys. Otherwise, it contains NO.</p>

### 서브태스크 1 (5점)

<ul>
<li>N ≤ 5 000.</li>
<li>Q ≤ 5 000.</li>
<li>B<sub>1</sub> + B<sub>2</sub> + · · · + B<sub>N</sub> ≤ 5 000.</li>
</ul>

### 서브태스크 2 (5점)

<ul>
<li>N ≤ 5 000.</li>
<li>B<sub>1</sub> + B<sub>2</sub> + · · · + B<sub>N</sub> ≤ 5 000.</li>
</ul>

### 서브태스크 3 (15점)

<ul>
<li>N ≤ 100 000.</li>
<li>C<sub>i</sub> ≤ 20 (1 ≤ i ≤ N − 1).</li>
<li>A<sub>i,j</sub> ≤ 20 (1 ≤ i ≤ N, 1 ≤ j ≤ B<sub>i</sub>).</li>
</ul>

### 서브태스크 4 (75점)

<p>There are no additional constraints.</p>

