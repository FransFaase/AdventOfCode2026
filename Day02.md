# Day 0 of Advent of Code 2026

The code below makes use of [a standard library](Std.md), which
also contains the `main` function that reads the input in the global variable `d`
where `n` contains the number of lines and `m` the length of the longest line,
and than calls the function `solve1` and `solve2`.

```c
void solve1()
{
    const char *p = "roygbv";
    long pos = 0;
    
    for (char *s = d[0]; *s != '\0'; s++)
    {
        pos++;
        while (p[pos % 6] != *s)
            pos++;
    }
        
    printf("%ld\n", pos);
}
```

At 6:07:54, that returned the correct answer in one try. 


### Second part of the puzzle.

```c
void solve2()
{
    int counts[6];
    for (int i = 0; i < 6; i++)
    {
        counts[i] = 0;
        for (char *s = d[0]; *s != '\0'; s++)
            if (*s == "rvbgyo"[i])
                counts[i]++;
    }
    
    long pos = counts[0] * 6;
    int last = 0;
    for (int i = 1; i < 6; i++)
        if (counts[i] != 0)
        {
            pos = (6 - (i - last)) + 6 * (counts[i] - 1);
            last = i;
        }
    printf("%ld\n", pos);
}
```

At 6:28 that returns a lower number;

```c
void solve2()
{
    int counts[6];
    for (int i = 0; i < 6; i++)
    {
        counts[i] = 0;
        for (char *s = d[0]; *s != '\0'; s++)
            if (*s == "rvbgyo"[i])
                counts[i]++;
    }
    
    long pos = counts[0] * 6;
    int last = 0;
    for (int i = 1; i < 6; i++)
        if (counts[i] != 0)
        {
            pos += (6 - (i - last)) + 6 * (counts[i] - 1);
            last = i;
        }
    printf("%ld\n", pos);
}
```

I quickly spotted the error. I had used an `=` operator where I should
have used an `=+` operator. After fixing this, it returned the
correct answer at 6:29:29.

### Afterwards

After some puzzling, I found that the `solve2` could be simplified into:

```c
void solve2()
{
    long pos = 0;
    int last = 0;
    for (int i = 0; i < 6; i++)
        for (char *s = d[0]; *s != '\0'; s++)
            if (*s == "rvbgyo"[i])
            {
                pos += 6 - (i - last);
                last = i;
            }
    printf("%ld\n", pos);
}
```

### Extra puzzle

For a moment, I was afraid that the second puzzle was going to be to find the
largest distance for all premutations of 'rvbgyo'.

```c

int max = 0;
char max_perm[7];
int min = 10000;
char min_perm[7];

void solve2()
{
    ...
    
    char perm[7] = "rvbgyo";
    permutations(perm, 0);

    printf("\n%s %d\n", min_perm, min);    
    printf("%s %d\n", max_perm, max);    
}

void permutations(char *perm, int s)
{
    if (s == 5)
    {
        long pos = 0;
        
        for (char *s = d[0]; *s != '\0'; s++)
        {
            pos++;
            while (perm[pos % 6] != *s)
                pos++;
        }
            
        printf("%s %ld\n", perm, pos);
        if (pos > max)
        {
            max = pos;
            strcpy(max_perm, perm);
        }
        if (pos < min)
        {
            min = pos;
            strcpy(min_perm, perm);
        }
    }
    else
    {
        char h1 = perm[s];
        for (int i = s + 1; i < 6; i++)
        {
            char h2 = perm[i];
            perm[s] = h2;
            perm[i] = h1;
            
            permutations(perm, s + 1);
            
            perm[i] = h2;
        }
        perm[s] = h1;
    }
}

```
### Executing this page

The command to process this markdown file, is:
```
../IParse/software/MarkDownC Std.md Day02.md >day02.c; gcc -g -Wall day02.c -o day02; ./day02
```
I run the bash file [`runOnSave.sh`](runOnSave.sh) with `02` as the argument,
which everytime when I save this file, runs the above command and shows the
result or the first compile errors, if there are any.

The C file that is compiled is [day02.c](day02.c).



