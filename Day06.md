# Day 6 of Advent of Code 2026

The code below makes use of [a standard library](Std.md), which
also contains the `main` function that reads the input in the global variable `d`
where `n` contains the number of lines and `m` the length of the longest line,
and than calls the function `solve1` and `solve2`.

```c
void solve1()
{
    printf("%d %d\n", n, m);
}
```

At 6:04, How many different numbers are there? Lets count the connections.

```c
void solve1()
{
    int nr_edges = 0;
    for (int i = 0; i < n; i++)
        for (char *s = d[i]; *s != '\0'; s++)
            if (*s == ',' || *s == '-')
                nr_edges++;
    
    for (int i = 2; i*(i-1) <= nr_edges; i++)
        printf("%d %d\n", i, i*(i-1));
    printf("%d\n", nr_edges);
}
```

At 6:11, my guess is that there are about 3600 different vertices. Let construct the
graph.

```c

struct {
    int id;
    int ids[4];
    int nr_ids;
} graph[4000];
int nr_v = 0;

void read_graph()
{
    for (int i = 0; i < n; i++)
    {
        char *s = d[i];
        int id = parse_number(&s);
        int k = 0;
        for (; k < nr_v; k++)
            if (graph[k].id == id)
                break;
        if (k == nr_v)
        {
            graph[nr_v].id = id;
            graph[nr_v].nr_ids = 0;
            nr_v++;
        }
        s++;
        while (*s != '\0')
        {
            graph[k].ids[graph[k].nr_ids++] = parse_number(&s);
            if (*s != ',')
                break;
            s++;
        }
    }
    
    // Make it complete
    int k = nr_v;
    for (int i = 0; i < k; i++)
        for (int j = 0; j < graph[i].nr_ids && graph[i].ids[j] > 0; j++)
        {
            int o_id = graph[i].ids[j];
            int i2 = 0;
            for (; i2 < nr_v; i2++)
                if (graph[i2].id == o_id)
                    break;
            if (i2 == nr_v)
            {
                graph[nr_v].id = o_id;
                graph[nr_v].nr_ids = 0;
                nr_v++;
            }
            graph[i2].ids[graph[i2].nr_ids++] = -graph[i].id;
        }
}

void solve1()
{
    read_graph();

    int nr_corners = 0;
    int nr_sides = 0;
    int nr_middle = 0;
    printf("nr_v = %d\n", nr_v);
    for (int i = 0; i < nr_v; i++)
        if (graph[i].nr_ids == 2)
            nr_corners++;
        else if (graph[i].nr_ids == 3)
            nr_sides++;
        else if (graph[i].nr_ids == 4)
            nr_middle++;
    printf("%d %d %d %d\n", nr_corners, nr_sides, nr_middle, nr_corners + nr_sides + nr_middle); 
}
```

At 6:34, I conclude that numbers are placed in a square of size 41, because 41 times 41 = 1681.

```c
int square[41][41];

int abs(int i) { return i < 0 ? -i : i; }

int find_e(int v, int id)
{
    int e = 0;
    for (; e < graph[v].nr_ids; e++)
        if (abs(graph[v].ids[e]) == id)
            break;
    return e;
}

void fill_square(void)
{
    // find the first corner point
    int v = 0;
    for (; v < nr_v; v++)
        if (graph[v].nr_ids == 2)
            break;
    square[0][0] = graph[v].id;

    // fill top edge
    for (int j = 1; j < 41; j++)
    {
        for (v = 0; v < nr_v; v++)
            if (graph[v].nr_ids == (j == 40 ? 2 : 3))
            {
                int e = find_e(v, square[0][j-1]);
                if (e < graph[v].nr_ids)
                {
                    square[0][j] = abs(graph[v].id);
                    break;
                }
            }
    }
    
    printf("H");
    for (int i = 0; i < 1; i++)
    {
        for (int j = 0; j < 41; j++)
            printf("%5d", square[i][j]);
        printf("\n");
    }
}

void solve1()
{
    read_graph();

    fill_square();
}
```

At 7:05, that did not work completely correctly.

```c
bool used[4000];

int find_e(int v, int id)
{
    int e = 0;
    for (; e < graph[v].nr_ids; e++)
    {
        int v2 = abs(graph[v].ids[e]);
        if (v2 == id)
            break;
    }
    return e;
}

void fill_square(void)
{
    for (int i = 0; i < 4000; i++)
        used[i] = FALSE;

    // find the first corner point
    int v = 0;
    for (; v < nr_v; v++)
        if (graph[v].nr_ids == 2)
            break;
    square[0][0] = graph[v].id;

    // fill top edge
    for (int j = 1; j < 41; j++)
        for (v = 0; v < nr_v; v++)
            if (!used[graph[v].id] && graph[v].nr_ids == (j == 40 ? 2 : 3))
            {
                int e = find_e(v, square[0][j-1]);
                if (e < graph[v].nr_ids)
                {
                    square[0][j] = graph[v].id;
                    used[graph[v].id] = TRUE;
                    break;
                }
            }
    
    for (int i = 1; i < 41; i++)
        for (int j = 0; j < 41; j++)
            for (v = 0; v < nr_v; v++)
                if (!used[graph[v].id] && graph[v].nr_ids == (j == 0 && j == 40 ? 3 : 4) - (i == 40 ? 1 : 0))
                {
                    int e = find_e(v, square[i-1][j]);
                    if (e < graph[v].nr_ids)
                    {
                        square[0][j] = graph[v].id;
                        used[graph[v].id] = TRUE;
                        break;
                    }
                }
    
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 41; j++)
            printf("%5d", square[i][j]);
        printf("\n");
    }
}

void solve1()
{
    read_graph();

    fill_square();
}
```
At 7,27, that gives all zero's for the other lines.

```c

int find_e(int v, int id)
{
    for (int e = 0; e < graph[v].nr_ids; e++)
        if (abs(graph[v].ids[e]) == id)
            return e;
    return -1;
}

void fill_square(void)
{
    for (int i = 0; i < 4000; i++)
        used[i] = FALSE;

    // find the first corner point
    int v = 0;
    for (; v < nr_v; v++)
        if (graph[v].nr_ids == 2)
            break;
    square[0][0] = graph[v].id;
    used[graph[v].id] = TRUE;

    // fill top edge
    for (int j = 1; j < 41; j++)
        for (v = 0; v < nr_v; v++)
            if (!used[graph[v].id] && graph[v].nr_ids == (j == 40 ? 2 : 3))
            {
                int e = find_e(v, square[0][j-1]);
                if (e != -1)
                {
                    square[0][j] = graph[v].id;
                    used[graph[v].id] = TRUE;
                    break;
                }
            }
    
    for (int i = 1; i < 41; i++)
        for (int j = 0; j < 41; j++)
            for (v = 0; v < nr_v; v++)
                if (!used[graph[v].id])//  && graph[v].nr_ids == (j == 0 && j == 40 ? 3 : 4) - (i == 40 ? 1 : 0))
                {
                    int e = find_e(v, square[i-1][j]);
                    if (e != -1)
                    {
                        square[i][j] = graph[v].id;
                        used[graph[v].id] = TRUE;
                        break;
                    }
                }
    
    for (int i = 0; i < 41; i++)
    {
        for (int j = 0; j < 41; j++)
            printf("%5d", square[i][j]);
        printf("\n");
    }
}
```

At 7:33, that seems to fill the square correctly.

```c
void solve1()
{
    read_graph();

    fill_square();
    
    printf("%d\n", square[20][20]);
}
```

At 7:34:47, I submitted the correct answer.

### Second part of the puzzle.

```c
void solve2()
{
    int x[3], y[3];
    for (int i = 0; i < 41; i++)
        for (int j = 0; j < 41; j++)
            if (square[i][j] < 4)
                printf("%d: %2d %2d\n", square[i][j], i, j);
}

```
At 7:44, that prints the coordinates of the points in the square.

```c

void solve2()
{
    int x[3], y[3];
    int tx, ty;
    for (int i = 0; i < 41; i++)
        for (int j = 0; j < 41; j++)
            if (square[i][j] < 4)
            {
                x[square[i][j]] = i;
                y[square[i][j]] = j;
            }
            else if (square[i][j] == 2026)
            {
                tx = i;
                ty = j;
            }
    for (int i = 0; i < 3; i++)
        printf("%d: %d,%d\n", i, x[i], y[i]);
    printf("%d, %d\n", tx, ty);
}

```

At 7:50, I realize the above is incorrect.

```c

void solve2()
{
    int x[4], y[4];
    int tx, ty;
    for (int i = 0; i < 41; i++)
        for (int j = 0; j < 41; j++)
            if (square[i][j] < 4)
            {
                x[square[i][j]] = i;
                y[square[i][j]] = j;
            }
            else if (square[i][j] == 2026)
            {
                tx = i;
                ty = j;
            }
    for (int i = 1; i < 4; i++)
        printf("%d: %d,%d\n", i, x[i], y[i]);
    printf("%d, %d\n", tx, ty);
}

```

At 7:54, it seems I am lucky and that square in the correct orientation.

```c

void solve2()
{
    int x[4], y[4];
    int tx, ty;
    for (int i = 0; i < 41; i++)
        for (int j = 0; j < 41; j++)
            if (square[i][j] < 4)
            {
                x[square[i][j]] = i;
                y[square[i][j]] = j;
            }
            else if (square[i][j] == 2026)
            {
                tx = i;
                ty = j;
            }
    for (int i = 1; i < 4; i++)
        printf("%d: %d,%d\n", i, x[i] + 20, y[i] + 26);
    printf("%d, %d\n", tx + 20, ty + 26);
}

```

At 7:56:38 and after I substituted the offset, did print the correct coordinates for
the point with id 2026.

### Afterwards.

Afterwards, I realized that I did not read the description
correctly. I thought that the edges were directionals while it
clearly states that the are not. I could also have made things
a bit easier if I had first figured out the largest id, which seems
to be 2026, using the following function.

```c
void print_max_id()
{
    int max_id = 0;
    for (int i = 0; i < n; i++)
    {
        char *s = d[i];
        while (*s != '\0')
        {
            int id = parse_number(&s);
            if (id > max_id)
                max_id = id;
            if (*s != ',')
                break;
            s++;
        }
    }
    printf("max id = %d\n", max_id);
}
```

It is indeed 2026. So, the graph could have been easier defined with:

```c
typedef struct vertex_s vertex_t;
struct vertex_s
{
    int to[4];
    int nr_to;
};
vertex_t vertex[2027];
```

And the function to read the graph would than become:

```c
void read_vertices()
{
    for (int i = 0; i < 2027; i++)
        vertex[i].nr_to = 0;
        
    for (int i = 0; i < n; i++)
    {
        char *s = d[i];
        int v1 = parse_number(&s);
        while (*s == '-' || *s == ',')
        {
            s++;
            int v2 = parse_number(&s);
            vertex[v1].to[vertex[v1].nr_to++] = v2;
            vertex[v2].to[vertex[v2].nr_to++] = v1;
        }
    }
}

int main(int argc, char *argv[])
{

    ...
    
    read_vertices();
}

```

Now filling the square becomes:

```c

struct vertex_s
{
    ...
    bool used;
};

bool have_edge(int v1, int v2)
{
    for (int i = 0; i < vertex[v1].nr_to; i++)
        if (vertex[v1].to[i] == v2)
            return TRUE;
    return FALSE;
}

void fill_square_2(void)
{
    for (int i = 0; i < 2027; i++)
        vertex[i].used = FALSE;

    // fill in the first corner point
    for (int v = 0; v < 2027; v++)
        if (vertex[v].nr_to == 2)
        {
            square[0][0] = v;
            vertex[v].used = TRUE;
            break;
        }

    // fill top edge of the square
    for (int j = 1; j < 41; j++)
        for (int v = 0; v < 2027; v++)
            if (   vertex[v].nr_to == (j == 40 ? 2 : 3)
                && !vertex[v].used && have_edge(v, square[0][j-1]))
            {
                square[0][j] = v;
                vertex[v].used = TRUE;
                break;
            }
    
    // fill the rest
    for (int i = 1; i < 41; i++)
        for (int j = 0; j < 41; j++)
            for (int v = 0; v < 2027; v++)
                if (!vertex[v].used && have_edge(v, square[i-1][j]))
                {
                    square[i][j] = v;
                    vertex[v].used = TRUE;
                    break;
                }
}

int main(int argc, char *argv[])
{

    ...
    
    fill_square_2();
    printf("\nAfter:\n%d\n", square[20][20]);
}

```

Which prints the correct answer for the first part.

Now lets implement the algorithm for solving the second part of the
puzzle (in case I did not have luck):

```c
void alt_solve2()
{
    // Find the positions of the ID's 2026, 1, 2, 3:
    int p_x[4];
    int p_y[4];
    
    for (int x = 0; x < 41; x++)
        for (int y = 0; y < 41; y++)
        {
            int id = square[x][y];
            if (id == 2026)
            {
                p_x[0] = x;
                p_y[0] = y;
            }
            else if (0 < id && id < 4)
            {
                p_x[id] = x;
                p_y[id] = y;
            }
        }
    
    // From the descriptiong of the desired locations:
    int dx_1_2 = 29 - 47;
    int dy_1_2 = 59 - 30;
    int dx_1_3 = 56 - 47;
    int dy_1_3 = 35 - 30;

    // X,Y in correct direction
    int dx = dx_1_2 / (p_x[2] - p_x[1]);
    int dy = dy_1_3 / (p_y[3] - p_y[1]);
    if (    dx * (p_x[2] - p_x[1]) == dx_1_2
        &&  dy * (p_y[2] - p_y[1]) == dy_1_2
        &&  dx * (p_x[3] - p_x[1]) == dx_1_3
        &&  dy * (p_y[3] - p_y[1]) == dy_1_3)
    {
        printf("%d,%d\n", 47 + dx * (p_x[0] - p_x[1]), 30 + dy * (p_y[0] - p_y[1]));
    }
    
    // X,Y swapped
    dx = dx_1_2 / (p_y[2] - p_y[1]);
    dy = dy_1_3 / (p_x[3] - p_x[1]);
    if (    dx * (p_y[2] - p_y[1]) == dx_1_2
        &&  dy * (p_x[2] - p_x[1]) == dy_1_2
        &&  dx * (p_y[3] - p_y[1]) == dx_1_3
        &&  dy * (p_x[3] - p_x[1]) == dy_1_3)
    {
        printf("%d,%d\n", 47 + dx * (p_y[0] - p_y[1]), 30 + dy * (p_x[0] - p_x[1]));
    }
}

int main(int argc, char *argv[])
{

    ...
    
    alt_solve2();
}

```

At 9:45, I finished the above. So, if I had it done like this, I
still would have taken about the same time.

### Executing this page

The command to process this markdown file, is:
```
../IParse/software/MarkDownC Std.md Day06.md >day06.c; gcc -g -Wall day06.c -o day06; ./day06
```
I run the bash file [`runOnSave.sh`](runOnSave.sh) with `06` as the argument,
which everytime when I save this file, runs the above command and shows the
result or the first compile errors, if there are any.

The C file that is compiled is [day06.c](day06.c).



