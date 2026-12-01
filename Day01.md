# Day 1 of Advent of Code 2025

The code below makes use of [a standard library](Std.md), which
also contains the `main` function that reads the input in the global variable `d`
where `n` contains the number of lines and `m` the length of the longest line,
and than calls the function `solve1` and `solve2`.

I think this is the hardest first day puzzle I have encountered sofar.
I am going for a rather dumb solution after seen that the numbers in my
input are all below 1000.

```c
void solve1()
{
    int count[1000];
    for (int i = 0; i < 1000; i++)
        count[i] = 0;
    
    for (int i = 0; i < n; i++)
    {
        char *s = d[i];
        int nr = parse_number(&s);
        count[nr]++;
    }
    
    int highest = 0;
    for (int i = 0; i < n; i++)
        if (count[i] > highest)
            highest = count[i];
            
    long result = 1;
    for (int i = 0; i < n; i++)
        if (count[i] == highest)
            result *= i;
    
    printf("%ld\n", result);
}
```

At 6:07, the above returned an answer that looked too low. I
decided to add some debugging information.

```c
void solve1()
{
    int count[1000];
    for (int i = 0; i < 1000; i++)
        count[i] = 0;
    
    for (int i = 0; i < n; i++)
    {
        char *s = d[i];
        int nr = parse_number(&s);
        printf("%d ", nr);
        count[nr]++;
    }
    
    int highest = 0;
    for (int i = 0; i < n; i++)
        if (count[i] > highest)
            highest = count[i];
    printf("highest = %d\n", highest);        
    long result = 1;
    for (int i = 0; i < n; i++)
        if (count[i] == highest)
            result *= i;
    
    printf("%ld\n", result);
}
```

At 6:09, I realized that the `n` in the last two loops,
should have been 1000.

```c
void solve1()
{
    int count[1000];
    for (int i = 0; i < 1000; i++)
        count[i] = 0;
    
    for (int i = 0; i < n; i++)
    {
        char *s = d[i];
        int nr = parse_number(&s);
        printf("%d ", nr);
        count[nr]++;
    }
    
    int highest = 0;
    for (int i = 0; i < 1000; i++)
        if (count[i] > highest)
            highest = count[i];
    printf("highest = %d\n", highest);        
    long result = 1;
    for (int i = 0; i < 1000; i++)
        if (count[i] == highest)
            result *= i;
    
    printf("%ld\n", result);
}
```

At 6:10, it still did not return the correct answer. I had somehow
assumes that the three most frequent numbers, all had the same
frequence, but in the text it says 'most common'.

```c
void solve1()
{
    int count[1000];
    for (int i = 0; i < 1000; i++)
        count[i] = 0;
    
    for (int i = 0; i < n; i++)
    {
        char *s = d[i];
        int nr = parse_number(&s);
        printf("%d ", nr);
        count[nr]++;
    }

    long highest[3];
    long highest_i[3];
    int nr = 0;
    for (int i = 0; i < 1000; i++)
    {
        int c = count[i];
        int hi = i;
        for (int j = 0; j < nr; j++)
            if (c > highest[j])
            {
                int h = highest[j];
                highest[j] = c;
                c = h;
                h = highest_i[j];
                highest_i[j] = hi;
                hi = h;
                
            }
        if (nr < 3)
        {
            highest[nr] = c;
            highest_i[nr] = hi;
            nr++;
        }
    }

    long result = 1;
    for (int i = 0; i < nr; i++)
    {
        printf("%ld: %ld ", highest_i[i], highest[i]);
        result *= highest_i[i];
    }
        
    printf("%ld\n", result);
}
```

That gave the correct answer at 6:19:40. I needed several tries for
this. At first I forgot to use `highest_i` to store the highest occuring
numbers.

### Second part of the puzzle.

Looked easy. Just reverse the sorting order. I renamed `high` with `low`.
When it returned 0 as an answer, I realized I had to skip all counts that
are zero.

```c
void solve2()
{
    int count[1000];
    for (int i = 0; i < 1000; i++)
        count[i] = 0;
    
    for (int i = 0; i < n; i++)
    {
        char *s = d[i];
        int nr = parse_number(&s);
        count[nr]++;
    }

    long lowest[3];
    long lowest_i[3];
    int nr = 0;
    for (int i = 0; i < 1000; i++)
    {
        int c = count[i];
        if (c != 0)
        {
            int hi = i;
            for (int j = 0; j < nr; j++)
                if (c < lowest[j])
                {
                    int h = lowest[j];
                    lowest[j] = c;
                    c = h;
                    h = lowest_i[j];
                    lowest_i[j] = hi;
                    hi = h;
                    
                }
            if (nr < 3)
            {
                lowest[nr] = c;
                lowest_i[nr] = hi;
                nr++;
            }
        }
    }

    long result = 1;
    for (int i = 0; i < nr; i++)
    {
        printf("%ld: %ld ", lowest_i[i], lowest[i]);
        result *= lowest_i[i];
    }
        
    printf("%ld\n", result);
}

```

At 23:15, that gave the right answer.

### Executing this page

The command to process this markdown file, is:
```
../IParse/software/MarkDownC Std.md Day01.md >day01.c; gcc -g -Wall day01.c -o day01; ./day01
```
I run the bash file [`runOnSave.sh`](runOnSave.sh) with `01` as the argument,
which everytime when I save this file, runs the above command and shows the
result or the first compile errors, if there are any.

The C file that is compiled is [day01.c](day01.c).



