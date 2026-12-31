# [Diamond II] Long Distance Coach - 17698 

[문제 링크](https://acmicpc.net/problem/17698) 

### 성능 요약

메모리: 20648 KB, 시간: 133 ms, 언어: C++20, 점수: 100점

### 분류

볼록 껍질을 이용한 최적화, 다이나믹 프로그래밍

### 제출 일자

2026년 12월 29일 16:29:14

### 문제 설명

<p>There is a long-distance coach between the city I and the city O. It has a water supply machine. Passengers and the driver can drink water from it. The coach departs from the city I at time 0, and arrives the city O at time X. On the route, there are N refilling points where we can put water into the machine. The coach will arrive at the i-th refilling point (1 ≤ i ≤ N) at time S<sub>i</sub>.</p>

<p>In the beginning, the machine does not have water in it. We can put water into it before departure. Also, we can put water into it when the coach is at a refilling point. The cost of water is W yen per liter regardless of the position of the coach.</p>

<p>At the city I, M passengers get on the coach. The passengers are numbered from 1 to M. No passengers get on the coach at places other than the city I. The j-th passenger (1 ≤ j ≤ M) needs a liter of water at time D<sub>j</sub>. If he drinks water, he will need a liter of water after a lapse of time T. In other words, the j-th passenger needs water at time D<sub>j</sub> + kT (k = 0, 1, 2, . . .). Here, 1 ≤ D<sub>j</sub> &lt; T is satisfied, and the value of T is the same for all passengers. If the machine does not have water in it when a passenger needs water, the passenger leaves the coach. If the j-th passenger leaves the coach before getting to the city O, we need to refund the fare. The cost for refund is C<sub>j</sub> yen.</p>

<p>The driver also needs water. If he drinks water, he will need a liter of water after a lapse of time T, just in the same way as passengers. In other words, the driver needs water at time kT (k = 0, 1, 2, . . .). If the machine does not have water in it when the driver needs water, the operation of the coach is stopped.</p>

<p>No two people will need water at the same time. When the coach arrives at the city O or a refilling point, neither passengers nor the driver need water.</p>

<p>Adjusting the amount of water put into machine at refilling points, we want to minimize the sum of the cost of water and the cost of refund, and to operate the coach until the city O. Your task is to decide where and how much we should put water into the water supply machine during the travel.</p>

<p>Given the traveling time for the coach, information on refilling points, and information on passengers and the driver, write a program which calculates the minimum of the sum of the cost of water and the cost of refund assuming the coach gets to the city O.</p>

### 입력 

 <p>Read the following data from the standard input.</p>

<ul>
<li>The first line of input contains five space separated integers X, N, M, W, T. This means the coach will arrive at the city O at time X, there are N refilling points, there are M passengers in the coach, the cost of water is W yen per liter, and the interval of time of water is T for passengers and the driver.</li>
<li>The i-th line (1 ≤ i ≤ N) of the following N lines contains an integer S<sub>i</sub>. This means the coach will arrive at the i-th refilling point at time S<sub>i</sub>.</li>
<li>The j-th line (1 ≤ j ≤ M) of the following M lines contains two space separated integers D<sub>j</sub> ,C<sub>j</sub>. This means the j-th passenger will need water at time D<sub>j</sub> for the first time, and the cost for refund for the j-th passenger is C<sub>j</sub>.</li>
</ul>

### 출력 

 <p>Write one line to the standard output. The output contains an integer, the minimum total cost.</p>

### 서브태스크

<div class="table-responsive"><table class="table table-bordered td-middle subtask-table" style="width: 100%;"><thead><tr><th style="width: 5%;">번호</th><th style="width: 5%;">배점</th><th style="width: 90%;">제한</th></tr></thead><tbody><tr data-subtask-id="1"><td>1</td><td>16</td><td class="subtask-body"><p>N ≤ 8, M ≤ 8.</p>
</td></tr><tr data-subtask-id="2"><td>2</td><td>30</td><td class="subtask-body"><p>N ≤ 100, M ≤ 100.</p>
</td></tr><tr data-subtask-id="3"><td>3</td><td>25</td><td class="subtask-body"><p>N ≤ 2 000, M ≤ 2 000.</p>
</td></tr><tr data-subtask-id="4"><td>4</td><td>29</td><td class="subtask-body"><p>There are no additional constraints.</p>
</td></tr></tbody></table></div>

