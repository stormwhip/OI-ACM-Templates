# 信息学竞赛代码模板

C++14 算法与数据结构模板，按《ACM 代码手册》的分类整理，共 93 份。

仓库地址：[OI-ACM-Templates](https://github.com/stormwhip/OI-ACM-Templates)

## 目录

- [数据结构](#数据结构)（20）
- [树与图论](#树与图论)（27）
- [字符串](#字符串)（9）
- [背包](#背包)（5）
- [动态规划](#动态规划)（6）
- [数学](#数学)（20）
- [计算几何](#计算几何)（6）

## 说明

- 洛谷题号为对应或相关练习题，题目的输入输出、数据范围未必与模板完全一致，提交前请按题意调整。
- 未标注题号的模板没有统一的模板题，可按算法自行套用。
- 代码使用竞赛常用写法（如 `#define int long long`），按 C++14 编译即可。

## 数据结构

| 模板 | 洛谷题号 |
| --- | --- |
| [并查集](数据结构/并查集.cpp) | [P3367](https://www.luogu.com.cn/problem/P3367) |
| [单调栈](数据结构/单调栈.cpp) | [P5788](https://www.luogu.com.cn/problem/P5788) |
| [单调队列](数据结构/单调队列.cpp) | [P1886](https://www.luogu.com.cn/problem/P1886) |
| [ST 表](<数据结构/ST 表.cpp>) | [P3865](https://www.luogu.com.cn/problem/P3865) |
| [分块](数据结构/分块.cpp) | [P3372](https://www.luogu.com.cn/problem/P3372) |
| [树状数组](数据结构/树状数组.cpp) | [P3374](https://www.luogu.com.cn/problem/P3374) |
| [线段树](数据结构/线段树.cpp) | [P3372](https://www.luogu.com.cn/problem/P3372) |
| [平衡树（PBDS）](数据结构/平衡树.cpp) | [P3369](https://www.luogu.com.cn/problem/P3369) |
| [可并堆（PBDS）](数据结构/可并堆.cpp) | [P3377](https://www.luogu.com.cn/problem/P3377) |
| [区间赋值与计数](数据结构/ODT.cpp) | — |
| [离散化](数据结构/离散化.cpp) | — |
| [离线二维数点](数据结构/离线二维数点.cpp) | [P2163](https://www.luogu.com.cn/problem/P2163) |
| [前缀和与差分](数据结构/前缀和与差分.cpp) | — |
| [二维前缀和与差分](数据结构/二维前缀和与差分.cpp) | — |
| [二分查找](数据结构/二分查找.cpp) | [P2249](https://www.luogu.com.cn/problem/P2249) |
| [实数二分](数据结构/实数二分.cpp) | — |
| [主席树](数据结构/主席树.cpp) | [P3834](https://www.luogu.com.cn/problem/P3834) |
| [可持久化 Trie](数据结构/可持久化Trie.cpp) | [P4735](https://www.luogu.com.cn/problem/P4735) |
| [李超线段树](数据结构/李超线段树.cpp) | [P4097](https://www.luogu.com.cn/problem/P4097) |
| [普通莫队](数据结构/莫队.cpp) | [P2709](https://www.luogu.com.cn/problem/P2709) |

## 树与图论

| 模板 | 洛谷题号 |
| --- | --- |
| [最近公共祖先（LCA）](树与图论/LCA.cpp) | [P3379](https://www.luogu.com.cn/problem/P3379) |
| [树链剖分](树与图论/树链剖分.cpp) | [P3384](https://www.luogu.com.cn/problem/P3384) |
| [单源最短路（Dijkstra）](树与图论/最短路.cpp) | [P4779](https://www.luogu.com.cn/problem/P4779) |
| [全源最短路（Floyd）](树与图论/Floyd.cpp) | — |
| [负环检测（SPFA）](树与图论/负环.cpp) | [P3385](https://www.luogu.com.cn/problem/P3385) |
| [最小生成树（Kruskal）](树与图论/最小生成树.cpp) | [P3366](https://www.luogu.com.cn/problem/P3366) |
| [拓扑排序](树与图论/拓扑排序.cpp) | — |
| [强连通分量与缩点](树与图论/缩点（强连通分量）.cpp) | [P3387](https://www.luogu.com.cn/problem/P3387) |
| [割点与点双连通分量](树与图论/割点与点双连通分量.cpp) | [P3388](https://www.luogu.com.cn/problem/P3388) |
| [边双连通分量](树与图论/边双连通分量.cpp) | [P8436](https://www.luogu.com.cn/problem/P8436) |
| [网络最大流（Dinic）](树与图论/网络最大流.cpp) | [P3376](https://www.luogu.com.cn/problem/P3376) |
| [二分图最大匹配](树与图论/二分图最大匹配.cpp) | [P3386](https://www.luogu.com.cn/problem/P3386) |
| [倍增求最近公共祖先](树与图论/倍增LCA.cpp) | [P3379](https://www.luogu.com.cn/problem/P3379) |
| [树的直径与重心](树与图论/树的直径与重心.cpp) | — |
| [最小费用最大流](树与图论/最小费用最大流.cpp) | [P3381](https://www.luogu.com.cn/problem/P3381) |
| [2-SAT](树与图论/2-SAT.cpp) | [P4782](https://www.luogu.com.cn/problem/P4782) |
| [欧拉路径](树与图论/欧拉路径.cpp) | [P7771](https://www.luogu.com.cn/problem/P7771) |
| [Tarjan离线LCA](树与图论/Tarjan离线LCA.cpp) | [P3379](https://www.luogu.com.cn/problem/P3379) |
| [Floyd最小环](树与图论/Floyd最小环.cpp) | [P6175](https://www.luogu.com.cn/problem/P6175) |
| [最小割树](树与图论/最小割树.cpp) | [P4897](https://www.luogu.com.cn/problem/P4897) |
| [二分图带权匹配](树与图论/二分图带权匹配.cpp) | [P6577](https://www.luogu.com.cn/problem/P6577) |
| [圆方树](树与图论/圆方树.cpp) | — |
| [树上差分](树与图论/树上差分.cpp) | [P3128](https://www.luogu.com.cn/problem/P3128) |
| [虚树](树与图论/虚树.cpp) | [P2495](https://www.luogu.com.cn/problem/P2495) |
| [树上启发式合并](树与图论/树上启发式合并.cpp) | — |
| [点分治](树与图论/点分治.cpp) | [P3806](https://www.luogu.com.cn/problem/P3806) |
| [动态树（LCT）](树与图论/动态树LCT.cpp) | [P3690](https://www.luogu.com.cn/problem/P3690) |

## 字符串

| 模板 | 洛谷题号 |
| --- | --- |
| [KMP 字符串匹配](字符串/KMP.cpp) | [P3375](https://www.luogu.com.cn/problem/P3375) |
| [字典树（Trie）](字符串/字典树（Trie）.cpp) | [P8306](https://www.luogu.com.cn/problem/P8306) |
| [最长回文子串（Manacher）](字符串/Manacher.cpp) | [P3805](https://www.luogu.com.cn/problem/P3805) |
| [字符串哈希](字符串/字符串哈希.cpp) | [P3370](https://www.luogu.com.cn/problem/P3370) |
| [Z函数（扩展KMP）](字符串/Z函数.cpp) | [P5410](https://www.luogu.com.cn/problem/P5410) |
| [AC 自动机](字符串/AC自动机.cpp) | [P3808](https://www.luogu.com.cn/problem/P3808) |
| [后缀数组](字符串/后缀数组.cpp) | [P3809](https://www.luogu.com.cn/problem/P3809) |
| [后缀自动机](字符串/后缀自动机.cpp) | [P3804](https://www.luogu.com.cn/problem/P3804) |
| [回文自动机](字符串/回文自动机.cpp) | [P3649](https://www.luogu.com.cn/problem/P3649) |

## 背包

| 模板 | 洛谷题号 |
| --- | --- |
| [01 背包](背包/01背包.cpp) | [P1048](https://www.luogu.com.cn/problem/P1048) |
| [完全背包](背包/完全背包.cpp) | [P1616](https://www.luogu.com.cn/problem/P1616) |
| [多重背包](背包/多重背包.cpp) | [P1776](https://www.luogu.com.cn/problem/P1776) |
| [分组背包](背包/分组背包.cpp) | [P1757](https://www.luogu.com.cn/problem/P1757) |
| [部分背包](背包/部分背包.cpp) | [P2240](https://www.luogu.com.cn/problem/P2240) |

## 动态规划

| 模板 | 洛谷题号 |
| --- | --- |
| [最长上升子序列（LIS）](动态规划/最长上升子序列（LIS）.cpp) | [P1020](https://www.luogu.com.cn/problem/P1020) |
| [最长公共子序列（LCS）](动态规划/最长公共子序列（LCS）.cpp) | — |
| [区间 DP（石子合并）](<动态规划/区间 DP（石子合并）.cpp>) | — |
| [树形 DP](<动态规划/树形 DP.cpp>) | — |
| [状压动态规划](动态规划/状压DP.cpp) | — |
| [数位动态规划](动态规划/数位DP.cpp) | [P2657](https://www.luogu.com.cn/problem/P2657) |

## 数学

| 模板 | 洛谷题号 |
| --- | --- |
| [模快速幂](数学/快速幂.cpp) | [P1226](https://www.luogu.com.cn/problem/P1226) |
| [矩阵快速幂](数学/矩阵快速幂.cpp) | [P3390](https://www.luogu.com.cn/problem/P3390) |
| [裴蜀定理与最大公约数](数学/裴蜀定理.cpp) | [P4549](https://www.luogu.com.cn/problem/P4549) |
| [扩展欧几里得（exGCD）](数学/扩展欧几里得（exGCD）.cpp) | — |
| [线性求逆元](数学/线性求逆元.cpp) | [P3811](https://www.luogu.com.cn/problem/P3811) |
| [组合数预处理](数学/组合数预处理.cpp) | — |
| [线性筛素数](数学/线性筛素数.cpp) | [P3383](https://www.luogu.com.cn/problem/P3383) |
| [质因数分解](数学/质因数分解.cpp) | — |
| [欧拉函数](数学/欧拉函数.cpp) | — |
| [有理数取余](数学/有理数取余.cpp) | [P2613](https://www.luogu.com.cn/problem/P2613) |
| [高斯消元](数学/高斯消元.cpp) | [P3389](https://www.luogu.com.cn/problem/P3389) |
| [扩展中国剩余定理（exCRT）](数学/扩展中国剩余定理.cpp) | [P4777](https://www.luogu.com.cn/problem/P4777) |
| [异或线性基](数学/线性基.cpp) | [P3812](https://www.luogu.com.cn/problem/P3812) |
| [Lucas 定理](数学/Lucas定理.cpp) | [P3807](https://www.luogu.com.cn/problem/P3807) |
| [矩阵树定理（无向图）](数学/矩阵树定理.cpp) | [P6178](https://www.luogu.com.cn/problem/P6178) |
| [多项式乘法（NTT）](数学/快速数论变换NTT.cpp) | [P3803](https://www.luogu.com.cn/problem/P3803) |
| [位运算卷积（FWT）](数学/FWT位运算卷积.cpp) | [P4717](https://www.luogu.com.cn/problem/P4717) |
| [扩展 BSGS](数学/扩展BSGS.cpp) | [P4195](https://www.luogu.com.cn/problem/P4195) |
| [Miller–Rabin 判素数与 Pollard–Rho 分解](数学/MillerRabin与PollardRho.cpp) | [P4718](https://www.luogu.com.cn/problem/P4718) |
| [扩展 Lucas 定理](数学/扩展Lucas定理.cpp) | [P4720](https://www.luogu.com.cn/problem/P4720) |

## 计算几何

| 模板 | 洛谷题号 |
| --- | --- |
| [扫描线求矩形并面积](计算几何/扫描线.cpp) | [P5490](https://www.luogu.com.cn/problem/P5490) |
| [凸包（Andrew）](计算几何/凸包（Andrew）.cpp) | [P2742](https://www.luogu.com.cn/problem/P2742) |
| [二维计算几何基础](计算几何/二维计算几何基础.cpp) | — |
| [旋转卡壳：平面最远点对](计算几何/旋转卡壳（平面最远点对）.cpp) | [P1452](https://www.luogu.com.cn/problem/P1452) |
| [闵可夫斯基和](计算几何/闵可夫斯基和.cpp) | — |
| [半平面交：多边形裁剪](计算几何/半平面交（多边形裁剪）.cpp) | [P4196](https://www.luogu.com.cn/problem/P4196) |
