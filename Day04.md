# Day 4 of Advent of Code 2026

The code below makes use of [a standard library](Std.md), which
also contains the `main` function that reads the input in the global variable `d`
where `n` contains the number of lines and `m` the length of the longest line,
and than calls the function `solve1` and `solve2`.

```c
void solve1()
{
    int count = 0;
    for (int i = 0; i < n; i++)
    {
        char *s = d[i];
        int l = strlen(s);
        for (int j = 1; j <= l; j++)
        {
            bool good = TRUE;
            char pattern[8];
            for (int k = 0; k < j; k++)
                pattern[k] = '?';
            for (int k = 0; k < l; k++)
                if (s[k] == '?')
                    ;
                else if (pattern[k % j] == '?')
                    pattern[k % j] = s[k];
                else if (pattern[k % j] != s[k])
                {
                    good = FALSE;
                    break;
                }
            if (good)
            {
                count += l;
                break;
            }
        }
    }
    printf("%d\n", count);
}
```

At 6:16, that did not return the correct answer.

```c

void solve1()
{
    int count = 0;
    for (int i = 0; i < n; i++)
    {
        char *s = d[i];
        int l = strlen(s);
        for (int j = 1; j <= l; j++)
        {
            bool good = TRUE;
            char pattern[8];
            for (int k = 0; k < j; k++)
                pattern[k] = '?';
            for (int k = 0; k < l; k++)
                if (s[k] == '?')
                    ;
                else if (pattern[k % j] == '?')
                    pattern[k % j] = s[k];
                else if (pattern[k % j] != s[k])
                {
                    good = FALSE;
                    break;
                }
            if (good)
            {
                count += j;
                break;
            }
        }
        
    }
    printf("%d\n", count);
}
```
After I changed `j` into `l` (that is the risk of using short 
variable names, because you easily mix them up), at 6:18:00,
it returned the correct answer.

### Second part of the puzzle.

Not that hard. Just put the whole input in an array (called `input`)
and apply the algorithm for one line.

```c

char input[20000];

void solve2()
{
    int k = 0;
    for (int i = 0; i < n; i++)
        for (char *s = d[i]; *s != '\0'; s++)
            input[k++] = *s;

    for (int j = 1; j <= 20000; j++)
    {
        bool good = TRUE;
        char pattern[20000];
        for (int k = 0; k < j; k++)
            pattern[k] = '?';
        for (int k = 0; k < 20000; k++)
            if (input[k] == '?')
                ;
            else if (pattern[k % j] == '?')
                pattern[k % j] = input[k];
            else if (pattern[k % j] != input[k])
            {
                good = FALSE;
                break;
            }
        if (good)
        {
            printf("%d\n", j);
            break;
        }
    }
}

```

At 6:24:54, after fixing some syntax errors, returned the
correct answer for the second part.

### Executing this page

The command to process this markdown file, is:
```
../IParse/software/MarkDownC Std.md Day04.md >day04.c; gcc -g -Wall day04.c -o day04; ./day04
```
I run the bash file [`runOnSave.sh`](runOnSave.sh) with `04` as the argument,
which everytime when I save this file, runs the above command and shows the
result or the first compile errors, if there are any.

The C file that is compiled is [day04.c](day04.c).



