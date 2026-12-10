# Solution
-1 <- unvisited
0 <- currently processed
1 <- fully processed

Use DFS:
1. Mark the current vertex as `0`.
    
2. Visit all its neighbours.
    
3. If an edge leads to a vertex marked `0`, a cycle has been detected.
    
4. Skip neighbours already marked `1`.
    
5. After processing all neighbours, mark the current vertex as `1` and append it to the result.

# Problem

You have to complete nnn courses. There are mmm requirements of the form "course a has to be completed before course b". Your task is to find an order in which you can complete the courses.

## Input

The first input line has two integers nnn and mmm: the number of courses and requirements. The courses are numbered $1,2,…,n1,2,\dots,n1,2,…,n$.

After this, there are m lines describing the requirements. Each line has two integers a and b: course a has to be completed before course b.

## Output

Print an order in which you can complete the courses. You can print any valid order that includes all the courses.

If there are no solutions, print "IMPOSSIBLE".

## Constraints

- $1≤n≤10^5$
- $1 \le m \le 2 \cdot 10^5$
- $1 \le a,b \le n$

## Example

Input:

5 3
1 2
3 1
4 5

Output:

3 4 1 5 2
