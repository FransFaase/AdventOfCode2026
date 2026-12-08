# Day 8 of Advent of Code 2026

The code below makes use of [a standard library](Std.md), which
also contains the `main` function that reads the input in the global variable `d`
where `n` contains the number of lines and `m` the length of the longest line,
and than calls the function `solve1` and `solve2`.

At 6:08, lets first parse the input.

```c

char passw[2000];

void solve1()
{
    strcpy(passw, strstr(d[0], ": ") + 2);
    char *s = strstr(d[1], ": ") + 2;
    int start = parse_number(&s);
    s = strstr(d[2], ": ") + 2;
    int length = parse_number(&s);
    
    printf("'%s' %d %d\n", passw, start, length);
    printf("%d %d\n", n, m);
}
```

At 6:10, lets write the expansion code:

```c
void solve1()
{
    strcpy(passw, strstr(d[0], ": ") + 2);
    char *s = strstr(d[1], ": ") + 2;
    int start = parse_number(&s);
    s = strstr(d[2], ": ") + 2;
    int length = parse_number(&s);
    
    printf("'%s' %d %d\n", passw, start, length);
    printf("%d %d\n", n, m);
    
    int l = strlen(passw);
    int i = 0;
    int j = l;
    int step = 1;
    while (l < start + length)
    {
        i += step;
        for (int k = 0; k < step; k++)
            passw[j++] = passw[i - k - 1];
        passw[j] = '\0';
    }
    
    for (int a = 0; a < length; a++)
        printf("%c", passw[start + a]);
    printf("\n");
}
```

At 6:19, that returned a segmentation fault.

```c
void solve1()
{
    strcpy(passw, strstr(d[0], ": ") + 2);
    char *s = strstr(d[1], ": ") + 2;
    int start = parse_number(&s);
    s = strstr(d[2], ": ") + 2;
    int length = parse_number(&s);
    
    printf("'%s' %d %d\n", passw, start, length);
    printf("%d %d\n", n, m);
    
    int l = strlen(passw);
    int i = 0;
    int j = l;
    int step = 1;
    while (l < start + length)
    {
        i += step;
        for (int k = 0; k < step; k++)
            passw[j++] = passw[i - k - 1];
        passw[j] = '\0';
        l += step;
    }
    
    for (int a = 0; a < length; a++)
        printf("%c", passw[start + a]);
    printf("\n");
}
```

At 6:20, it return the incorrect answer. Let debug with the example input.
I must have made a one off error.

```c
bool use_sample = TRUE;

void solve1()
{
    strcpy(passw, strstr(d[0], ": ") + 2);
    char *s = strstr(d[1], ": ") + 2;
    int start = parse_number(&s);
    s = strstr(d[2], ": ") + 2;
    int length = parse_number(&s);
    
    printf("'%s' %d %d\n", passw, start, length);
    printf("%d %d\n", n, m);
    
    int l = strlen(passw);
    int i = 0;
    int j = l;
    int step = 1;
    while (l < start + length)
    {
        i += step;
        for (int k = 0; k < step; k++)
            passw[j++] = passw[i - k - 1];
        passw[j] = '\0';
        l += step;
        step++;
        printf("%s\n", passw);
    }
    
    for (int a = 0; a < length; a++)
        printf("%c", passw[start + a]);
    printf("\n");
}

```

At 6:25, the string is truncated for some strange reason. The
algorithm to extend the string looks okay.

```c
void solve1()
{
    strcpy(passw, strstr(d[0], ": ") + 2);
    char *s = strstr(d[1], ": ") + 2;
    int start = parse_number(&s);
    s = strstr(d[2], ": ") + 2;
    int length = parse_number(&s);
    
    printf("'%s' %d %d\n", passw, start, length);
    printf("%d %d\n", n, m);
    
    int l = strlen(passw);
    int j = l;
    int step = 1;
    while (l < start + length)
    {
        for (int k = 0; k < step; k++)
            passw[j++] = passw[2*step - k - 2];
        passw[j] = '\0';
        l += step;
        step++;
        printf("%d %d %d ", step, j, l);
        for (int k = 0; k < l; k++)
            printf("%c", passw[k]);
        printf("\n");
    }
    
    for (int a = 0; a < length; a++)
        printf("%c", passw[start + a]);
    printf("\n");
}

```

At 6:33, that returns the correct answer for the example input.

```c
bool use_sample = FALSE;
```

At 6:34, but did not.

```c
bool use_sample = TRUE;
```

At 6:36, one off error. Index starting at 1.

```c
bool use_sample = FALSE;
void solve1()
{
    strcpy(passw, strstr(d[0], ": ") + 2);
    char *s = strstr(d[1], ": ") + 2;
    int start = parse_number(&s);
    s = strstr(d[2], ": ") + 2;
    int length = parse_number(&s);
    
    printf("'%s' %d %d\n", passw, start, length);
    printf("%d %d\n", n, m);
    
    int l = strlen(passw);
    int j = l;
    int step = 1;
    while (l < start + length)
    {
        for (int k = 0; k < step; k++)
            passw[j++] = passw[2*step - k - 2];
        passw[j] = '\0';
        l += step;
        step++;
        printf("%d %d %d ", step, j, l);
        for (int k = 0; k < l; k++)
            printf("%c", passw[k]);
        printf("\n");
    }
    
    for (int a = 0; a < length; a++)
        printf("%c", passw[start - 1 + a]);
    printf("\n");
}
```

At 6:38:09, I submitted the correct answer printed by the above code.

### Second part of the puzzle.

I already expected something like this. Lets do some experimentation.

```c
void solve1()
{
    strcpy(passw, strstr(d[0], ": ") + 2);
    char *s = strstr(d[1], ": ") + 2;
    int start = parse_number(&s);
    s = strstr(d[2], ": ") + 2;
    int length = parse_number(&s);
    
    printf("'%s' %d %d\n", passw, start, length);
    printf("%d %d\n", n, m);
    
    int l = strlen(passw);
    int j = l;
    int step = 1;
    while (l < start + length)
    {
        for (int k = 0; k < step; k++)
            passw[j++] = passw[2*step - k - 2];
        passw[j] = '\0';
        l += step;
        step++;
    }
    
    for (int a = 0; a < length; a++)
        printf("%c", passw[start - 1 + a]);
    printf("\n");
}

char passw2[10000];

void solve2()
{
    printf("\n");

    strcpy(passw, "01234567");
    char *s = strstr(d[1], ": ") + 2;
    int start = parse_number(&s);
    s = strstr(d[2], ": ") + 2;
    int length = parse_number(&s);

    int l = strlen(passw);
    int j = l;
    int step = 1;
    while (l < start + length)
    {
        for (int k = 0; k < step; k++)
            passw[j++] = passw[2*step - k - 2];
        passw[j] = '\0';
        l += step;
        step++;
        printf("%d %d %d ", step, j, 8 + step * (step - 1) / 2);
        printf("%s\n", passw + l - step + 1);
    }
}

```

At 6:54, how many steps do we need to get at least the number of characters needed?

```c
void solve2()
{
    printf("\n");

    strcpy(passw, strstr(d[0], ": ") + 2);
    char *s = strstr(d[1], ": ") + 2;
    num_t start = parse_number(&s);
    s = strstr(d[2], ": ") + 2;
    num_t length = parse_number(&s);

    start += 100000000000000L;
    num_t l = strlen(passw);
    num_t j = l;
    num_t step = 1;
    while (l < start + length)
    {
        j += step;
        l += step;
        step++;
    }
    printf("%lld %lld\n", step, l);
}

```

At 7:05.

```c
bool use_sample = TRUE;
void solve2()
{
    printf("\n");

    strcpy(passw, strstr(d[0], ": ") + 2);
    char *s = strstr(d[1], ": ") + 2;
    num_t start = parse_number(&s);
    s = strstr(d[2], ": ") + 2;
    num_t length = parse_number(&s);
    num_t passw_len = strlen(passw);
    printf("'%s' %lld\n", passw, passw_len);

    num_t l = strlen(passw);
    num_t j = l;
    num_t step = 1;
    while (l < start + length)
    {
        printf("%lld %lld %lld:\n", step, j, l);
        for (int k = 0; k < step; k++, j++)
        {
            printf(" %lld:%lld ", j, 2*step - k - 2);
            num_t j2 = j;
            while (j2 >= passw_len)
            {
                num_t s = 1;
                num_t p = passw_len;
                while (p + s <= j2)
                {
                    p += s;
                    s++;
                }
                printf(" | %lld %lld %lld %lld", s, p, j2 - p, 2 * s - (j2 - p) - 2);
                j2 = 2 * s - (j2 - p) - 2;
            }
            printf(" : %c\n", passw[j2]);
        }        
        l += step;
        step++;
    }
}
```

At 7:42, looks like I have a function to find any character given the position.

```c
void solve2()
{
    printf("\n");

    strcpy(passw, strstr(d[0], ": ") + 2);
    char *s = strstr(d[1], ": ") + 2;
    num_t start = parse_number(&s) + 100000000000000L;
    s = strstr(d[2], ": ") + 2;
    num_t length = parse_number(&s);
    num_t passw_len = strlen(passw);
    printf("'%s' %lld %lld %lld\n", passw, passw_len, start, length);

    for (num_t i = 0; i < length; i++)
    {
        num_t j = start + i - 1;
        //printf(" %lld: ", j);
        num_t j2 = j;
        while (j2 >= passw_len)
        {
            num_t s = 1;
            num_t p = passw_len;
            while (p + s <= j2)
            {
                p += s;
                s++;
            }
            //printf(" | %lld %lld %lld %lld", s, p, j2 - p, 2 * s - (j2 - p) - 2);
            j2 = 2 * s - (j2 - p) - 2;
        }
        //printf(" : %c\n", passw[j2]);
        printf("%c", passw[j2]);
    }
    printf("\n");
}
```

At 7:52, that returns the correct answer for the sample input.

```c
bool use_sample = FALSE;
```

At 7:53:36, I submitted the correct answer.

### After

There is probably a faster method for calculating the reverse triangle number function.
In my solution, I am just iterating from the start to determine the reverse functino.
The formula for the triangle number is `n(n+1)/2`. If we make this equal to `x` than
we get the expression `(sqrt(8x + 1) - 1)/2`. Because we working with integers, we want
to have the floor of the square root. For this we can use the integer square root,
which can be calculated with 
[a simple algorithm](https://en.wikipedia.org/wiki/Square_root_algorithms#Binary_numeral_system_.28base_2.29),
which can be implements in C with:

```c
num_t isqrt(num_t v)
{
	num_t d = 1;
	while (v >= d)
		d <<= 2;
	d >>= 2;
	
	num_t result = 0;
	for (; d != 0; d >>= 2)
	{
		if (v >= result + d)
		{
			v -= result + d;
			result += 2*d;
		}
		result >>= 1;
	}
	return result;
}
```

And with this (after some fiddling), I arrived at a much faster solution for the second part:

```c
void solve2()
{
    printf("\n");

    strcpy(passw, strstr(d[0], ": ") + 2);
    char *s = strstr(d[1], ": ") + 2;
    num_t start = parse_number(&s) + 100000000000000L;
    s = strstr(d[2], ": ") + 2;
    num_t length = parse_number(&s);
    num_t passw_len = strlen(passw);

    for (num_t i = 0; i < length; i++)
    {
        num_t j = start + i - 1;
        while (j >= passw_len)
        {
            num_t s = (isqrt(8*(j - passw_len) + 1) - 1)/2;
            num_t p = passw_len + s*(s + 1)/2;
            j = 2 * s - (j - p);
        }
        printf("%c", passw[j]);
    }
    printf("\n");
}
```

### Executing this page

The command to process this markdown file, is:
```
../IParse/software/MarkDownC Std.md Day08.md >day08.c; gcc -g -Wall day08.c -o day08; ./day08
```
I run the bash file [`runOnSave.sh`](runOnSave.sh) with `08` as the argument,
which everytime when I save this file, runs the above command and shows the
result or the first compile errors, if there are any.

The C file that is compiled is [day08.c](day08.c).



