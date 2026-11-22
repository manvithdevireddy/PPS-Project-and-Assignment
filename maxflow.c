#include <stdio.h>

#define MAX 20
#define INF 1000000000

int n;                       /* number of vertices            */
int cap[MAX][MAX];           /* original capacity of each edge */
int res[MAX][MAX];           /* remaining (residual) capacity  */
int visited[MAX];

/* DFS: try to push 'flow' from u to t. Returns the flow pushed (0 if none). */
int dfs(int u, int t, int flow)
{
    int v, f;
    if (u == t)
        return flow;
    visited[u] = 1;
    for (v = 0; v < n; v++) {
        if (!visited[v] && res[u][v] > 0) {
            f = dfs(v, t, flow < res[u][v] ? flow : res[u][v]);
            if (f > 0) {
                res[u][v] -= f;      /* use up forward capacity */
                res[v][u] += f;      /* add backward capacity   */
                return f;
            }
        }
    }
    return 0;
}

int main(void)
{
    int e, i, j, u, v, c, s, t, f, total = 0;

    printf("Enter vertices and edges: ");
    scanf("%d %d", &n, &e);
    if (n > MAX) {
        printf("Too many vertices (maximum is %d)\n", MAX);
        return 1;
    }
    printf("Enter each edge as: from to capacity\n");
    for (i = 0; i < e; i++) {
        scanf("%d %d %d", &u, &v, &c);
        cap[u][v] += c;              /* repeated edges add up */
        res[u][v] += c;
    }
    printf("Enter source and sink:\n");
    scanf("%d %d", &s, &t);

    for (;;) {
        for (i = 0; i < n; i++)
            visited[i] = 0;
        f = dfs(s, t, INF);
        if (f == 0)
            break;                   /* no augmenting path left */
        printf("Augmenting path found, flow = %d\n", f);
        total += f;
    }
    printf("Maximum flow = %d\n", total);

    printf("Flow on each edge:\n");
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            if (cap[i][j] > 0 && cap[i][j] > res[i][j])
                printf("%d -> %d : %d/%d\n", i, j, cap[i][j] - res[i][j], cap[i][j]);
    return 0;
}
