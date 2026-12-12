// This is generated with MarkDownC 0.1 of December 1, 2025.
// from the files:
// - Std.md
// - Day12.md

// *** includes ***

#line 6 "Std.md"
#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include <unistd.h>
#include <string.h>

// *** defines ***

#line 17 "Std.md"
#define FALSE 0
#define TRUE 1

// *** enum declarations ***


// *** typedefs ***

#line 15 "Std.md"
typedef long long num_t;
typedef int bool;
#line 25 "Std.md"
typedef char *char_p;

// *** struct declarations ***


// *** variable declarations ***


char **d;
int n;
int m;
#line 514 "Day12.md"
bool use_sample =TRUE ;
#line 71 "Day12.md"
num_t mundane[40][4][4];

// *** function forward declarations ***


#line 32 "Std.md"
void read_input(const char *day);
#line 82 "Std.md"
char dd(int i, int j);


void pre();
#line 89 "Std.md"
int main(int argc, char *argv[]);
#line 112 "Std.md"
bool is_digit(char c);

num_t parse_number(char **s);
#line 133 "Std.md"
num_t gcd(num_t a, num_t b);
#line 144 "Std.md"
num_t scm(num_t a, num_t b);
num_t num_t_abs(num_t a);
int num_t_sign(num_t a);
#line 153 "Std.md"
char *copy_str(char *s);
#line 363 "Day12.md"
void solve1();
#line 926 "Day12.md"
void solve2();

// *** functions ***


#line 32 "Std.md"
void read_input(const char *day)
{
    n = 0;
    m = 0;
    char filename[50];
    sprintf(filename, use_sample ? "day%s.txt":  "input/day%s.txt", day);
    FILE *f = fopen(filename, "r");
    if( f == 0)
    {
        printf("Cannot open file %s\n", filename);
        exit(1);}

    int fh = fileno(f);
    size_t length = lseek(fh, 0,  SEEK_END);
    lseek(fh, 0,  SEEK_SET);
    char *data =( char*)malloc(length);
    length = read(fh, data, length);
    fclose(f);
    if( length == 0)
    {
        printf("File %s is empty\n", filename);
        exit(1);}
#line 57 "Std.md"
    for( int i =0;  i < length; i++)
        if( data[i] == '\n')
            n++;

    d = (char**)malloc(n * sizeof(char_p));
    char *s =data ;
    for( int i =0;  i < n; i++)
    {
        d[i] = s;

        int j =0  ;
        while( *s != '\n')
        {
            if( *s == '\r')
                *s = '\0';
               else
                   j++
#line 72 "Std.md"
               ;

            s++;}

        if( j > m)
            m = j;
        *s++ = '\0';}}
#line 82 "Std.md"
char dd(int i, int j) { return i >= 0 && i < n && j >= 0 && j < m ? d[i][j]:  ' ';}


void pre()
{}


int main(int argc, char *argv[])
{
    int len = strlen(argv[0]);
    if( len <= 2)
    {
        printf("Program name should be longer than two.\n");
        return 0;}


    pre();

    read_input(argv[0] + len - 2);

    solve1();
    solve2();}
#line 112 "Std.md"
bool is_digit(char c) { return '0' <= c && c <= '9';}

num_t parse_number(char **s)
{
    int sign =1 ;
    if( **s == '-')
    {
        sign = -1;
        (*s)++;}

    num_t value =0 ;
    for(; is_digit(**s); (*s)++)
        value = 10 * value + **s - '0';
    return sign * value;}
#line 133 "Std.md"
num_t gcd(num_t a, num_t b)
{
    while( a != 0)
    {
        num_t c = b%  a;
        b = a;
        a = c;}

    return b;}


num_t scm(num_t a, num_t b) { return a * (b / gcd(a, b));}
num_t num_t_abs(num_t a) { return a < 0 ? -a:  a;}
int num_t_sign(num_t a) { return a < 0 ? -1:  a > 0 ? 1:  0;}
#line 153 "Std.md"
char *copy_str(char *s)
{
    char *r =( char*)malloc(strlen(s) + 1);
    strcpy(r, s);
    return r;}
#line 363 "Day12.md"
void solve1()
{
    int size = strlen(d[2]);
    int h =( 5 + 2 * size);
    int nr_rooms = (n + 2)/  h;
    printf("%d %d  %d %d  %d\n", n, size, h, nr_rooms, nr_rooms * h);

    int lookup[128];
    for( int i =0;  i < 128; i++)
        lookup[i] = -1;
    for( int i =0;  i < nr_rooms; i++)
        lookup[(int)d[h * i][6]] = i;
    for( int i =0;  i < 128; i++)
        if( lookup[i] != -1)
            printf("%c:%d ", i, lookup[i]);
    printf("\n");

    for( int r =0;  r < nr_rooms; r++)
    {
        for( int k =0;  k < 4; k++)
        {
            char field[21][21];
            int dist[21][21];
            for( int x =0;  x < size + 2; x++)
                for( int y =0;  y < size + 2; y++)
                {
                    field[x][y] = '#';
                    dist[x][y] = 10000;}

            int offset = 3 + size+  r * h;
            for( int x =0;  x < size; x++)
                for( int y =0;  y < size; y++)
                    field[x+1][y+1] = d[offset + x][y];
#line 403 "Day12.md"
            if( k == 0) dist[1][1 + size/2] = 0;
            if( k == 1) dist[size][1 + size/2] = 0;
            if( k == 2) dist[1 + size/2][1] = 0;
            if( k == 3) dist[1 + size/2][size] = 0;

            for( bool more =TRUE;  more;)
            {
                more = FALSE;
                for( int x =1;  x < size+1; x++)
                    for( int y =1;  y < size+1; y++)
                        if( field[x][y] == '.')
                        {
                            int min = dist[x][y];
                            int v;
                            v = dist[x+1][y] + 1; if( v < min) { min = v; more = TRUE;}
                            v = dist[x-1][y] + 1; if( v < min) { min = v; more = TRUE;}
                            v = dist[x][y+1] + 1; if( v < min) { min = v; more = TRUE;}
                            v = dist[x][y-1] + 1; if( v < min) { min = v; more = TRUE;}
                            dist[x][y] = min;}}


            mundane[r][k][0] = 1 + dist[1][1 + size/2];
            mundane[r][k][1] = 1 + dist[size][1 + size/2];
            mundane[r][k][2] = 1 + dist[1 + size/2][1];
            mundane[r][k][3] = 1 + dist[1 + size/2][size];}

        for( int i =0;  i < 4; i++)
        {
            for( int j =0;  j < 4; j++)
                printf("%7lld", mundane[r][i][j]);
            printf("\n");}

        printf("\n");}


    for( int room_nr =0;  room_nr < nr_rooms; room_nr++)
    {
        printf("----\n");

        int l = size/2;
        {
            int dh[22][22];
            int dv[22][22];
            for( int x =0;  x < 22; x++)
                for( int y =0;  y < 22; y++)
                    dh[x][y] = dv[x][y] = 10000;
            dh[0][l] = 0;

            for( bool more =TRUE;  more;)
            {
                more = FALSE;
                for( int y =0;  y < size; y++)
                    for( int x =0;  x < size; x++)
                    {
                        int or = lookup[(int)d[h * room_nr + 2 + y][x]];
                        for( int f =0;  f < 4; f++)
                            for( int t =0;  t < 4; t++)
                                if( f != t)
                                {
                                    if( mundane[or][t][f] < 10000)
                                    {
                                        int *df = f == 2?  &dv[x][y]:
                                                  f == 3 ? &dv[x][y+1]:
                                                  f == 0 ? &dh[x][y]:
                                                           &dh[x+1][y];
                                        int *dt = t == 2?  &dv[x][y]:
                                                  t == 3 ? &dv[x][y+1]:
                                                  t == 0 ? &dh[x][y]:
                                                           &dh[x+1][y];
                                        if( *df + mundane[or][t][f] < *dt)
                                        {
                                            more = TRUE;
                                            *dt = mundane[or][t][f] + *df;}}}}}
#line 482 "Day12.md"
            for( int x =0;  x < size; x++)
                if( dv[x][0] == 10000)
                    printf("          ");
                else
                    printf("     %3d  ", dv[x][0])
#line 485 "Day12.md"
                ;

            printf("\n");
            for( int y =0;  y < size; y++)
            {
                for( int x =0;  x < size; x++)
                {
                    if( dh[x][y] == 10000)
                        printf("     ");
                    else
                        printf("%3d  ", dh[x][y])
#line 494 "Day12.md"
                    ;

                    printf("  %c  ", d[h * room_nr + 2 + y][x]);}

                if( dh[size][y] == 10000)
                    printf("     ");
                else printf("%3d  ", dh[size][y]);
                printf("\n");
                for( int x =0;  x < size; x++)
                    if( dv[x][y+1] == 10000)
                        printf("          ");
                    else
                        printf("     %3d  ", dv[x][y+1])
#line 505 "Day12.md"
                    ;

                printf("\n");}

            printf("\n");}}}
#line 926 "Day12.md"
void solve2()
{}

// *** others ***
