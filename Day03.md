# Day 3 of Advent of Code 2026

The code below makes use of [a standard library](Std.md), which
also contains the `main` function that reads the input in the global variable `d`
where `n` contains the number of lines and `m` the length of the longest line,
and than calls the function `solve1` and `solve2`.

```c
void solve1()
{
	long count = 0;
	for (int i = 0; i < n; i++)
		for (int j = 0; j < m; j++)
			if (d[i][j] == '#')
				for (int i2 = i + 1; i2 < n; i2++)
					if (d[i2][j] == '#')
						for (int j2 = j + 1; j2 < m; j2++)
							if (d[i][j2] == '#' && d[i2][j2] == '#')
								count++;
	printf("%ld\n", count);
}
```

At 6:06, that is not giving the correct answer.

```c

bool use_sample = TRUE;

void solve1()
{
	printf("%d, %d\n", n, m);
	long count = 0;
	for (int i = 0; i < n; i++)
		for (int j = 0; j < m; j++)
			if (d[i][j] == '#')
				for (int i2 = i + 1; i2 < n; i2++)
					if (d[i2][j] == '#')
						for (int j2 = j + 1; j2 < m; j2++)
							if (d[i][j2] == '#' && d[i2][j2] == '#')
								count++;
	printf("%ld\n", count);
}
```

At 6:16, that returns 100 for last example input where it should have been 30.

```c

bool use_sample = TRUE;

void solve1()
{
	printf("%d, %d\n", n, m);
	long count = 0;
	for (int i = 0; i < n; i++)
		for (int j = 0; j < m; j++)
			if (d[i][j] == '#')
				for (int i2 = i + 1; i2 < n; i2++)
					if (d[i2][j] == '#')
						for (int j2 = j + 1; j2 < m; j2++)
							if (d[i][j2] == '#' && d[i2][j2] == '#')
							{
								printf("%3d,%3d %3d,%3d\n", i, j, i2, j2);
								count++;
							}
	printf("%ld\n", count);
}
```

At 6:18, I realize that the above is counting rectangles instead of squares.
(I somehow hoped that that would be second part of the puzzle.)

```c

bool use_sample = FALSE;

void solve1()
{
	printf("%d, %d\n", n, m);
	long count = 0;
	for (int i = 0; i < n; i++)
		for (int j = 0; j < m; j++)
			if (d[i][j] == '#')
				for (int k = 1; i + k < n && j + k < m; k++)
					if (d[i+k][j] == '#' && d[i][j+k] == '#' && d[i+k][j+k] == '#')
					{
						printf("%3d,%3d %3d,%3d\n", i, j, i+k, j+k);
						count++;
					}
	printf("%ld\n", count);
}
```
At 6:20:23, that returned the correct answer.

### Second part of the puzzle.

```c
void solve2()
{
	long count = 0;
	for (int i = 0; i < n; i++)
		for (int j = 0; j < m; j++)
			if (d[i][j] == '#')
				for (int k = 1; i + k < n && j + k < m; k++)
				{
					for (int l = 0; j + l < m; l++)
						if (dd(i+k, j+l) == '#' && dd(i-l, j+k) == '#' && dd(i+k-l, j+k+l) == '#')
							count++;
				}
	printf("%ld\n", count);
}

```

At 6:43:48, it returned the correct answer. I had to resort to
some drawing on paper to get all the indexes correct. I made use of
the `dd` library function that returns a space for positions outside
of the input avoiding having to add additional conditions.

### After

For the second part, I also struggled a bit with the fact that
[MarkDownC](https://github.com/FransFaase/IParse/?tab=readme-ov-file#markdownc)
was hiding a syntax error and reporting an error on `int l = 0;`. That is
why in the above code I added the curly brackets around the for-statement.
I forgot what I exactly fixed to make it work. When I remove the curly brackets,
like shown below, it compiles without problems.

```c
void solve2() 
{
	long count = 0;
	for (int i = 0; i < n; i++)
		for (int j = 0; j < m; j++)
			if (d[i][j] == '#')
				for (int k = 1; i + k < n && j + k < m; k++)
					for (int l = 0; j + l < m; l++)
						if (dd(i+k, j+l) == '#' && dd(i-l, j+k) == '#' && dd(i+k-l, j+k+l) == '#')
							count++;
	printf("%ld\n", count);
}

```

### Improvement

Based on animation I saw, I realized that there is a nice way to extend
the first part into the the second part (without having the use the `dd`
function), but with a small performance penalty:

```c
void solve2()
{
	long count = 0;
	for (int i = 0; i < n; i++)
		for (int j = 0; j < m; j++)
			for (int k = 1; i + k < n && j + k < m; k++)
				for (int l = 0; l < k; l++)
					if (d[i+l][j] == '#' && d[i+k][j+l] == '#' && d[i+k-l][j+k] == '#' && d[i][j+k-l] == '#')
						count++;
	printf("%ld\n", count);
}
```

### Executing this page

The command to process this markdown file, is:
```
../IParse/software/MarkDownC Std.md Day03.md >day03.c; gcc -g -Wall day03.c -o day03; ./day03
```
I run the bash file [`runOnSave.sh`](runOnSave.sh) with `03` as the argument,
which everytime when I save this file, runs the above command and shows the
result or the first compile errors, if there are any.

The C file that is compiled is [day03.c](day03.c).



