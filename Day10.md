# Day 10 of Advent of Code 2026

The code below makes use of [a standard library](Std.md), which
also contains the `main` function that reads the input in the global variable `d`
where `n` contains the number of lines and `m` the length of the longest line,
and than calls the function `solve1` and `solve2`.

At 6:07. I observed that each robot is in the top left corner and the
shelters are in the bottom right corner.

```c

int dist[100][100];

int solveAt(int di, int dj, int n, int m)
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            dist[i][j] = 10000;
    
    dist[1][1] = 0;
    for (bool more = TRUE; more;)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                if (d[i+di][j+dj] != '#')
                {
                    int v = d[i+di][j+dj];
                    if (d[i+di+1][j+dj] < v) { v = d[i+di+1][j+dj]; more = TRUE; }
                    if (d[i+di-1][j+dj] < v) { v = d[i+di-1][j+dj]; more = TRUE; }
                    if (d[i+di][j+dj+1] < v) { v = d[i+di][j+dj+1]; more = TRUE; }
                    if (d[i+di][j+dj-1] < v) { v = d[i+di][j+dj-1]; more = TRUE; }
                    d[i+di][j+dj] = v;
                }
    return dist[n-2][m-2];
}

void solve1()
{
    num_t product = 1;
    for (int i = 0; i < n; )
    {
        num_t sum = 0;
        int h = 0;
        while (i+h < n && d[i+h][0] == '#')
            h++;
        int total_width = strlen(d[i]);
        int nr_robots = 0;
        for (int j = 0; j < m; j++)
            if (d[i+1][j] == '@')
                nr_robots++;
        int width = total_width / nr_robots;
        printf("%d %d %d\n", h, width, nr_robots);
        for (int r = 0; r < nr_robots; r++)
        {
            printf("%c%c ", d[i+1][r*width+1], d[i+h-2][r*width+width-1]);
        }
        i += h + 1;
        product *= sum;
        printf("\n\n");
    }
    printf("%lld\n", product);
}
```

At 6:27, the above code returned an segmentation fault. At 6:34, the
above code, printed numbers and pairs of '@S'.

```c
void solve1()
{
    num_t product = 1;
    for (int i = 0; i < n; )
    {
        num_t sum = 0;
        int h = 0;
        while (i+h < n && d[i+h][0] == '#')
            h++;
        int total_width = strlen(d[i]);
        int nr_robots = 0;
        for (int j = 0; j < m; j++)
            if (d[i+1][j] == '@')
                nr_robots++;
        int width = total_width / nr_robots;
        printf("%d %d %d\n", h, width, nr_robots);
        for (int r = 0; r < nr_robots; r++)
        {
            int length = solveAt(i, r*width, h, width+1);
            printf("%d ", length);
            sum += length;
        }
        i += h + 1;
        product *= sum;
        printf("\n\n");
    }
    printf("%lld\n", product);
}
```

At 6:38, that gets into an infinite loop.

```c
int solveAt(int di, int dj, int n, int m)
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            dist[i][j] = 10000;
    
    dist[1][1] = 0;
    for (bool more = TRUE; more;)
    {
        more = FALSE;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                if (d[i+di][j+dj] != '#')
                {
                    int v = d[i+di][j+dj];
                    if (d[i+di+1][j+dj] < v) { v = d[i+di+1][j+dj]; more = TRUE; }
                    if (d[i+di-1][j+dj] < v) { v = d[i+di-1][j+dj]; more = TRUE; }
                    if (d[i+di][j+dj+1] < v) { v = d[i+di][j+dj+1]; more = TRUE; }
                    if (d[i+di][j+dj-1] < v) { v = d[i+di][j+dj-1]; more = TRUE; }
                    d[i+di][j+dj] = v;
                }
    }
    return dist[n-2][m-2];
}
```
At 6:41, `solveAt` always returns 1000.

```c
int solveAt(int di, int dj, int n, int m)
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            dist[i][j] = 10000;
    
    printf("%c ", d[1+di][1+dj]);
    dist[1][1] = 0;
    for (bool more = TRUE; more;)
    {
        more = FALSE;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                if (d[i+di][j+dj] != '#')
                {
                    int min = 1000;
                    if (dist[i+di+1][j+dj] < min) min = dist[i+di+1][j+dj];
                    if (dist[i+di-1][j+dj] < min) min = dist[i+di-1][j+dj];
                    if (dist[i+di][j+dj+1] < min) min = dist[i+di][j+dj+1];
                    if (dist[i+di][j+dj-1] < min) min = dist[i+di][j+dj-1];
                    min++;
                    if (min < dist[i+di][j+dj])
                    {
                        more = TRUE;
                        dist[i+di][j+dj] = min;
                    }
                }
    }
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
            if (dist[i][j] == 10000)
                printf("  #");
            else
                printf("%3d", dist[i][j]);
        printf("\n");
    }
    printf("\n");

    return dist[n-2][m-2];
}
```

At 6:53, it only works for the first one??

```c
int solveAt(int di, int dj, int n, int m)
{
    //for (int i = 0; i < n; i++)
    //{
    //    for (int j = 0; j < m; j++)
    //        printf("%c", d[i+di][j+dj]);
    //    printf("\n");
    //}
    //printf("\n");

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            dist[i][j] = 10000;
    
    dist[1][1] = 0;
    for (bool more = TRUE; more;)
    {
        more = FALSE;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                if (d[i+di][j+dj] != '#')
                {
                    int min = 1000;
                    if (dist[i+1][j] < min) min = dist[i+1][j];
                    if (dist[i-1][j] < min) min = dist[i-1][j];
                    if (dist[i][j+1] < min) min = dist[i][j+1];
                    if (dist[i][j-1] < min) min = dist[i][j-1];
                    min++;
                    if (min < dist[i][j])
                    {
                        more = TRUE;
                        dist[i][j] = min;
                    }
                }
    }
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
            if (dist[i][j] == 10000)
                printf("  #");
            else
                printf("%3d", dist[i][j]);
        printf("\n");
    }
    printf("\n");

    return dist[n-2][m-2];
}
```

At 7:00:55, I submitted the correct answer with the above code.

### Second part of the puzzle.

It is what I had expected. What is the size of the state
space for each of the puzzles?


```c
void solve2()
{
    for (int i = 0; i < n; )
    {
        int h = 0;
        while (i+h < n && d[i+h][0] == '#')
            h++;
        int total_width = strlen(d[i]);
        int nr_robots = 0;
        for (int j = 0; j < m; j++)
            if (d[i+1][j] == '@')
                nr_robots++;
        int width = total_width / nr_robots;
        printf("%d %d %d\n", h, width, nr_robots);
        for (int r = 0; r < nr_robots; r++)
        {
            printf("%c%c ", d[i+1][r*width+1], d[i+h-2][r*width+width-1]);
        }
        i += h + 1;
        num_t size = 1;
        for (int r = 0; r < nr_robots; r++)
            size *= (h-2)*(h-2);
        printf(" %lld\n\n", size);
    }
}

```

At 7:11, for one of them, with many robots, it is huge.

```c
int dist2[12][100][100];

void solveAt2(int r, int di, int dj, int n, int m)
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            dist2[r][i][j] = 10000;
    
    dist2[r][n-2][m-2] = 0;
    for (bool more = TRUE; more;)
    {
        more = FALSE;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                if (d[i+di][j+dj] != '#')
                {
                    int min = 1000;
                    if (dist2[r][i+1][j] < min) min = dist2[r][i+1][j];
                    if (dist2[r][i-1][j] < min) min = dist2[r][i-1][j];
                    if (dist2[r][i][j+1] < min) min = dist2[r][i][j+1];
                    if (dist2[r][i][j-1] < min) min = dist2[r][i][j-1];
                    min++;
                    if (min < dist2[r][i][j])
                    {
                        more = TRUE;
                        dist2[r][i][j] = min;
                    }
                }
    }
}

void solve2()
{
    num_t product = 1;
    for (int i = 0; i < n; )
    {
        int h = 0;
        while (i+h < n && d[i+h][0] == '#')
            h++;
        int total_width = strlen(d[i]);
        int nr_robots = 0;
        for (int j = 0; j < m; j++)
            if (d[i+1][j] == '@')
                nr_robots++;
        int width = total_width / nr_robots;
        //printf("%d %d %d\n", h, width, nr_robots);
        for (int r = 0; r < nr_robots; r++)
            solveAt2(r, i, r*width, h, width+1);
        num_t sum = 0;
        for (int r = 0; r < nr_robots; r++)
            sum += dist2[r][1][1];
        product *= sum;
        //printf("\n\n");
        i += h + 1;
    }
    printf("%lld\n", product);
}

```

At 7:24, that returns the same value as for the first part.

```c
typedef struct state_s state_t, *state_p;
struct state_s
{
    int length;
    int min_dist;
    char x[12];
    char y[12];
    state_p next;
};

state_p free_states = NULL;
state_p alloc_state()
{
    if (free_states != NULL)
    {
        state_p result = free_states;
        free_states = result->next;
        result->next = NULL;
        return result;
    }
    state_p result = (state_p)malloc(sizeof(state_t));
    result->next = NULL;
    return result;
}

void free_state(state_p state)
{
    state->next = free_states;
    free_states = state;
}

void solve2()
{
    num_t product = 1;
    for (int i = 0; i < n; )
    {
        int h = 0;
        while (i+h < n && d[i+h][0] == '#')
            h++;
        int total_width = strlen(d[i]);
        int nr_robots = 0;
        for (int j = 0; j < m; j++)
            if (d[i+1][j] == '@')
                nr_robots++;
        int width = total_width / nr_robots;
        for (int r = 0; r < nr_robots; r++)
            solveAt2(r, i, r*width, h, width+1);
            
        for (int r = 0; r < nr_robots; r++)
        {
            for (int i = 0; i < h; i++)
            {
                for (int j = 0; j < width; j++)
                    if (dist2[r][i][j] == 10000)
                        printf("  #");
                    else
                        printf("%3d", dist2[r][i][j]);
                printf("\n");
            }
            printf("\n");
        }
        state_p states = alloc_state();
        states->length = 0;
        states->min_dist = 0;
        for (int r = 0; r < nr_robots; r++)
        {
            states->x[r] = 1;
            states->y[r] = 1;
            if (dist2[r][1][1] > states->min_dist)
                states->min_dist = dist2[r][1][1];
        }
        int min_length = -1;
        bool found = FALSE;
        for (state_p state = states; state != NULL && !found; state = state->next)
        {
            printf("%d ", state->min_dist);
            for (int r = 0; r < nr_robots; r++)
                printf("%d.%d ", state->x[r], state->y[r]);
            for (int dir = 0; dir < 4; dir++)
            {
                printf("\n ");
                char dx = 0;
                char dy = 0;
                     if (dir == 0) dx =  1;
                else if (dir == 1) dx = -1;
                else if (dir == 2) dy =  1;
                else if (dir == 3) dy = -1;
            
                state_p new_state = alloc_state();
                new_state->length = state->length + 1;
                bool improvement = FALSE;
                int new_min_dist = 0;
                for (int r = 0; r < nr_robots; r++)
                {
                    int x = state->x[r];
                    int y = state->y[r];
                    int old_left = dist2[r][x     ][y     ];
                    int new_left = dist2[r][x + dx][y + dy];
                    if (new_left == 10000)
                    {
                        new_state->x[r] = x;
                        new_state->y[r] = y;
                        new_left = old_left;
                    }
                    else
                    {
                        new_state->x[r] = x + dx;
                        new_state->y[r] = y + dy;
                        if (new_left < old_left)
                            improvement = TRUE;
                    }
                    printf("%d,%d ", old_left,new_left);
                    if (new_left > new_min_dist)
                        new_min_dist = new_left;
                }
                printf("(%d %d %d)", dir, new_min_dist, improvement);
                for (int r = 0; r < nr_robots; r++)
                    printf("%d=%d.%d=%d ",
                        state->x[r], new_state->x[r],
                        state->y[r], new_state->y[r]);
                if (new_min_dist == 0)
                {
                    found = TRUE;
                    min_length = new_state->length;
                    break;
                }
                if (!improvement)
                    free_state(new_state);
                else
                {
                    printf("X");
                    new_state->min_dist = new_state->length + new_min_dist;
                    state_p *ref_state = &states;
                    for (; (*ref_state) != NULL; ref_state = &(*ref_state)->next)
                        if (   (*ref_state)->length == new_state->length
                            && (*ref_state)->min_dist == new_state->min_dist)
                        {
                            bool equal = TRUE;
                            for (int r = 0; r < nr_robots; r++)
                                if (   (*ref_state)->x[r] != new_state->x[r]
                                    || (*ref_state)->y[r] != new_state->y[r])
                                {
                                    equal = FALSE;
                                    break;
                                }
                            if (equal)
                            {
                                printf("e %p %p ", (*ref_state), new_state);
                                for (int r = 0; r < nr_robots; r++)
                                    printf("%d=%d.%d=%d ",
                                        (*ref_state)->x[r], new_state->x[r],
                                        (*ref_state)->y[r], new_state->y[r]);
                                break;
                            }
                        }
                    if ((*ref_state) != NULL)
                    {
                        printf("f");
                        free_state(new_state);
                    }
                    else
                    {
                        *ref_state = new_state;
                        printf("a");
                        int count = 0;
                        for (state_p s = states; s != NULL; s = s->next)
                        {
                            //printf(" %p", s);
                            count++;
                        }
                        printf(" %d", count);
                    }
                }
            }
            printf("\n");
            //free_state(state);
        }
        printf("min_length = %d\n", min_length);
        product *= min_length;
        //printf("\n\n");
        i += h + 1;
    }
    printf("%lld\n", product);
}

bool use_sample = TRUE;
```

At 10:10, this returns the correct answers for the first two, but not the third.
I get some idea why. I am going to take a break and let it rest for some time.

At 17:45, I continued. New states are now appended at the end. That might not
be a good idea.

```c
struct state_s
{
    int length;
    int min_dist;
    int min_left;
    char x[12];
    char y[12];
    state_p next;
    state_p from;
    char n;
};

void print_instructions(state_p state)
{
    if (state == NULL || state->from == NULL)
        return;
    print_instructions(state->from);
    printf("%c", state->n);
}

void solve2()
{
    num_t product = 1;
    for (int i = 0; i < n; )
    {
        int h = 0;
        while (i+h < n && d[i+h][0] == '#')
            h++;
        int total_width = strlen(d[i]);
        int nr_robots = 0;
        for (int j = 0; j < m; j++)
            if (d[i+1][j] == '@')
                nr_robots++;
        int width = total_width / nr_robots;
        for (int r = 0; r < nr_robots; r++)
            solveAt2(r, i, r*width, h, width+1);
            
        for (int r = 0; r < nr_robots; r++)
        {
            for (int i = 0; i < h; i++)
            {
                for (int j = 0; j < width; j++)
                    if (dist2[r][i][j] == 10000)
                        printf("  #");
                    else
                        printf("%3d", dist2[r][i][j]);
                printf("\n");
            }
            printf("\n");
        }
        state_p states = alloc_state();
        states->length = 0;
        states->min_dist = 0;
        for (int r = 0; r < nr_robots; r++)
        {
            states->x[r] = 1;
            states->y[r] = 1;
            if (dist2[r][1][1] > states->min_dist)
                states->min_dist = dist2[r][1][1];
        }
        states->from = NULL;
        
        int min_length = -1;
        for (state_p state = states; state != NULL && min_length == -1; state = state->next)
        {
            printf("%d ", state->min_dist);
            for (int r = 0; r < nr_robots; r++)
                printf("%d.%d ", state->x[r], state->y[r]);
            print_instructions(state);
            for (int dir = 0; dir < 4; dir++)
            {
                //printf("\n ");
                char dx = 0;
                char dy = 0;
                     if (dir == 0) dx =  1;
                else if (dir == 1) dx = -1;
                else if (dir == 2) dy =  1;
                else if (dir == 3) dy = -1;
            
                state_p new_state = alloc_state();
                new_state->n = "RLDU"[dir];
                new_state->from = state;
                new_state->length = state->length + 1;
                //bool improvement = FALSE;
                int min_left = 0;
                for (int r = 0; r < nr_robots; r++)
                {
                    int x = state->x[r];
                    int y = state->y[r];
                    int old_left = dist2[r][x     ][y     ];
                    int new_left = dist2[r][x + dx][y + dy];
                    if (new_left == 10000)
                    {
                        new_state->x[r] = x;
                        new_state->y[r] = y;
                        new_left = old_left;
                    }
                    else
                    {
                        new_state->x[r] = x + dx;
                        new_state->y[r] = y + dy;
                        //if (new_left < old_left)
                        //    improvement = TRUE;
                    }
                    //printf("%d,%d ", old_left,new_left);
                    if (new_left > min_left)
                        min_left = new_left;
                }
                //printf("(%d %d %d)", dir, new_min_dist, improvement);
                //for (int r = 0; r < nr_robots; r++)
                //    printf("%d=%d.%d=%d ",
                //        state->x[r], new_state->x[r],
                //        state->y[r], new_state->y[r]);
                if (min_left == 0)
                {
                    printf("\n");
                    print_instructions(new_state);
                    min_length = new_state->length;
                    break;
                }
                //if (!improvement)
                //    free_state(new_state);
                //else
                {
                    //printf("X");
                    new_state->min_left = min_left;
                    new_state->min_dist = new_state->length + min_left;
                    state_p *ref_state = &states;
                    for (; (*ref_state) != NULL; ref_state = &(*ref_state)->next)
                        if ((*ref_state)->min_left == new_state->min_left)
                        {
                            bool equal = TRUE;
                            for (int r = 0; r < nr_robots; r++)
                                if (   (*ref_state)->x[r] != new_state->x[r]
                                    || (*ref_state)->y[r] != new_state->y[r])
                                {
                                    equal = FALSE;
                                    break;
                                }
                            if (equal)
                            {
                                if ((*ref_state)->length > new_state->length)
                                {
                                    state_p old_state = (*ref_state);;
                                    (*ref_state) = old_state->next;
                                    free_state(old_state);
                                }
                                else
                                {
                                    free_state(new_state);
                                    new_state = NULL;
                                }
                                //printf("e %p %p ", (*ref_state), new_state);
                                //for (int r = 0; r < nr_robots; r++)
                                //    printf("%d=%d.%d=%d ",
                                //        (*ref_state)->x[r], new_state->x[r],
                                //        (*ref_state)->y[r], new_state->y[r]);
                                break;
                            }
                        }
                    if (new_state != NULL)
                    {
                        ref_state = &states;
                        while ((*ref_state) != NULL && (*ref_state)->min_dist <= new_state->min_dist)
                            ref_state = &(*ref_state)->next;
                        new_state->next = (*ref_state);
                        (*ref_state) = new_state;
                    }
                }
            }
            printf("\n");
            //free_state(state);
        }
        printf("min_length = %d\n", min_length);
        product *= min_length;
        //printf("\n\n");
        i += h + 1;
    }
    printf("%lld\n", product);
}
```

At 18:33, it finds the correct solution for the sample input.

At 18:42, it takes longer than expected. Maybe make the search
more depth first.

```c
void solve2()
{
    num_t product = 1;
    for (int i = 0; i < n; )
    {
        int h = 0;
        while (i+h < n && d[i+h][0] == '#')
            h++;
        int total_width = strlen(d[i]);
        int nr_robots = 0;
        for (int j = 0; j < m; j++)
            if (d[i+1][j] == '@')
                nr_robots++;
        int width = total_width / nr_robots;
        for (int r = 0; r < nr_robots; r++)
            solveAt2(r, i, r*width, h, width+1);
            
        for (int r = 0; r < nr_robots; r++)
        {
            for (int i = 0; i < h; i++)
            {
                for (int j = 0; j < width; j++)
                    if (dist2[r][i][j] == 10000)
                        printf("  #");
                    else
                        printf("%3d", dist2[r][i][j]);
                printf("\n");
            }
            printf("\n");
        }
        state_p states = alloc_state();
        states->length = 0;
        states->min_dist = 0;
        for (int r = 0; r < nr_robots; r++)
        {
            states->x[r] = 1;
            states->y[r] = 1;
            if (dist2[r][1][1] > states->min_dist)
                states->min_dist = dist2[r][1][1];
        }
        states->from = NULL;
        
        int min_length = -1;
        for (state_p state = states; state != NULL && min_length == -1; state = state->next)
        {
            //printf("%d ", state->min_dist);
            //for (int r = 0; r < nr_robots; r++)
            //    printf("%d.%d ", state->x[r], state->y[r]);
            //print_instructions(state);
            for (int dir = 0; dir < 4; dir++)
            {
                //printf("\n ");
                char dx = 0;
                char dy = 0;
                     if (dir == 0) dx =  1;
                else if (dir == 1) dx = -1;
                else if (dir == 2) dy =  1;
                else if (dir == 3) dy = -1;
            
                state_p new_state = alloc_state();
                new_state->n = "RLDU"[dir];
                new_state->from = state;
                new_state->length = state->length + 1;
                //bool improvement = FALSE;
                int min_left = 0;
                for (int r = 0; r < nr_robots; r++)
                {
                    int x = state->x[r];
                    int y = state->y[r];
                    int old_left = dist2[r][x     ][y     ];
                    int new_left = dist2[r][x + dx][y + dy];
                    if (new_left == 10000)
                    {
                        new_state->x[r] = x;
                        new_state->y[r] = y;
                        new_left = old_left;
                    }
                    else
                    {
                        new_state->x[r] = x + dx;
                        new_state->y[r] = y + dy;
                        //if (new_left < old_left)
                        //    improvement = TRUE;
                    }
                    //printf("%d,%d ", old_left,new_left);
                    if (new_left > min_left)
                        min_left = new_left;
                }
                //printf("(%d %d %d)", dir, new_min_dist, improvement);
                //for (int r = 0; r < nr_robots; r++)
                //    printf("%d=%d.%d=%d ",
                //        state->x[r], new_state->x[r],
                //        state->y[r], new_state->y[r]);
                if (min_left == 0)
                {
                    //printf("\n");
                    print_instructions(new_state);
                    min_length = new_state->length;
                    break;
                }
                //if (!improvement)
                //    free_state(new_state);
                //else
                {
                    //printf("X");
                    new_state->min_left = min_left;
                    new_state->min_dist = new_state->length + min_left;
                    state_p *ref_state = &states;
                    for (; (*ref_state) != NULL; ref_state = &(*ref_state)->next)
                        if ((*ref_state)->min_left == new_state->min_left)
                        {
                            bool equal = TRUE;
                            for (int r = 0; r < nr_robots; r++)
                                if (   (*ref_state)->x[r] != new_state->x[r]
                                    || (*ref_state)->y[r] != new_state->y[r])
                                {
                                    equal = FALSE;
                                    break;
                                }
                            if (equal)
                            {
                                if ((*ref_state)->length > new_state->length)
                                {
                                    state_p old_state = (*ref_state);;
                                    (*ref_state) = old_state->next;
                                    free_state(old_state);
                                }
                                else
                                {
                                    free_state(new_state);
                                    new_state = NULL;
                                }
                                //printf("e %p %p ", (*ref_state), new_state);
                                //for (int r = 0; r < nr_robots; r++)
                                //    printf("%d=%d.%d=%d ",
                                //        (*ref_state)->x[r], new_state->x[r],
                                //        (*ref_state)->y[r], new_state->y[r]);
                                break;
                            }
                        }
                    if (new_state != NULL)
                    {
                        ref_state = &state->next;
                        while (   (*ref_state) != NULL 
                               && (   (*ref_state)->min_dist < new_state->min_dist
                                   || (   (*ref_state)->min_dist == new_state->min_dist
                                          && (*ref_state)->length >= new_state->length)))                                       
                            ref_state = &(*ref_state)->next;
                        new_state->next = (*ref_state);
                        (*ref_state) = new_state;
                    }
                }
            }
            //printf("\n");
            //free_state(state);
        }
        printf("min_length = %d\n", min_length);
        product *= min_length;
        //printf("\n\n");
        i += h + 1;
    }
    printf("%lld\n", product);
}

bool use_sample = FALSE;
```

At 19:29:56, I submitted the correct answer with the above code.
The execution time was 5m7,467s.

### After

I want to make some attempts to make the second part a bit faster.

I first attempted to create a stronger heuristic function by not just
calculating the distance, but also the minimal number of movements
that have to be made to arrive at a position. But the idea did not
have a positive effect. For some cases it even increased the
execution time.


### Executing this page

The command to process this markdown file, is:
```
../IParse/software/MarkDownC Std.md Day10.md >day10.c; gcc -g -Wall day10.c -o day10; ./day10
```
I run the bash file [`runOnSave.sh`](runOnSave.sh) with `10` as the argument,
which everytime when I save this file, runs the above command and shows the
result or the first compile errors, if there are any.

The C file that is compiled is [day10.c](day10.c).



