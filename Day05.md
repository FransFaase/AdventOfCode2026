# Day $ of Advent of Code 2026

The code below makes use of [a standard library](Std.md), which
also contains the `main` function that reads the input in the global variable `d`
where `n` contains the number of lines and `m` the length of the longest line,
and than calls the function `solve1` and `solve2`.

```c

char *com[20];
int nr_com = 0;

void pre()
{
    char *s = d[0];
    for (;;)
    {
        if (*s != '[')
            break;
        s++;
        com[nr_com++] = s;
        while (*s != '\0' && *s != ']')
            s++;
        *s = '\0';
        s++;
        if (*s != ' ')
            break;
        s++;
    }
}

void solve1()
{
    for (int i = 0; i < nr_com; i++)
        printf("%d '%s'\n", i, com[i]);
}
```

At 6:12, prints: <TT>line 18:  6401 Segmentation fault</TT>.

```c

void pre() {}

void solve1()
{
    char *s = d[0];
    for (;;)
    {
        if (*s != '[')
            break;
        s++;
        com[nr_com++] = s;
        while (*s != '\0' && *s != ']')
            s++;
        *s = '\0';
        s++;
        if (*s != ' ')
            break;
        s++;
    }

    for (int i = 0; i < nr_com; i++)
        printf("%d '%s'\n", i, com[i]);
}
```

At 6:15, that works beter. (I had forgotten that the function <TT>pre</TT>
is read before the input file is read.)

```c

void pre() {}

void solve1()
{
    char *s = d[0];
    for (;;)
    {
        if (*s != '[')
            break;
        s++;
        com[nr_com++] = s;
        while (*s != '\0' && *s != ']')
            s++;
        *s = '\0';
        s++;
        if (*s != ' ')
            break;
        s++;
    }
    
    find(0, 0);
}

void find(int i, int v)
{
    if (i == 3)
    {
        printf("%d\n", v);
        return;
    }
    i++;
    
    for (int j = 0; j < nr_com; j++)
    {
        char *c = com[j];
        if ('0' <= *c && *c <= '9' && c[1] == '\0')
            find(i, v * 10 + *c - '0');
        else if (*c == '*')
            find(i, v * (*c - '0'));
        else if (*c == '/')
            find(i, v / (*c - '0'));
        else if ('0' <= *c && *c <= '9' && c[1] == '-' && c[2] == '>' && '0' <= c[3] && c[3] <= '9')
        {
            char buffer[20];
            printf("%d", v);
            int nv = 0;
            for (char *s = buffer; *s != '0'; s++)
                nv = 10 * nv + (*s == *c ? c[3] : *s) - '0';
            find(i, nv);
        }
        else if (strcmp(c, "oct") == 0)
        {
            char buffer[20];
            printf("%o", v);
            int nv = 0;
            for (char *s = buffer; *s != '0'; s++)
                nv = 10 * nv + *s - '0';
            find(i, nv);
        }
        else if (strcmp(c, "bksp") == 0)
            find(i, v / 10);
    }
}

```
At 6:29 and fixing some syntax errors, it returns a lot of numbers including large negative numbers,
which looks incorrect.

```c
void solve1()
{
    char *s = d[0];
    for (;;)
    {
        if (*s != '[')
            break;
        s++;
        com[nr_com++] = s;
        while (*s != '\0' && *s != ']')
            s++;
        *s = '\0';
        s++;
        if (*s != ' ')
            break;
        s++;
    }
    
    find(0, 0);
}

void find(int i, int v)
{
    if (i == 3)
    {
        printf("%d\n", v);
        return;
    }
    i++;
    
    for (int j = 0; j < nr_com; j++)
    {
        char *c = com[j];
        if ('0' <= *c && *c <= '9' && c[1] == '\0')
            find(i, v * 10 + *c - '0');
        else if (*c == '*' && '0' <= c[1] && c[1] <= '9')
            find(i, v * (c[1] - '0'));
        else if (*c == '/' && '0' <= c[1] && c[1] <= '9')
            find(i, v / (c[1] - '0'));
        else if ('0' <= *c && *c <= '9' && c[1] == '-' && c[2] == '>' && '0' <= c[3] && c[3] <= '9')
        {
            char buffer[20];
            sprintf(buffer, "%d", v);
            int nv = 0;
            for (char *s = buffer; *s != '\0'; s++)
                nv = 10 * nv + (*s == *c ? c[3] : *s) - '0';
            find(i, nv);
        }
        else if (strcmp(c, "oct") == 0)
        {
            char buffer[20];
            sprintf(buffer, "%o", v);
            int nv = 0;
            for (char *s = buffer; *s != '\0'; s++)
                nv = 10 * nv + *s - '0';
            find(i, nv);
        }
        else if (strcmp(c, "bksp") == 0)
            find(i, v / 10);
        else
        {
            printf("Unknown command '%s'\n", c);
            exit(-1);
        }
    }
}
```

At 6:38, running <TT>./day05 | sort -u | wc</TT> did not return the correct answer.

At 6:42, I realize I have to add the sum of all the unique numbers that can be reached;

```c

int numbers[1000];
int nr_numbers = 0;

void solve1()
{
    char *s = d[0];
    for (;;)
    {
        if (*s != '[')
            break;
        s++;
        com[nr_com++] = s;
        while (*s != '\0' && *s != ']')
            s++;
        *s = '\0';
        s++;
        if (*s != ' ')
            break;
        s++;
    }
    
    find(0, 0);
    
    int sum = 0;
    for (int i = 0; i < nr_numbers; i++)
        sum += numbers[i];
    printf("%d: %d\n", nr_numbers, sum);
}

void find(int i, int v)
{
    if (i == 3)
    {
        printf("%d\n", v);
        for (int k = 0; k < nr_numbers; k++)
            if (numbers[k] == v)
                return;
        numbers[nr_numbers++] = v;
        return;
    }
    i++;
    
    for (int j = 0; j < nr_com; j++)
    {
        char *c = com[j];
        if ('0' <= *c && *c <= '9' && c[1] == '\0')
            find(i, v * 10 + *c - '0');
        else if (*c == '*' && '0' <= c[1] && c[1] <= '9')
            find(i, v * (c[1] - '0'));
        else if (*c == '/' && '0' <= c[1] && c[1] <= '9')
            find(i, v / (c[1] - '0'));
        else if ('0' <= *c && *c <= '9' && c[1] == '-' && c[2] == '>' && '0' <= c[3] && c[3] <= '9')
        {
            char buffer[20];
            sprintf(buffer, "%d", v);
            int nv = 0;
            for (char *s = buffer; *s != '\0'; s++)
                nv = 10 * nv + (*s == *c ? c[3] : *s) - '0';
            find(i, nv);
        }
        else if (strcmp(c, "oct") == 0)
        {
            char buffer[20];
            sprintf(buffer, "%o", v);
            int nv = 0;
            for (char *s = buffer; *s != '\0'; s++)
                nv = 10 * nv + *s - '0';
            find(i, nv);
        }
        else if (strcmp(c, "bksp") == 0)
            find(i, v / 10);
        else
        {
            printf("Unknown command '%s'\n", c);
            exit(-1);
        }
    }
}
```

At 6:19:40, that returned the correct answer.

### Second part of the puzzle.

```c
void solve2()
{
    nr_numbers = 0;
    findall(0);
    
    int sum = 0;
    for (int i = 0; i < nr_numbers; i++)
        sum += numbers[i];
    printf("%d: %d\n", nr_numbers, sum);
}

int numbers[10000];

void findall(int v)
{
    printf("%d\n", v);

    if (v > 9999)
        return;
        
    for (int k = 0; k < nr_numbers; k++)
        if (numbers[k] == v)
            return;

    for (int j = 0; j < nr_com; j++)
    {
        char *c = com[j];
        if ('0' <= *c && *c <= '9' && c[1] == '\0')
            findall(v * 10 + *c - '0');
        else if (*c == '*' && '0' <= c[1] && c[1] <= '9')
            findall(v * (c[1] - '0'));
        else if (*c == '/' && '0' <= c[1] && c[1] <= '9')
            findall(v / (c[1] - '0'));
        else if ('0' <= *c && *c <= '9' && c[1] == '-' && c[2] == '>' && '0' <= c[3] && c[3] <= '9')
        {
            char buffer[20];
            sprintf(buffer, "%d", v);
            int nv = 0;
            for (char *s = buffer; *s != '\0'; s++)
                nv = 10 * nv + (*s == *c ? c[3] : *s) - '0';
            findall(nv);
        }
        else if (strcmp(c, "oct") == 0)
        {
            char buffer[20];
            sprintf(buffer, "%o", v);
            int nv = 0;
            for (char *s = buffer; *s != '\0'; s++)
                nv = 10 * nv + *s - '0';
            findall(nv);
        }
        else if (strcmp(c, "bksp") == 0)
            findall(v / 10);
        else
        {
            printf("Unknown command '%s'\n", c);
            exit(-1);
        }
    }
}
```

At 6:53, that returned <TT>line 18: 39338 Segmentation fault</TT>.

```c
int numbers[10000];

void findall(int v)
{
    printf("%d\n", v);

    if (v > 9999)
        return;
        
    for (int k = 0; k < nr_numbers; k++)
        if (numbers[k] == v)
            return;

    numbers[nr_numbers++] = v;
    
    for (int j = 0; j < nr_com; j++)
    {
        char *c = com[j];
        if ('0' <= *c && *c <= '9' && c[1] == '\0')
            findall(v * 10 + *c - '0');
        else if (*c == '*' && '0' <= c[1] && c[1] <= '9')
            findall(v * (c[1] - '0'));
        else if (*c == '/' && '0' <= c[1] && c[1] <= '9')
            findall(v / (c[1] - '0'));
        else if ('0' <= *c && *c <= '9' && c[1] == '-' && c[2] == '>' && '0' <= c[3] && c[3] <= '9')
        {
            char buffer[20];
            sprintf(buffer, "%d", v);
            int nv = 0;
            for (char *s = buffer; *s != '\0'; s++)
                nv = 10 * nv + (*s == *c ? c[3] : *s) - '0';
            findall(nv);
        }
        else if (strcmp(c, "oct") == 0)
        {
            char buffer[20];
            sprintf(buffer, "%o", v);
            int nv = 0;
            for (char *s = buffer; *s != '\0'; s++)
                nv = 10 * nv + *s - '0';
            findall(nv);
        }
        else if (strcmp(c, "bksp") == 0)
            findall(v / 10);
        else
        {
            printf("Unknown command '%s'\n", c);
            exit(-1);
        }
    }
}
```

The segmentation error was due to not adding the new found number to the
collection of all numbers. At 6:23:15, I submitted the correct answer
for the second puzzle.

### Executing this page

The command to process this markdown file, is:
```
../IParse/software/MarkDownC Std.md Day$.md >day$.c; gcc -g -Wall day$.c -o day$; ./day$
```
I run the bash file [`runOnSave.sh`](runOnSave.sh) with `$` as the argument,
which everytime when I save this file, runs the above command and shows the
result or the first compile errors, if there are any.

The C file that is compiled is [day$.c](day$.c).



