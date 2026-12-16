
# Solution
Instead of creating classic graph, we create $minimum$ $spanning$ $tree$.
We create array that keeps both vertices that create edge and value, which edge has.
Then we sort ascending by edge's values.
We iterate through each edge and with DSU decide whether or not join edge. If we are able to join edge, we add edge's value and return sum of values.
DSU algotihm:
We find "highest" parter for each vertex.
If two vertices belong to same partner we cannot unite these sub trees, as we would create cycle. 
Conversaly, if we are able to unite two trees, we join smaller to bigger tree. We join thoes trees on "highest" parents.

# Problem
There are n cities and m roads between them. Unfortunately, the condition of the roads is so poor that they cannot be used. Your task is to repair some of the roads so that there will be a decent route between any two cities.

For each road, you know its reparation cost, and you should find a solution where the total cost is as small as possible.

## Input

The first input line has two integers n and m: the number of cities and roads. The cities are numbered $1,2,…,n$.

Then, there are mmm lines describing the roads. Each line has three integers aaa, bbb and ccc: there is a road between cities aaa and bbb, and its reparation cost is ccc. All roads are two-way roads.

Every road is between two different cities, and there is at most one road between two cities.

## Output

Print one integer: the minimum total reparation cost. However, if there are no solutions, print "IMPOSSIBLE".

## Constraints

- $1 \le n \le 10^5$
- $1 \le m \le 2 \cdot 10^5$
- $1 \le a,b \le n$
- $1 \le c \le 10^9$

## Example

Input:

5 6
1 2 3
2 3 5
2 4 2
3 4 8
5 1 7
5 4 4

Output:

14