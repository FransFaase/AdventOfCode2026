# Day 9 of Advent of Code 2026

The code below makes use of [a standard library](Std.md), which
also contains the `main` function that reads the input in the global variable `d`
where `n` contains the number of lines and `m` the length of the longest line,
and than calls the function `solve1` and `solve2`.

At 6:07, I finished reading the puzzle description in which there are many
little details. I wonder whether I should start with the sample inputs. Yes,
lets do that.

```c
bool use_sample = TRUE;
void solve1()
{
    for (bool more = TRUE; more;)
    {
        more = FALSE;
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < m; j++)
                printf("%c", d[i][j]);
            printf("\n");
        }
        printf("\n");

        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                if (d[i][j] == '.')
                {
                    bool above  = i == 0   || d[i-1][j] == 'L' || d[i-1][j] == 'J' || d[i-1][j] == '#';
                    bool right  = j == m-1 || d[i][j+1] == 'F' || d[i][j+1] == 'L' || d[i][j+1] == '#';
                    bool bellow = i == m-1 || d[i+1][j] == '7' || d[i+1][j] == 'F' || d[i+1][j] == '#';
                    bool left   = j == 0   || d[i][j-1] == 'J' || d[i][j-1] == '7' || d[i][j-1] == '#';
                         if ( above && !right && !bellow  &&  left) { d[i][j] = 'F'; more = TRUE; }
                    else if ( above &&  right && !bellow  && !left) { d[i][j] = '7'; more = TRUE; }
                    else if (!above &&  right &&  bellow  && !left) { d[i][j] = 'J'; more = TRUE; }
                    else if (!above && !right &&  bellow  &&  left) { d[i][j] = 'L'; more = TRUE; }
                }
    }
}
```

At 6:25, that look okay, except that I forgot about the `-` and `|`.

```c
void solve1()
{
    for (bool more = TRUE; more;)
    {
        more = FALSE;
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < m; j++)
                printf("%c", d[i][j]);
            printf("\n");
        }
        printf("\n");

        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                if (d[i][j] == '.')
                {
                    bool above  = i == 0   || d[i-1][j] == 'L' || d[i-1][j] == 'J' || d[i-1][j] == '-' || d[i-1][j] == '#';
                    bool right  = j == m-1 || d[i][j+1] == 'F' || d[i][j+1] == 'L' || d[i][j+1] == '|' || d[i][j+1] == '#';
                    bool bellow = i == m-1 || d[i+1][j] == '7' || d[i+1][j] == 'F' || d[i+1][j] == '-' || d[i+1][j] == '#';
                    bool left   = j == 0   || d[i][j-1] == 'J' || d[i][j-1] == '7' || d[i][j-1] == '|' || d[i][j-1] == '#';
                         if ( above && !right && !bellow  &&  left) { d[i][j] = 'F'; more = TRUE; }
                    else if ( above &&  right && !bellow  && !left) { d[i][j] = '7'; more = TRUE; }
                    else if (!above &&  right &&  bellow  && !left) { d[i][j] = 'J'; more = TRUE; }
                    else if (!above && !right &&  bellow  &&  left) { d[i][j] = 'L'; more = TRUE; }
                    else if (!right && !left && (above || bellow)) { d[i][j] = '-'; more = TRUE; }
                    else if (!above && !bellow && (right || left)) { d[i][j] = '|'; more = TRUE; }
                }
    }
}
```

At 6:33, that returns:
```
F-7#F7
L-.--|
F-..F|
L-.7||
F-.-||
L-J#LJ

```
The rules for `-` and `|` are a little different. There should be a connection, not just a block.

```c
void solve1()
{
    for (bool more = TRUE; more;)
    {
        more = FALSE;
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < m; j++)
                printf("%c", d[i][j]);
            printf("\n");
        }
        printf("\n");

        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                if (d[i][j] == '.')
                {
                    bool above  = i == 0   || d[i-1][j] == 'L' || d[i-1][j] == 'J' || d[i-1][j] == '-' || d[i-1][j] == '#';
                    bool right  = j == m-1 || d[i][j+1] == 'F' || d[i][j+1] == 'L' || d[i][j+1] == '|' || d[i][j+1] == '#';
                    bool bellow = i == m-1 || d[i+1][j] == '7' || d[i+1][j] == 'F' || d[i+1][j] == '-' || d[i+1][j] == '#';
                    bool left   = j == 0   || d[i][j-1] == 'J' || d[i][j-1] == '7' || d[i][j-1] == '|' || d[i][j-1] == '#';
                         if ( above && !right && !bellow  &&  left) { d[i][j] = 'F'; more = TRUE; }
                    else if ( above &&  right && !bellow  && !left) { d[i][j] = '7'; more = TRUE; }
                    else if (!above &&  right &&  bellow  && !left) { d[i][j] = 'J'; more = TRUE; }
                    else if (!above && !right &&  bellow  &&  left) { d[i][j] = 'L'; more = TRUE; }
                    else if (   j > 0 && j < m-1 
                             && (d[i][j-1] == '-' || d[i][j-1] == 'L' || d[i][j-1] == 'F')
                             && (d[i][j+1] == '-' || d[i][j+1] == '7' || d[i][j+1] == 'J')) { d[i][j] = '-'; more = TRUE; }
                    else if (   i > 0 && i < n-1 
                             && (d[i-1][j] == '|' || d[i-1][j] == 'F' || d[i-1][j] == '7')
                             && (d[i+1][j] == '|' || d[i+1][j] == 'L' || d[i+1][j] == 'J')) { d[i][j] = '|'; more = TRUE; }
                }
    }
}
```

At 6:42, that returns the correct result. Now lets add the price calculation.

```c
void solve1()
{
    ...
    
    num_t cost = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
        {
            num_t factor = 1 + i + j * 1000;
            switch(d[i][j])
            {
                case '|': cost += factor *  2; break;
                case '-': cost += factor *  3; break;
                case 'F': cost += factor *  5; break;
                case '7': cost += factor *  7; break;
                case 'L': cost += factor * 11; break;
                case 'J': cost += factor * 13; break;
            }
        }
    printf("%lld\n", cost);
}
```

At 6:56, I see that it is not working correctly for the larger example and
that I have to rewrite my whole logic.

```c
void solve1()
{
    for (bool more = TRUE; more;)
    {
        more = FALSE;
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < m; j++)
                printf("%c", d[i][j]);
            printf("\n");
        }
        printf("\n");

        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                if (d[i][j] == '.')
                {
                    char t;
                    t = i == 0   ? '#' : d[i-1][j]; char a = t == 'L' || t == 'J' || t == '-' || t == '#' ? '#' : t == '7' || t == 'F' || t == '|' ? '|' : '.';  
                    t = j == m-1 ? '#' : d[i][j+1]; char r = t == 'F' || t == 'L' || t == '|' || t == '#' ? '#' : t == 'J' || t == '7' || t == '-' ? '-' : '.';  
                    t = i == n-1 ? '#' : d[i+1][j]; char b = t == '7' || t == 'F' || t == '-' || t == '#' ? '#' : t == 'L' || t == 'J' || t == '|' ? '|' : '.';  
                    t = j == 0   ? '#' : d[i][j-1]; char l = t == 'J' || t == '7' || t == '|' || t == '#' ? '#' : t == 'F' || t == 'L' || t == '-' ? '-' : '.';  
                         if ( a == '#' && r != '#' && b != '#' && l == '#') { d[i][j] = 'F'; more = TRUE; }
                    else if ( a == '#' && r == '#' && b != '#' && l != '#') { d[i][j] = '7'; more = TRUE; }
                    else if ( a != '#' && r == '#' && b == '#' && l != '#') { d[i][j] = 'J'; more = TRUE; }
                    else if ( a != '#' && r != '#' && b == '#' && l == '#') { d[i][j] = 'L'; more = TRUE; }
                    else if ( a == '#' && r != '#' && b == '#' && l != '#') { d[i][j] = '-'; more = TRUE; }
                    else if ( a != '#' && r == '#' && b != '#' && l == '#') { d[i][j] = '|'; more = TRUE; }

                    else if ( b == '|' && r == '-') { d[i][j] = 'F'; more = TRUE; }
                    else if ( l == '-' && b == '|') { d[i][j] = '7'; more = TRUE; }
                    else if ( a == '|' && l == '-') { d[i][j] = 'J'; more = TRUE; }
                    else if ( r == '-' && a == '|') { d[i][j] = 'L'; more = TRUE; }
                    else if ( r == '-' && l == '-') { d[i][j] = '-'; more = TRUE; }
                    else if ( a == '|' && b == '|') { d[i][j] = '|'; more = TRUE; }
                }
    }
    num_t cost = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
        {
            num_t factor = 1 + i + j * 1000;
            switch(d[i][j])
            {
                case '|': cost += factor *  2; break;
                case '-': cost += factor *  3; break;
                case 'F': cost += factor *  5; break;
                case '7': cost += factor *  7; break;
                case 'L': cost += factor * 11; break;
                case 'J': cost += factor * 13; break;
            }
        }
    printf("%lld\n", cost);
}
```

At 7:27, that gives the right answer for the last sample.

```c
bool use_sample = FALSE;
```
At 7:27:57, I submitted the correct answer with the above
code.


### Second part of the puzzle.

This is actually a very interesting logic puzzle to solve by hand.
Maybe this can be solved by calculating what are all possible tiles
in each location and then eliminate short cycles? Maybe a line by
line algorith can work? Let try that.

```

typedef struct state_s state_t, *state_p;
struct state_s
{
    int v[140];
    char t[140];
    state_p *next;
    state_p *below;
};

state_p cur_states = NULL;
int nr_state = 0;
void add_state(char *v, char *t, state_p *below)
{
    state_p state = (state_p)malloc(sizeof(state_t));
    for (int j = 0; j < m; j++)
    {
        state->v[j] = v[j];
        state->t[j] = t[j];
    }
    state->below = below;
    state->next = cur_states;
    cur_states = state;
    nr_state++;
}

void find(char *v, char *t, int i, int j, int vl, state_p below)
{
    if (j == m-1)
    {
        add_state(v, t, below);
        return;
    }
    //if (d[i][j] == '7' && below->v[j]     
    //char a = i == 0 || d[i-1][j] == '#';
}

void solve2()
{
    int v[140];
    char t[140];
    for (int j = 0; j < m; j++)
    {
        v[j] = 0;
        t[j] = '#';
    }
    add_state(v. t, NULL);

    for (int i = n-1; i > 0; i--)
    {
        state_p below_states = cur_states;
        cur_state = NULL;
        
        for (state_p *below_state = below_states; below_state != NULL; below_state = below_state->next)
            find(v, t, i, 0, 0, below);
        printf("%d\n", nr_states);
    }
}

```

At 8:23, maybe go for a purely recursive algorithm? Lets first see if there is no
problem with the recursion depth.

```c

void find(int i, int j, int depth)
{
    for (;;)
    {
        if (d[i][j] == '.')
        {
            printf(" %d,%d:%d", i, j, depth);
            if (++j == m)
            {
                j = 0;
                if (++i == n)
                    return;
            }
            find (i, j, depth+1);
            return;
        }
        if (++j == m)
        {
            j = 0;
            if (++i == n)
                return;
        }
    }
}            

void solve2()
{
    find(0, 0, 0);
}
```

The depth is 1871. That seems to be okay.

```c
void find(int i, int j)
{
    if (++j == m)
    {
        j = 0;
        if (++i == n)
        {
            printf("Okay\n");
            return;
        }
    }
    find (i, j);
}            

void solve2()
{
    find(0, 0);
}
```

Can also all positions with recursion depth.

```c
int v[141][140];
int matched[140*140];
int next = 0;

int resolve(int i)
{
    while (matched[i] != i)
        i = matched[i];
    return i;
} 

void calculate()
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j + 1 < m; j++)
        {
            char l = d[i][j] == '-' || d[i][j] == 'L' || d[i][j] == 'F' ? '-' : '#';
            char r = d[i][j+1] == '-' || d[i][j+1] == '7' || d[i][j+1] == 'J' ? '-' : '#';
            if (l != r)
                printf("\n%d,%d: %c %c", i, j, l, r);
        }
    for (int i = 0; i + 1< n; i++)
        for (int j = 0; j + 1 < m; j++)
        {
            char a = d[i][j] == '|' || d[i][j] == 'F' || d[i][j] == '7' ? '|' : '#';
            char b = d[i+1][j] == '|' || d[i+1][j] == 'J' || d[i+1][j] == 'L' ? '|' : '#';
            if (a != b)
                printf("\n%d,%d: %c %c", i, j, a, b);
        }
    printf("\n");
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
            printf("%c", d[i][j]);
        printf("\n");
    }
    num_t cost = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
        {
            num_t factor = 1 + i + j * 1000;
            switch(d[i][j])
            {
                case '|': cost += factor *  2; break;
                case '-': cost += factor *  3; break;
                case 'F': cost += factor *  5; break;
                case '7': cost += factor *  7; break;
                case 'L': cost += factor * 11; break;
                case 'J': cost += factor * 13; break;
            }
        }
    printf("%lld\n", cost);
}

void find(int i, int j, int vl)
{
    if (++j == m)
    {
        j = 0;
        vl = -1;
        if (++i == n)
        {
            calculate();
            return;
        }
    }
    printf(" %d,%d:%c", i, j, d[i][j]);

    char t;
    t = i == 0   ? '#' : d[i-1][j]; char a = t == 'L' || t == 'J' || t == '-' || t == '#' ? '#' : t == '7' || t == 'F' || t == '|' ? '|' : '.';
    t = j == 0   ? '#' : d[i][j-1]; char l = t == 'J' || t == '7' || t == '|' || t == '#' ? '#' : t == 'F' || t == 'L' || t == '-' ? '-' : '.';
    if (   a == '.' || (a == '#') != (v[i][j] == -1)
        || l == '.' || (l == '#') != (vl == -1))
    {
        printf("\nERROR %d,%d %c %c %d %d\n", i, j, a, l, v[i][j], vl);
        printf("\n");
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < m; j++)
                printf("%c", d[i][j]);
            printf("\n");
        }
    }
    if (d[i][j] == '#')
    {
        v[i+1][j] = -1;
        find(i, j, -1);
        return;
    }
    if (d[i][j] == 'F')
    {
        matched[next] = next;
        v[i+1][j] = next;
        vl = next;
        next++;
        find(i, j, vl);
        next--;
        return;
    }
    if (d[i][j] == '7')
    {
        v[i+1][j] = vl;
        find(i, j, -1);
        return;
    }
    if (d[i][j] == '-')
    {
        v[i+1][j] = -1;
        find(i, j, vl);
        return;
    }
    if (d[i][j] == '|')
    {
        v[i+1][j] = v[i][j];
        find(i, j, -1);
        return;
    }
    if (d[i][j] == 'L')
    {
        v[i+1][j] = -1;
        find (i, j, v[i][j]);
        return;
    }
    if (d[i][j] == 'J')
    {
        v[i+1][j] = -1;
        int rvl = resolve(vl);
        int rva = resolve(v[i][j]);
        printf("(%d,%d)", rvl, rva);
        if (rvl < rva)
        {
            matched[rva] = rvl;
            find(i, j, -1);
            matched[rva] = rva;
        }
        else if (rva < rvl)
        {
            matched[rvl] = rva;
            find(i, j, -1);
            matched[rvl] = rvl;
        }
        else
            printf("Block %d,%d\n", i, j);
        return;
    }
    
    // d[i][j] == '.'
    t = j == m-1 ? '#' : d[i][j+1]; char r = t == 'F' || t == 'L' || t == '|' || t == '#' ? '#' : t == 'J' || t == '7' || t == '-' ? '-' : '.';
    t = i == n-1 ? '#' : d[i+1][j]; char b = t == '7' || t == 'F' || t == '-' || t == '#' ? '#' : t == 'L' || t == 'J' || t == '|' ? '|' : '.';
    printf("%c%c %d,%d", r, b, vl, v[i][j]);
    if (vl == -1)
    {
        if (v[i][j] == -1)
        {
            d[i][j] = 'F';
            matched[next] = next;
            v[i+1][j] = next;
            vl = next;
            next++;
            find(i, j, vl);
            next--;
        }
        else // v[i][j] != -1
        {
            if (b != '#' && r != '-')
            {
                d[i][j] = '|';
                v[i+1][j] = v[i][j];
                find(i, j, -1);
            }
            if (b != '|' && r != '#')
            {
                d[i][j] = 'L';
                v[i+1][j] = -1;
                find(i, j, v[i][j]);
            }
        }
    }
    else // vl != -1
    {
        if (v[i][j] == -1)
        {
            if (b != '#' && r != '-')
            {
                d[i][j] = '7';
                v[i+1][j] = vl;
                find(i, j, -1);
            }
            if (b != '|' && r != '#')
            {
                d[i][j] = '-';
                v[i+1][j] = -1;
                find(i, j, vl);
            }
        }
        else // v[i][j] != -1
        {
            d[i][j] = 'J';
            v[i+1][j] = -1;
            int rvl = resolve(vl);
            int rva = resolve(v[i][j]);
            if (rvl < rva)
            {
                matched[rva] = rvl;
                find(i, j, -1);
                matched[rva] = rva;
            }
            else if (rva < rvl)
            {
                matched[rvl] = rva;
                find(i, j, -1);
                matched[rvl] = rvl;
            }
            else
                printf("Block %d,%d\n", i, j);
        }
    }
    d[i][j] = '.';
}            

void solve2()
{
    printf("---\n");
    for (int j = 0; j < m; j++)
        v[0][j] = -1;
    find(-1, m-1, -1);
}

bool use_sample = TRUE;
```

At 11:22, I am going to stop for the moment.

At 17:36, having another look at the code. (Although I got a glimps
of an animation where a solution was constructed by starting at one
point follow the line and try all alternatives, I decide to continue
with the above solution first.)

```c
void find(int i, int j, int vl)
{
    if (++j == m)
    {
        j = 0;
        vl = -1;
        if (++i == n)
        {
            calculate();
            return;
        }
    }
    printf(" %d,%d:%c", i, j, d[i][j]);

    if (i == n-1 && j == m-1)
    {
        calculate();
        exit(1);
        return;
    }

    char t;
    t = i == 0   ? '#' : d[i-1][j]; char a = t == 'L' || t == 'J' || t == '-' || t == '#' ? '#' : t == '7' || t == 'F' || t == '|' ? '|' : '.';
    t = j == 0   ? '#' : d[i][j-1]; char l = t == 'J' || t == '7' || t == '|' || t == '#' ? '#' : t == 'F' || t == 'L' || t == '-' ? '-' : '.';
    if (   a == '.' || (a == '#') != (v[i][j] == -1)
        || l == '.' || (l == '#') != (vl == -1))
    {
        printf("\nERROR %d,%d %c %c %d %d\n", i, j, a, l, v[i][j], vl);
        printf("\n");
        for (int i2 = 0; i2 < n; i2++)
        {
            for (int j2 = 0; j2 < m; j2++)
            {
                printf("%c", d[i2][j2]);
                if (i == i2 && j == j2)
                    printf("*");
            }
            printf("\n");
        }
        exit(1);
    }  

    if (d[i][j] == '#')
    {
        v[i+1][j] = -1;
        find(i, j, -1);
        return;
    }
    if (d[i][j] == 'F')
    {
        matched[next] = next;
        v[i+1][j] = next;
        vl = next;
        next++;
        find(i, j, vl);
        next--;
        return;
    }
    if (d[i][j] == '7')
    {
        v[i+1][j] = vl;
        find(i, j, -1);
        return;
    }
    if (d[i][j] == '-')
    {
        printf("{E%d}", vl);
        v[i+1][j] = -1;
        find(i, j, vl);
        return;
    }
    if (d[i][j] == '|')
    {
        v[i+1][j] = v[i][j];
        find(i, j, -1);
        return;
    }
    if (d[i][j] == 'L')
    {
        v[i+1][j] = -1;
        find (i, j, v[i][j]);
        return;
    }
    if (d[i][j] == 'J')
    {
        v[i+1][j] = -1;
        int rvl = resolve(vl);
        int rva = resolve(v[i][j]);
        printf("(%d,%d)", rvl, rva);
        if (rvl < rva)
        {
            matched[rva] = rvl;
            find(i, j, -1);
            matched[rva] = rva;
        }
        else if (rva < rvl)
        {
            matched[rvl] = rva;
            find(i, j, -1);
            matched[rvl] = rvl;
        }
        else
        {
            printf("Block %d,%d\n", i, j);
            //calculate();
        }
        return;
    }
    
    // d[i][j] == '.'
    t = j == m-1 ? '#' : d[i][j+1]; char r = t == 'F' || t == 'L' || t == '|' || t == '#' ? '#' : t == 'J' || t == '7' || t == '-' ? '-' : '.';
    t = i == n-1 ? '#' : d[i+1][j]; char b = t == '7' || t == 'F' || t == '-' || t == '#' ? '#' : t == 'L' || t == 'J' || t == '|' ? '|' : '.';
    printf("%c%c %d,%d", r, b, vl, v[i][j]);
    if (vl == -1)
    {
        if (v[i][j] == -1)
        {
            if (r != '#' && b != '#')
            {
                d[i][j] = 'F';
                matched[next] = next;
                v[i+1][j] = next;
                vl = next;
                next++;
                find(i, j, vl);
                next--;
            }
        }
        else // v[i][j] != -1
        {
            if (b != '#' && r != '-')
            {
                d[i][j] = '|';
                v[i+1][j] = v[i][j];
                find(i, j, -1);
            }
            if (b != '|' && r != '#')
            {
                d[i][j] = 'L';
                v[i+1][j] = -1;
                find(i, j, v[i][j]);
            }
        }
    }
    else // vl != -1
    {
        if (v[i][j] == -1)
        {
            if (b != '#' && r != '-')
            {
                d[i][j] = '7';
                v[i+1][j] = vl;
                find(i, j, -1);
            }
            if (b != '|' && r != '#')
            {
                printf("{%d}", vl);
                d[i][j] = '-';
                v[i+1][j] = -1;
                find(i, j, vl);
            }
        }
        else // v[i][j] != -1
        {
            if (r != '-' && b != '|')
            {
                d[i][j] = 'J';
                v[i+1][j] = -1;
                int rvl = resolve(vl);
                int rva = resolve(v[i][j]);
                if (rvl < rva)
                {
                    matched[rva] = rvl;
                    find(i, j, -1);
                    matched[rva] = rva;
                }
                else if (rva < rvl)
                {
                    matched[rvl] = rva;
                    find(i, j, -1);
                    matched[rvl] = rvl;
                }
                else
                    printf("Block %d,%d\n", i, j);
            }
        }
    }
    d[i][j] = '.';
}            

```

At 18:28, that seems to work for the larger example.

```c
bool use_sample = FALSE;

void find(int i, int j, int vl)
{
    if (++j == m)
    {
        j = 0;
        vl = -1;
        if (++i == n)
        {
            calculate();
            return;
        }
    }
    //printf(" %d,%d:%c", i, j, d[i][j]);

    if (i == n-1 && j == m-1)
    {
        calculate();
        exit(1);
        return;
    }

    char t;
    t = i == 0   ? '#' : d[i-1][j]; char a = t == 'L' || t == 'J' || t == '-' || t == '#' ? '#' : t == '7' || t == 'F' || t == '|' ? '|' : '.';
    t = j == 0   ? '#' : d[i][j-1]; char l = t == 'J' || t == '7' || t == '|' || t == '#' ? '#' : t == 'F' || t == 'L' || t == '-' ? '-' : '.';
    if (   a == '.' || (a == '#') != (v[i][j] == -1)
        || l == '.' || (l == '#') != (vl == -1))
    {
        printf("\nERROR %d,%d %c %c %d %d\n", i, j, a, l, v[i][j], vl);
        printf("\n");
        for (int i2 = 0; i2 < n; i2++)
        {
            for (int j2 = 0; j2 < m; j2++)
            {
                printf("%c", d[i2][j2]);
                if (i == i2 && j == j2)
                    printf("*");
            }
            printf("\n");
        }
        exit(1);
    }  

    if (d[i][j] == '#')
    {
        v[i+1][j] = -1;
        find(i, j, -1);
        return;
    }
    if (d[i][j] == 'F')
    {
        matched[next] = next;
        v[i+1][j] = next;
        vl = next;
        next++;
        find(i, j, vl);
        next--;
        return;
    }
    if (d[i][j] == '7')
    {
        v[i+1][j] = vl;
        find(i, j, -1);
        return;
    }
    if (d[i][j] == '-')
    {
        //printf("{E%d}", vl);
        v[i+1][j] = -1;
        find(i, j, vl);
        return;
    }
    if (d[i][j] == '|')
    {
        v[i+1][j] = v[i][j];
        find(i, j, -1);
        return;
    }
    if (d[i][j] == 'L')
    {
        v[i+1][j] = -1;
        find (i, j, v[i][j]);
        return;
    }
    if (d[i][j] == 'J')
    {
        v[i+1][j] = -1;
        int rvl = resolve(vl);
        int rva = resolve(v[i][j]);
        //printf("(%d,%d)", rvl, rva);
        if (rvl < rva)
        {
            matched[rva] = rvl;
            find(i, j, -1);
            matched[rva] = rva;
        }
        else if (rva < rvl)
        {
            matched[rvl] = rva;
            find(i, j, -1);
            matched[rvl] = rvl;
        }
        else
        {
            //printf("Block %d,%d\n", i, j);
            //calculate();
        }
        return;
    }
    
    // d[i][j] == '.'
    t = j == m-1 ? '#' : d[i][j+1]; char r = t == 'F' || t == 'L' || t == '|' || t == '#' ? '#' : t == 'J' || t == '7' || t == '-' ? '-' : '.';
    t = i == n-1 ? '#' : d[i+1][j]; char b = t == '7' || t == 'F' || t == '-' || t == '#' ? '#' : t == 'L' || t == 'J' || t == '|' ? '|' : '.';
    //printf("%c%c %d,%d", r, b, vl, v[i][j]);
    if (vl == -1)
    {
        if (v[i][j] == -1)
        {
            if (r != '#' && b != '#')
            {
                d[i][j] = 'F';
                matched[next] = next;
                v[i+1][j] = next;
                vl = next;
                next++;
                find(i, j, vl);
                next--;
            }
        }
        else // v[i][j] != -1
        {
            if (b != '#' && r != '-')
            {
                d[i][j] = '|';
                v[i+1][j] = v[i][j];
                find(i, j, -1);
            }
            if (b != '|' && r != '#')
            {
                d[i][j] = 'L';
                v[i+1][j] = -1;
                find(i, j, v[i][j]);
            }
        }
    }
    else // vl != -1
    {
        if (v[i][j] == -1)
        {
            if (b != '#' && r != '-')
            {
                d[i][j] = '7';
                v[i+1][j] = vl;
                find(i, j, -1);
            }
            if (b != '|' && r != '#')
            {
                //printf("{%d}", vl);
                d[i][j] = '-';
                v[i+1][j] = -1;
                find(i, j, vl);
            }
        }
        else // v[i][j] != -1
        {
            if (r != '-' && b != '|')
            {
                d[i][j] = 'J';
                v[i+1][j] = -1;
                int rvl = resolve(vl);
                int rva = resolve(v[i][j]);
                if (rvl < rva)
                {
                    matched[rva] = rvl;
                    find(i, j, -1);
                    matched[rva] = rva;
                }
                else if (rva < rvl)
                {
                    matched[rvl] = rva;
                    find(i, j, -1);
                    matched[rvl] = rvl;
                }
                //else
                //    printf("Block %d,%d\n", i, j);
            }
        }
    }
    d[i][j] = '.';
}            

```

At 18:32:37, I submitted the correct answer with the above
code after I had removed all the debug print statements. I might clean
up the code a bit later.

### After: December 25, 2026

I have been thinking about this non-recursive approach for some time and I would like
to see how far it gets.

```c
void solve2()
{
    for (bool more = TRUE; more;)
    {
        more = FALSE;

        printf("\n");        
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < m; j++)
                printf("%c", d[i][j]);
            printf("\n");
        }
    }
}
```

I just realized, it is a bit more work than I had expected, because in my mind
I had this idea that I already had information about all the segments and how
they are connected through the double array `v`. So, lets give it a try.

```c

#define WALL 0
#define UNDEFINED -1

int v_above(int i, int j)
{
    if (i <= 0)
        return WALL;
    char c = d[i-1][j];
    if (c == '.')
        return UNDEFINED;
    if (c == '-' || c == 'J' || c == 'L' || c == '#')
        return WALL;
    return get_v(i-1, j);
}

int v_below(int i, int j)
{
    if (i+1 >= n)
        return WALL;
    char c = d[i+1][j];
    if (c == '.')
        return UNDEFINED;
    if (c == '-' || c == 'F' || c == '7' || c == '#')
        return WALL;
    return get_v(i+1, j);
}

int v_left(int i, int j)
{
    if (j <= 0)
        return WALL;
    char c = d[i][j-1];
    if (c == '.')
        return UNDEFINED;
    if (c == '|' || c == 'J' || c == '7' || c == '#')
        return WALL;
    return get_v(i, j-1);
}

int v_right(int i, int j)
{
    if (j+1 >= m)
        return WALL;
    char c = d[i][j+1];
    if (c == '.')
        return UNDEFINED;
    if (c == '|' || c == 'F' || c == 'L' || c == '#')
        return WALL;
    return get_v(i, j+1);
}

int get_v(int i, int j)
{
    int value = v[i][j];
    if (value == UNDEFINED || value == WALL)
        return value;
    while (matched[value] != value)
        value = matched[value];
    v[i][j] = value;
    return value;
} 

void init_v(void)
{
    for (int i = 0; i < 140*140; i++)
        matched[i] = i;
    int next_comp = 1;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (d[i][j] == '.')
                v[i][j] = UNDEFINED;
            else if (d[i][j] == '#')
                v[i][j] = WALL;
            else if (d[i][j] == 'F')
                v[i][j] = next_comp++;
            else if (d[i][j] == '|' || d[i][j] == 'L')
            {
                int above = v_above(i, j);
                v[i][j] = above == UNDEFINED ? next_comp++ : above;
            }
            else if (d[i][j] == '-' || d[i][j] == '7')
            {
                int left = v_left(i, j);
                v[i][j] = left == UNDEFINED ? next_comp++ : left;
            }
            else // d[i][j] == 'J'
            {
                int left = v_left(i, j);
                int above = v_above(i, j);
                if (left == UNDEFINED)
                    v[i][j] = above == UNDEFINED ? next_comp++ : above;
                else if (above == UNDEFINED)
                    v[i][j] = left;                
                else if (above < left)
                {
                    matched[left] = above;
                    v[i][j] = above;
                }
                else
                {
                    matched[above] = left;
                    v[i][j] = left;
                }
            }
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            v[i][j] = get_v(i, j);
            if (v[i][j] == UNDEFINED)
                printf(".");
            else if (v[i][j] == WALL)
                printf("#");
            else
                printf("%c", 'a' + v[i][j] % 26);
        }
        printf("\n");
    }
}

void solve2(void)
{
    init_v();
}
```

### December 26, 2026

```c
int next_comp = 1;

int connect(int a, int b)
{
    if (a == UNDEFINED)
        return b == UNDEFINED ? next_comp++ : b;
    if (b == UNDEFINED)
        return a;                
    if (a > b)
    {
        matched[a] = b;
        return b;
    }
    matched[b] = a;
    return a;
}

void place(int i, int j, char t)
{
    if (d[i][j] == '.')
        d[i][j] = t;
    switch(t)
    {
        case 'F': v[i][j] = connect(v_right(i, j), v_below(i, j)); break;
        case '7': v[i][j] = connect(v_below(i, j),  v_left(i, j)); break;
        case 'J': v[i][j] = connect(v_above(i, j),  v_left(i, j)); break;
        case 'L': v[i][j] = connect(v_above(i, j), v_right(i, j)); break;
        case '|': v[i][j] = connect(v_above(i, j), v_below(i, j)); break;
        case '-': v[i][j] = connect(v_right(i, j),  v_left(i, j)); break;
    }
}

void init_v(void)
{
    for (int i = 0; i < 140*140; i++)
        matched[i] = i;

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            v[i][j] = UNDEFINED;
            
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (d[i][j] == '.')
                v[i][j] = UNDEFINED;
            else if (d[i][j] == '#')
                v[i][j] = WALL;
            else
                place(i, j, d[i][j]);

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            v[i][j] = get_v(i, j);
            if (v[i][j] == UNDEFINED)
                printf(".");
            else if (v[i][j] == WALL)
                printf("#");
            else
                printf("%c", 'a' + v[i][j] % 26);
        }
        printf("\n");
    }
}

void solve2(void)
{
    init_v();
    
    for (bool more = TRUE; more;)
    {
        more = FALSE;
        
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                if (d[i][j] == '.')
                {
                    int a = v_above(i, j);
                    int r = v_right(i, j);
                    int b = v_below(i, j);
                    int l = v_left(i, j);
                    char t = '.';
                         if ((a == WALL && l == WALL) || (r > WALL && b > WALL)) t = 'F';
                    else if ((a == WALL && r == WALL) || (b > WALL && l > WALL)) t = '7';
                    else if ((r == WALL && b == WALL) || (a > WALL && l > WALL)) t = 'J';
                    else if ((b == WALL && l == WALL) || (a > WALL && r > WALL)) t = 'L';
                    else if ((a == WALL && b == WALL) || (r > WALL && l > WALL)) t = '-';
                    else if ((r == WALL && l == WALL) || (a > WALL && b > WALL)) t = '|';
                    else if (a == WALL || r == WALL || b == WALL || l == WALL)
                    {
                        int con1 = 0;
                        int defined_value = 0;
                        int nr_defined = 0;
                        int undefined[3];
                        int nr_undefined = 0;
                        for (int d = 0; d < 4; d++)
                        {
                            int value = d == 0 ? a : d == 1 ? r : d == 2 ? b : l;
                            if (value == UNDEFINED)
                                undefined[nr_undefined++] = d;
                            else if (value != WALL)
                            {
                                nr_defined++;
                                con1 = d;
                                defined_value = value;
                            }
                        }
                        if (nr_defined == 1 && nr_undefined == 2)
                        {
                            for (int k = 0; k < 2; k++)
                            {
                                int d = undefined[k];
                                int i2 = i + (d == 0 ? -1 : d == 2 ? 1 : 0);
                                int j2 = j + (d == 1 ? 1 : d == 3 ? -1 : 0);
                                if (   v_above(i2, j2) == defined_value
                                    || v_right(i2, j2) == defined_value
                                    || v_below(i2, j2) == defined_value
                                    || v_left(i2, j2) == defined_value)
                                {
                                    int con2 = undefined[1 - k];
                                    if (con2 < con1) { int h = con2; con2 = con1; con1 = h; }
                                    t =    con1 == 0 ? (con2 == 1 ? 'L' : con2 == 2 ? '|' : 'J')
                                         : con1 == 1 ? (con2 == 2 ? 'F' : '-')
                                         : '7';
                                    break;
                                }
                            }
                        }
                    }
                    if (t != '.')
                    {
                        printf("%d,%d=%c ", i, j, t);
                        more = TRUE;
                        place(i, j, t);
                    } 
                }
        printf("\npass\n");
    }

    printf("\n\n");
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
            if (d[i][j] == '.')
                printf(" ");
            else
                printf("%c", d[i][j]);
        printf("\n");
    }
    printf("\n\n");
    num_t cost = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
        {
            num_t factor = 1 + i + j * 1000;
            switch(d[i][j])
            {
                case '|': cost += factor *  2; break;
                case '-': cost += factor *  3; break;
                case 'F': cost += factor *  5; break;
                case '7': cost += factor *  7; break;
                case 'L': cost += factor * 11; break;
                case 'J': cost += factor * 13; break;
            }
        }
    printf("%lld\n", cost);
}
```

### Executing this page

The command to process this markdown file, is:
```
../IParse/software/MarkDownC Std.md Day09.md >day09.c; gcc -g -Wall day09.c -o day09; ./day09
```
I run the bash file [`runOnSave.sh`](runOnSave.sh) with `09` as the argument,
which everytime when I save this file, runs the above command and shows the
result or the first compile errors, if there are any.

The C file that is compiled is [day09.c](day09.c).



