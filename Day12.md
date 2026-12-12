# Day 12 of Advent of Code 2026

The code below makes use of [a standard library](Std.md), which
also contains the `main` function that reads the input in the global variable `d`
where `n` contains the number of lines and `m` the length of the longest line,
and than calls the function `solve1` and `solve2`.

(I added some of the comments afterwards for the purpose to explain all the
steps I took.)

At 6:07, what did I just read? I have to read it again. And my puzzle input is
massive.

At 6:17, I think I have got an idea of what needs to be solved.

```c
void solve1()
{
	printf("%d %d\n", n, m);
}
```

That prints 1546 19. I asume that my rooms are 19 by 19. Let asume that 'on any
empty' is always the middle one. How many rooms do I have and what are their
names?

```c
void solve1()
{
	int size = use_sample ? 5 : 19;
	int h = (5 + 2 * size);
	int nr_rooms = n / h;
	printf("%d %d  %d %d  %d\n", n, m, h, nr_rooms, nr_rooms * h);
	for (int i = 0; i < nr_rooms; i++)
    	printf("%s\n", d[h * i]);
    
}
```

At 6:30, I got the number of rooms.

```c
void solve1()
{
	int size = use_sample ? 5 : 19;
	int h = (5 + 2 * size);
	int nr_rooms = n / h;
	printf("%d %d  %d %d  %d\n", n, m, h, nr_rooms, nr_rooms * h);
	for (int i = 0; i < nr_rooms; i++)
    	printf("%c", d[h * i][6]);
	printf("\n");
    
	int lookup[128];
	for (int i = 0; i < 128; i++)
    	lookup[i] = -1;
	for (int i = 0; i < nr_rooms; i++)
    	lookup[(int)d[h * i][6]] = i;
	for (int i = 0; i < 128; i++)
    	if (lookup[i] != -1)
        	printf("%c:%d ", i, lookup[i]);
	printf("\n");
    
}
```

At 6:36, lets calculate the walking distances for the mundane
deployment of a room.

```c

num_t mundane[40][4][4];

void solve1()
{
	int size = use_sample ? 5 : 19;
	int h = (5 + 2 * size);
	int nr_rooms = n / h;
	printf("%d %d  %d %d  %d\n", n, m, h, nr_rooms, nr_rooms * h);
    
	int lookup[128];
	for (int i = 0; i < 128; i++)
    	lookup[i] = -1;
	for (int i = 0; i < nr_rooms; i++)
    	lookup[(int)d[h * i][6]] = i;
	for (int i = 0; i < 128; i++)
    	if (lookup[i] != -1)
        	printf("%c:%d ", i, lookup[i]);
	printf("\n");

	for (int r = 0; r < nr_rooms; r++)
    {
    	for (int k = 0; k < 4; k++)
        {
        	char field[21][21];
        	for (int x = 0; x < m + 2; x++)
            	for (int y = 0; y < m + 2; y++)
                	field[x][y] = '#';
        	int offset = 3 + m + r * h;
        	for (int x = 0; x < m; x++)
            	for (int y = 0; y < m; y++)
                	field[x+1][y+1] = d[offset + x][y];
                    
        	for (int x = 0; x < m + 2; x++)
            {
            	for (int y = 0; y < m + 2; y++)
                	printf("%c", field[x][y]);
            	printf("\n");
            }
        	return;
        }
    }
}
```

At 6:56, the above prints one of the mundane rooms surrounded by
an extra border of `#` around, just to make the algorithm for
finding the shortest path a bit easier.

```c
void solve1()
{
	int size = use_sample ? 5 : 19;
	int h = (5 + 2 * size);
	int nr_rooms = n / h;
	printf("%d %d  %d %d  %d\n", n, m, h, nr_rooms, nr_rooms * h);
    
	int lookup[128];
	for (int i = 0; i < 128; i++)
    	lookup[i] = -1;
	for (int i = 0; i < nr_rooms; i++)
    	lookup[(int)d[h * i][6]] = i;
	for (int i = 0; i < 128; i++)
    	if (lookup[i] != -1)
        	printf("%c:%d ", i, lookup[i]);
	printf("\n");

	for (int r = 0; r < nr_rooms; r++)
    {
    	for (int k = 0; k < 4; k++)
        {
        	char field[21][21];
            //int dist[21][21];
        	for (int x = 0; x < m + 2; x++)
            	for (int y = 0; y < m + 2; y++)
                {
                	field[x][y] = '#';
                    //dist[x][y] = 10000;
                }
        	int offset = 3 + m + r * h;
        	for (int x = 0; x < m; x++)
            	for (int y = 0; y < m; y++)
                	field[x+1][y+1] = d[offset + x][y];
                    
            //for (int x = 0; x < m + 2; x++)
            //{
            //	for (int y = 0; y < m + 2; y++)
            //    	printf("%c", field[x][y]);
            //	printf("\n");
            //}
        	if (k == 0) printf("%c", field[1][1 + m/2]);
        	if (k == 1) printf("%c", field[m][1 + m/2]);
        	if (k == 2) printf("%c", field[1 + m/2][1]);
        	if (k == 3) printf("%c", field[1 + m/2][m]);
            //return;
        }
    }
}
```

At 7:00, the above prints a line of `.` characters just to make
sure that I have the correct coordinates of the 'openings' on the side.

```c
void solve1()
{
	int size = strlen(d[2]);
	int h = (5 + 2 * size);
	int nr_rooms = (n + 2) / h;
	printf("%d %d  %d %d  %d\n", n, size, h, nr_rooms, nr_rooms * h);
    
	int lookup[128];
	for (int i = 0; i < 128; i++)
    	lookup[i] = -1;
	for (int i = 0; i < nr_rooms; i++)
    	lookup[(int)d[h * i][6]] = i;
	for (int i = 0; i < 128; i++)
    	if (lookup[i] != -1)
        	printf("%c:%d ", i, lookup[i]);
	printf("\n");

	for (int r = 0; r < nr_rooms; r++)
    {
    	for (int k = 0; k < 4; k++)
        {
        	char field[21][21];
        	int dist[21][21];
        	for (int x = 0; x < size + 2; x++)
            	for (int y = 0; y < size + 2; y++)
                {
                	field[x][y] = '#';
                	dist[x][y] = 10000;
                }
        	int offset = 3 + size + r * h;
        	for (int x = 0; x < size; x++)
            	for (int y = 0; y < size; y++)
                	field[x+1][y+1] = d[offset + x][y];
                    
            //for (int x = 0; x < size + 2; x++)
            //{
            //	for (int y = 0; y < size + 2; y++)
            //    	printf("%c", field[x][y]);
            //	printf("\n");
            //}
        	if (k == 0) dist[1][1 + size/2] = 0;
        	if (k == 1) dist[size][1 + size/2] = 0;
        	if (k == 2) dist[1 + size/2][1] = 0;
        	if (k == 3) dist[1 + size/2][size] = 0;
            
        	for (bool more = TRUE; more;)
            {
            	more = FALSE;
            	for (int x = 1; x < size+1; x++)
                	for (int y = 1; y < size+1; y++)
                    	if (field[x][y] == '.')
                        {
                        	int min = dist[x][y];
                        	int v;
                        	v = dist[x+1][y] + 1; if (v < min) { min = v; more = TRUE; }  
                        	v = dist[x-1][y] + 1; if (v < min) { min = v; more = TRUE; }  
                        	v = dist[x][y+1] + 1; if (v < min) { min = v; more = TRUE; }  
                        	v = dist[x][y-1] + 1; if (v < min) { min = v; more = TRUE; }
                        	dist[x][y] = min;
                        }
            }
        	printf("%7d %7d %7d %7d\n",
            	dist[1][1 + size/2],
            	dist[size][1 + size/2],
            	dist[1 + size/2][1],
            	dist[1 + size/2][size]);
        }
    	printf("\n");
    }
}

bool use_sample = TRUE;

```

At 7:19, the above prints the minimal distance between all the exits (or 10000)
if there is no connection. The order of the exists in the rows and columns is
left, right, top, and bottom. All the distances are calculated twice.

```c
void solve1()
{
	int size = strlen(d[2]);
	int h = (5 + 2 * size);
	int nr_rooms = (n + 2) / h;
	printf("%d %d  %d %d  %d\n", n, size, h, nr_rooms, nr_rooms * h);
    
	int lookup[128];
	for (int i = 0; i < 128; i++)
    	lookup[i] = -1;
	for (int i = 0; i < nr_rooms; i++)
    	lookup[(int)d[h * i][6]] = i;
	for (int i = 0; i < 128; i++)
    	if (lookup[i] != -1)
        	printf("%c:%d ", i, lookup[i]);
	printf("\n");

	for (int r = 0; r < nr_rooms; r++)
    {
    	for (int k = 0; k < 4; k++)
        {
        	char field[21][21];
        	int dist[21][21];
        	for (int x = 0; x < size + 2; x++)
            	for (int y = 0; y < size + 2; y++)
                {
                	field[x][y] = '#';
                	dist[x][y] = 10000;
                }
        	int offset = 3 + size + r * h;
        	for (int x = 0; x < size; x++)
            	for (int y = 0; y < size; y++)
                	field[x+1][y+1] = d[offset + x][y];
                    
            //for (int x = 0; x < size + 2; x++)
            //{
            //	for (int y = 0; y < size + 2; y++)
            //    	printf("%c", field[x][y]);
            //	printf("\n");
            //}
        	if (k == 0) dist[1][1 + size/2] = 0;
        	if (k == 1) dist[size][1 + size/2] = 0;
        	if (k == 2) dist[1 + size/2][1] = 0;
        	if (k == 3) dist[1 + size/2][size] = 0;
            
        	for (bool more = TRUE; more;)
            {
            	more = FALSE;
            	for (int x = 1; x < size+1; x++)
                	for (int y = 1; y < size+1; y++)
                    	if (field[x][y] == '.')
                        {
                        	int min = dist[x][y];
                        	int v;
                        	v = dist[x+1][y] + 1; if (v < min) { min = v; more = TRUE; }  
                        	v = dist[x-1][y] + 1; if (v < min) { min = v; more = TRUE; }  
                        	v = dist[x][y+1] + 1; if (v < min) { min = v; more = TRUE; }  
                        	v = dist[x][y-1] + 1; if (v < min) { min = v; more = TRUE; }
                        	dist[x][y] = min;
                        }
            }
        	mundane[r][k][0] = 1 + dist[1][1 + size/2];
        	mundane[r][k][1] = 1 + dist[size][1 + size/2];
        	mundane[r][k][2] = 1 + dist[1 + size/2][1];
        	mundane[r][k][3] = 1 + dist[1 + size/2][size];
        }
    	for (int i = 0; i < 4; i++)
        {
        	for (int j = 0; j < 4; j++)
            	printf("%7lld", mundane[r][i][j]);
        	printf("\n");
        }
    	printf("\n");
    }
    
	int room_nr = lookup['T'];
    
	for (int l = 0; l < 1; l++)
    {
        //int dh[22][22];
        //int dv[22][22];
        //for (int x = 0; x < 22; x++)
        //	for (int y = 0; y < 22; y++)
        //    	dh[x][y] = dv[x][y] = 10000;
        //dh[0][l] = 0;
        
    	for (bool more = TRUE; more;)
        {
        	more = FALSE;
        	for (int y = 0; y < size; y++)
            {
            	for (int x = 0; x < size; x++)
                	printf("%c", d[h * room_nr + 2 + y][x]);
            	printf("\n");
            }
            
        }
    	printf("%d\n", l);
    }
}

```

At 7:47, the above stores the results in the `mundane` array (with one 
added) and prints this array. Furthermore, it also prints one of the
'recursive' arrays, just to make sure I did not make a one off error
in retrieving it from input.

```c
void solve1()
{
	int size = strlen(d[2]);
	int h = (5 + 2 * size);
	int nr_rooms = (n + 2) / h;
	printf("%d %d  %d %d  %d\n", n, size, h, nr_rooms, nr_rooms * h);
    
	int lookup[128];
	for (int i = 0; i < 128; i++)
    	lookup[i] = -1;
	for (int i = 0; i < nr_rooms; i++)
    	lookup[(int)d[h * i][6]] = i;
	for (int i = 0; i < 128; i++)
    	if (lookup[i] != -1)
        	printf("%c:%d ", i, lookup[i]);
	printf("\n");

	for (int r = 0; r < nr_rooms; r++)
    {
    	for (int k = 0; k < 4; k++)
        {
        	char field[21][21];
        	int dist[21][21];
        	for (int x = 0; x < size + 2; x++)
            	for (int y = 0; y < size + 2; y++)
                {
                	field[x][y] = '#';
                	dist[x][y] = 10000;
                }
        	int offset = 3 + size + r * h;
        	for (int x = 0; x < size; x++)
            	for (int y = 0; y < size; y++)
                	field[x+1][y+1] = d[offset + x][y];
                    
            //for (int x = 0; x < size + 2; x++)
            //{
            //	for (int y = 0; y < size + 2; y++)
            //    	printf("%c", field[x][y]);
            //	printf("\n");
            //}
        	if (k == 0) dist[1][1 + size/2] = 0;
        	if (k == 1) dist[size][1 + size/2] = 0;
        	if (k == 2) dist[1 + size/2][1] = 0;
        	if (k == 3) dist[1 + size/2][size] = 0;
            
        	for (bool more = TRUE; more;)
            {
            	more = FALSE;
            	for (int x = 1; x < size+1; x++)
                	for (int y = 1; y < size+1; y++)
                    	if (field[x][y] == '.')
                        {
                        	int min = dist[x][y];
                        	int v;
                        	v = dist[x+1][y] + 1; if (v < min) { min = v; more = TRUE; }  
                        	v = dist[x-1][y] + 1; if (v < min) { min = v; more = TRUE; }  
                        	v = dist[x][y+1] + 1; if (v < min) { min = v; more = TRUE; }  
                        	v = dist[x][y-1] + 1; if (v < min) { min = v; more = TRUE; }
                        	dist[x][y] = min;
                        }
            }
        	mundane[r][k][0] = 1 + dist[1][1 + size/2];
        	mundane[r][k][1] = 1 + dist[size][1 + size/2];
        	mundane[r][k][2] = 1 + dist[1 + size/2][1];
        	mundane[r][k][3] = 1 + dist[1 + size/2][size];
        }
    	for (int i = 0; i < 4; i++)
        {
        	for (int j = 0; j < 4; j++)
            	printf("%7lld", mundane[r][i][j]);
        	printf("\n");
        }
    	printf("\n");
    }
    
	for (int room_nr = 0; room_nr < nr_rooms; room_nr++)
    {
    	printf("----\n");
        //for (int l = 0; l < size; l++)
    	int l = size/2;
        {
        	int dh[22][22];
        	int dv[22][22];
        	for (int x = 0; x < 22; x++)
            	for (int y = 0; y < 22; y++)
                	dh[x][y] = dv[x][y] = 10000;
        	dh[0][l] = 0;
            
        	for (bool more = TRUE; more;)
            {
            	more = FALSE;
            	for (int y = 0; y < size; y++)
                	for (int x = 0; x < size; x++)
                    {
                    	int or = lookup[(int)d[h * room_nr + 2 + y][x]];
                    	for (int f = 0; f < 4; f++)
                        	for (int t = 0; t < 4; t++)
                            	if (f != t)
                                {
                                	if (mundane[or][t][f] < 10000)
                                    {
                                    	int *df = f == 2 ? &dv[x][y]
                                                : f == 3 ? &dv[x][y+1]
                                                : f == 0 ? &dh[x][y]
                                                :          &dh[x+1][y]; 
                                    	int *dt = t == 2 ? &dv[x][y]
                                                : t == 3 ? &dv[x][y+1]
                                                : t == 0 ? &dh[x][y]
                                                :          &dh[x+1][y]; 
                                    	if (*df + mundane[or][t][f] < *dt)
                                        {
                                        	more = TRUE;
                                            *dt = mundane[or][t][f] + *df;
                                        }
                                    }
                                }
                    }
            }
    
        	for (int x = 0; x < size; x++)
            	if (dv[x][0] == 10000)
                	printf("          ");
            	else
                	printf("     %3d  ", dv[x][0]);
        	printf("\n");
        	for (int y = 0; y < size; y++)
            {
            	for (int x = 0; x < size; x++)
                {
                	if (dh[x][y] == 10000)
                    	printf("     ");
                	else
                    	printf("%3d  ", dh[x][y]);
                	printf("  %c  ", d[h * room_nr + 2 + y][x]);
                }
            	if (dh[size][y] == 10000)
                	printf("     ");
            	else printf("%3d  ", dh[size][y]);
            	printf("\n");
            	for (int x = 0; x < size; x++)
                	if (dv[x][y+1] == 10000)
                    	printf("          ");
                	else
                    	printf("     %3d  ", dv[x][y+1]);
            	printf("\n");
            }
        	printf("\n");
        }
    }
}

bool use_sample = TRUE;

```

At 8:59, that prints the number 41 (for the sample input) on the right
side for 'T'. Does that match with 40? For my puzzle input, it seems
not to return 0 for all types of rooms. I submitted 0, but that was
not correct. Below the first expansion of the sample input is given
but with extra rows and columns to show the different rooms. I used
this to verify the numbers printed in the output.

```
##.## ##.## ##.## ##.## ##.##
###.# #..## ##..# ##..# ###.#
..#.. ..#.. ..#.. ..#.. ..#..
#.### ##..# #..## #..## #.###
##.## ##.## ##.## ##.## ##.##

##.## ##.## ##.## ##.## ##.##
#..## ###.# #..## ###.# ##..#
..#.. ..#.. ..#.. ..#.. ..#..
##..# #.### ##..# #.### #..##
##.## ##.## ##.## ##.## ##.##

##.## ##.## ##.## ##.## ##.##
##..# ##..# ##..# #..## ##..#
SO#OO OO#OO OO#.. ..#OO OO#OO
#OOO# #OOO# #OO## ##OO# #OOO#
##.## ##.## ##O## ##O## ##.##

##.## ##.## ##O## ##O## ##.##
##..# ##..# ##OO# #OO## ###.#
..#.. ..#.. ..#OO OO#.. ..#..
#..## #..## #..## ##..# #.###
##.## ##.## ##.## ##.## ##.##

##.## ##.## ##.## ##.## ##.##
###.# ###.# ##..# ###.# ##..#
..#.. ..#.. ..#.. ..#.. ..#..
#.### #.### #..## #.### #..##
##.## ##.## ##.## ##.## ##.##
``` 

I have some other responsibilties to care for now.

At 13:05, I continued.

```c
void solve1()
{
	int size = strlen(d[2]);
	int h = (5 + 2 * size);
	int nr_rooms = (n + 2) / h;
	printf("%d %d  %d %d  %d\n", n, size, h, nr_rooms, nr_rooms * h);
    
	int lookup[128];
	for (int i = 0; i < 128; i++)
    	lookup[i] = -1;
	for (int i = 0; i < nr_rooms; i++)
    	lookup[(int)d[h * i][6]] = i;
	for (int i = 0; i < 128; i++)
    	if (lookup[i] != -1)
        	printf("%c:%d ", i, lookup[i]);
	printf("\n");

	for (int r = 0; r < nr_rooms; r++)
    {
    	for (int k = 0; k < 4; k++)
        {
        	char field[21][21];
        	int dist[21][21];
        	for (int x = 0; x < size + 2; x++)
            	for (int y = 0; y < size + 2; y++)
                {
                	field[x][y] = '#';
                	dist[x][y] = 10000;
                }
        	int offset = 3 + size + r * h;
        	for (int x = 0; x < size; x++)
            	for (int y = 0; y < size; y++)
                	field[x+1][y+1] = d[offset + y][x];
                    
            //for (int x = 0; x < size + 2; x++)
            //{
            //	for (int y = 0; y < size + 2; y++)
            //    	printf("%c", field[x][y]);
            //	printf("\n");
            //}
        	if (k == 0) dist[1][1 + size/2] = 0;
        	if (k == 1) dist[size][1 + size/2] = 0;
        	if (k == 2) dist[1 + size/2][1] = 0;
        	if (k == 3) dist[1 + size/2][size] = 0;
            
        	for (bool more = TRUE; more;)
            {
            	more = FALSE;
            	for (int x = 1; x < size+1; x++)
                	for (int y = 1; y < size+1; y++)
                    	if (field[x][y] == '.')
                        {
                        	int min = dist[x][y];
                        	int v;
                        	v = dist[x+1][y] + 1; if (v < min) { min = v; more = TRUE; }  
                        	v = dist[x-1][y] + 1; if (v < min) { min = v; more = TRUE; }  
                        	v = dist[x][y+1] + 1; if (v < min) { min = v; more = TRUE; }  
                        	v = dist[x][y-1] + 1; if (v < min) { min = v; more = TRUE; }
                        	dist[x][y] = min;
                        }
            }
        	mundane[r][k][0] = 1 + dist[1][1 + size/2];
        	mundane[r][k][1] = 1 + dist[size][1 + size/2];
        	mundane[r][k][2] = 1 + dist[1 + size/2][1];
        	mundane[r][k][3] = 1 + dist[1 + size/2][size];
        }
    	for (int i = 0; i < 4; i++)
        {
        	for (int j = 0; j < 4; j++)
            	printf("%7lld", mundane[r][i][j]);
        	printf("\n");
        }
    	printf("\n");
    }
    
	num_t cur[40][4][4];
	for (int r =  0; r < nr_rooms; r++)
    	for (int i = 0; i < 4; i++)
        	for (int j = 0; j < 4; j++)
            	cur[r][i][j] = mundane[r][i][j] >= 10000 ? -1 : mundane[r][i][j];

	for (int loop = 0; loop < 8; loop++)
    {
    	printf("----\n");
    	printf("loop = %d\n", loop);
        
    	num_t next[40][4][4];

    	for (int r = 0; r < nr_rooms; r++)
        	for (int k = 0; k < 4; k++)
            {
            	int dh[22][22];
            	int dv[22][22];
            	for (int x = 0; x < 22; x++)
                	for (int y = 0; y < 22; y++)
                    	dh[x][y] = dv[x][y] = -1;
            	if (k == 0) dh[0][size/2] = 0;
            	if (k == 1) dh[size][size/2] = 0;
            	if (k == 2) dv[size/2][0] = 0;
            	if (k == 3) dv[size/2][size] = 0;
                
            	for (bool more = TRUE; more;)
                {
                	more = FALSE;
                	for (int y = 0; y < size; y++)
                    	for (int x = 0; x < size; x++)
                        {
                        	int or = lookup[(int)d[h * r + 2 + y][x]];
                        	for (int f = 0; f < 4; f++)
                            {
                            	int *df = f == 0 ? &dh[x][y]
                                        : f == 1 ? &dh[x+1][y]
                                        : f == 2 ? &dv[x][y]
                                        :          &dv[x][y+1];
                            	if (*df != -1) 
                                	for (int t = 0; t < 4; t++)
                                    	if (f != t)
                                        {
                                        	int *dt = t == 0 ? &dh[x][y]
                                                    : t == 1 ? &dh[x+1][y]
                                                    : t == 2 ? &dv[x][y]
                                                    :          &dv[x][y+1];
                                        	num_t v = cur[or][t][f];
                                        	if (v != -1 && (*dt == -1 || v + *df < *dt))
                                            {
                                            	more = TRUE;
                                                *dt = v + *df;
                                            }
                                        }
                            }
                        }
                }
            	next[r][k][0] = dh[0][size/2];
            	next[r][k][1] = dh[size][size/2];
            	next[r][k][2] = dv[size/2][0];
            	next[r][k][3] = dv[size/2][size];

/*        
            	for (int x = 0; x < size; x++)
                	if (dv[x][0] == -1)
                    	printf("          ");
                	else
                    	printf("     %3d  ", dv[x][0]);
            	printf("\n");
            	for (int y = 0; y < size; y++)
                {
                	for (int x = 0; x < size; x++)
                    {
                    	if (dh[x][y] == -1)
                        	printf("     ");
                    	else
                        	printf("%3d  ", dh[x][y]);
                    	printf("  %c  ", d[h * room_nr + 2 + y][x]);
                    }
                	if (dh[size][y] == -1)
                    	printf("     ");
                	else printf("%3d  ", dh[size][y]);
                	printf("\n");
                	for (int x = 0; x < size; x++)
                    	if (dv[x][y+1] == -1)
                        	printf("          ");
                    	else
                        	printf("     %3d  ", dv[x][y+1]);
                	printf("\n");
                }
            	printf("\n");
*/
            }
    	for (int r =  0; r < nr_rooms; r++)
        	for (int i = 0; i < 4; i++)
            	for (int j = 0; j < 4; j++)
                	cur[r][i][j] = next[r][i][j] == -1 ? -1 : next[r][i][j] - 1;
    
    	for (int r =  0; r < nr_rooms; r++)
        {
        	for (int i = 0; i < 4; i++)
            {
            	for (int j = 0; j < 4; j++)
                	printf("%3lld", cur[r][i][j]);
            	printf("\n");
            }
        	printf("\n");
        }
    }    
}
```

At 13:58, there seems to some one off error somewhere.

```c
void solve1()
{
	int size = strlen(d[2]);
	int h = (5 + 2 * size);
	int nr_rooms = (n + 2) / h;
	printf("%d %d  %d %d  %d\n", n, size, h, nr_rooms, nr_rooms * h);
    
	int lookup[128];
	for (int i = 0; i < 128; i++)
    	lookup[i] = -1;
	for (int i = 0; i < nr_rooms; i++)
    	lookup[(int)d[h * i][6]] = i;
	for (int i = 0; i < 128; i++)
    	if (lookup[i] != -1)
        	printf("%c:%d ", i, lookup[i]);
	printf("\n");

	for (int r = 0; r < nr_rooms; r++)
    {
    	for (int k = 0; k < 4; k++)
        {
        	char field[21][21];
        	int dist[21][21];
        	for (int x = 0; x < size + 2; x++)
            	for (int y = 0; y < size + 2; y++)
                {
                	field[x][y] = '#';
                	dist[x][y] = 10000;
                }
        	int offset = 3 + size + r * h;
        	for (int x = 0; x < size; x++)
            	for (int y = 0; y < size; y++)
                	field[x+1][y+1] = d[offset + y][x];
                    
        	if (k == 0) dist[1][1 + size/2] = 0;
        	if (k == 1) dist[size][1 + size/2] = 0;
        	if (k == 2) dist[1 + size/2][1] = 0;
        	if (k == 3) dist[1 + size/2][size] = 0;
            
        	for (bool more = TRUE; more;)
            {
            	more = FALSE;
            	for (int x = 1; x < size+1; x++)
                	for (int y = 1; y < size+1; y++)
                    	if (field[x][y] == '.')
                        {
                        	int min = dist[x][y];
                        	int v;
                        	v = dist[x+1][y] + 1; if (v < min) { min = v; more = TRUE; }  
                        	v = dist[x-1][y] + 1; if (v < min) { min = v; more = TRUE; }  
                        	v = dist[x][y+1] + 1; if (v < min) { min = v; more = TRUE; }  
                        	v = dist[x][y-1] + 1; if (v < min) { min = v; more = TRUE; }
                        	dist[x][y] = min;
                        }
            }
        	mundane[r][k][0] = 1 + dist[1][1 + size/2];
        	mundane[r][k][1] = 1 + dist[size][1 + size/2];
        	mundane[r][k][2] = 1 + dist[1 + size/2][1];
        	mundane[r][k][3] = 1 + dist[1 + size/2][size];
        }
    	for (int i = 0; i < 4; i++)
        {
        	for (int j = 0; j < 4; j++)
            	printf("%7lld", mundane[r][i][j]);
        	printf("\n");
        }
    	printf("\n");
    }
    
	num_t cur[40][4][4];
	for (int r =  0; r < nr_rooms; r++)
    	for (int i = 0; i < 4; i++)
        	for (int j = 0; j < 4; j++)
            	cur[r][i][j] = mundane[r][i][j] >= 10000 ? -1 : mundane[r][i][j] - 1;

	for (int r =  0; r < nr_rooms; r++)
    {
    	for (int i = 0; i < 4; i++)
        {
        	for (int j = 0; j < 4; j++)
            	printf("%3lld", cur[r][i][j]);
        	printf("\n");
        }
    	printf("\n");
    }

	for (int loop = 0; loop <= 8; loop++)
    {
    	printf("----\n");
    	printf("loop = %d\n", loop);
        
    	num_t next[40][4][4];

    	for (int r = 0; r < nr_rooms; r++)
        	for (int k = 0; k < 4; k++)
            {
            	num_t dh[22][22];
            	num_t dv[22][22];
            	for (int x = 0; x < 22; x++)
                	for (int y = 0; y < 22; y++)
                    	dh[x][y] = dv[x][y] = -1;
            	if (k == 0) dh[0][size/2] = 0;
            	if (k == 1) dh[size][size/2] = 0;
            	if (k == 2) dv[size/2][0] = 0;
            	if (k == 3) dv[size/2][size] = 0;
                
            	for (bool more = TRUE; more;)
                {
                	more = FALSE;
                	for (int y = 0; y < size; y++)
                    	for (int x = 0; x < size; x++)
                        {
                        	int or = lookup[(int)d[h * r + 2 + y][x]];
                        	for (int f = 0; f < 4; f++)
                            {
                            	num_t *df = f == 0 ? &dh[x][y]
                                          : f == 1 ? &dh[x+1][y]
                                          : f == 2 ? &dv[x][y]
                                          :          &dv[x][y+1];
                            	if (*df != -1) 
                                	for (int t = 0; t < 4; t++)
                                    	if (f != t)
                                        {
                                        	num_t *dt = t == 0 ? &dh[x][y]
                                                      : t == 1 ? &dh[x+1][y]
                                                      : t == 2 ? &dv[x][y]
                                                      :          &dv[x][y+1];
                                        	num_t v = cur[or][t][f];
                                        	if (v != -1 && (*dt == -1 || v + *df + 1 < *dt))
                                            {
                                            	more = TRUE;
                                                *dt = v + *df + 1;
                                            }
                                        }
                            }
                        }
                }
            	next[r][k][0] = dh[0][size/2];
            	next[r][k][1] = dh[size][size/2];
            	next[r][k][2] = dv[size/2][0];
            	next[r][k][3] = dv[size/2][size];
            }
    	for (int r =  0; r < nr_rooms; r++)
        	for (int i = 0; i < 4; i++)
            	for (int j = 0; j < 4; j++)
                	cur[r][i][j] = next[r][i][j] == -1 ? -1 : next[r][i][j] - 1;
    
    	for (int r =  0; r < nr_rooms; r++)
        {
        	for (int i = 0; i < 4; i++)
            {
            	for (int j = 0; j < 4; j++)
                	printf(" %lld", cur[r][i][j]);
            	printf("\n");
            }
        	printf("\n");
        }

    }
    
	int t_r = lookup['T'];
	printf("\n%lld\n", cur[t_r][0][1]);
}

bool use_sample = FALSE;
```

At 14:20:46, I submitted the correct answer with the above code.
After it had returned the correct answer for the sample, I still
had to change some `int` into `num_t` to make it work.

### Second part of the puzzle.

```c
void solve2()
{
}

```

### Executing this page

The command to process this markdown file, is:
```
../IParse/software/MarkDownC Std.md Day12.md >day12.c; gcc -g -Wall day12.c -o day12; ./day12
```
I run the bash file [`runOnSave.sh`](runOnSave.sh) with `12` as the argument,
which everytime when I save this file, runs the above command and shows the
result or the first compile errors, if there are any.

The C file that is compiled is [day12.c](day12.c).



