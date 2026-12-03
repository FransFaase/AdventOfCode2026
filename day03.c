// This is generated with MarkDownC 0.1 of December 1, 2025.
// from the files:
// - Std.md
// - Day03.md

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
#line 76 "Day03.md"
bool use_sample =FALSE ;
#line 173 "Day03.md"
int add[141][141];
int used[141][141];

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
#line 78 "Day03.md"
void solve1();
#line 153 "Day03.md"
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
    solve2();
#line 179 "Day03.md"
    for( int steps =0;  steps < 100; steps++)
    {
        for( int i =0;  i < n; i++)
            for( int j =0;  j < m; j++)
                add[i][j] = 0;


        for( int i =0;  i < n; i++)
            for( int j =0;  j < m; j++)
                for( int k =1;  i + k < n && j + k < m; k++)
                    for( int l =0;  l < k; l++)
                        if( (d[i+l][j] == '#') + (d[i+k][j+l] == '#') + (d[i+k-l][j+k] == '#') + (d[i][j+k-l] == '#') == 3)
                        {
                            add[i+l][j]++;
                            add[i+k][j+l]++;
                            add[i+k-l][j+k]++;
                            add[i][j+k-l]++;}


        int highest =0 ;
        int nr_highest =0 ;
        for( int i =0;  i < n; i++)
            for( int j =0;  j < m; j++)
                if( d[i][j] == '.' && add[i][j] >= highest)
                {
                    if( add[i][j] > highest)
                    {
                        highest = add[i][j];
                        nr_highest = 1;}

                    else
                        nr_highest++
#line 209 "Day03.md"
                    ;}


        printf("highest = %d, nr = %d\n", highest, nr_highest);


        int best_add_i =- 1;
        int best_add_j =- 1;
        int best_remove_i =- 1;
        int best_remove_j =- 1;
        int improvement =0 ;

        for( int it =0;  it < n; it++)
            for( int jt =0;  jt < m; jt++)
                if( d[it][jt] == '.' && add[it][jt] == highest)
                {

                    d[it][jt] = '#';

                    for( int i =0;  i < n; i++)
                        for( int j =0;  j < m; j++)
                            add[i][j] = 0;


                    for( int i =0;  i < n; i++)
                        for( int j =0;  j < m; j++)
                            for( int k =1;  i + k < n && j + k < m; k++)
                                for( int l =0;  l < k; l++)
                                    if( d[i+l][j] == '#' && d[i+k][j+l] == '#' && d[i+k-l][j+k] == '#'&& d[i][j+k-l] == '#')
                                    {
                                        used[i+l][j]++;
                                        used[i+k][j+l]++;
                                        used[i+k-l][j+k]++;
                                        used[i][j+k-l]++;}

                    int removable =0 ;
                    int rem_i, rem_j;
                    for( int i =0;  i < n; i++)
                        for( int j =0;  j < m; j++)
                            if( d[i][j] == '#' && used[i][j] == 0)
                            {
                                removable++;
                                rem_i = i;
                                rem_j = j;}

                    if( removable > improvement)
                    {
                        best_add_i = it;
                        best_add_j = jt;
                        best_remove_i = rem_i;
                        best_remove_j = rem_j;
                        improvement = removable;}}


        if( improvement == 0)
            break;

        printf("move %d,%d to %d,%d\n", best_remove_i, best_remove_j, best_add_i, best_add_j);
        d[best_remove_i][best_remove_j] = '.';
        d[best_add_i][best_add_j] = '#';

        solve2();}}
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
#line 78 "Day03.md"
void solve1()
{
    printf("%d, %d\n", n, m);
    long count =0 ;
    for( int i =0;  i < n; i++)
        for( int j =0;  j < m; j++)
            if( d[i][j] == '#')
                for( int k =1;  i + k < n && j + k < m; k++)
                    if( d[i+k][j] == '#' && d[i][j+k] == '#' && d[i+k][j+k] == '#')
                    {
                        printf("%3d,%3d %3d,%3d\n", i, j, i+k, j+k);
                        count++;}

    printf("%ld\n", count);}
#line 153 "Day03.md"
void solve2()
{
    long count =0 ;
    for( int i =0;  i < n; i++)
        for( int j =0;  j < m; j++)
            for( int k =1;  i + k < n && j + k < m; k++)
                for( int l =0;  l < k; l++)
                    if( d[i+l][j] == '#' && d[i+k][j+l] == '#' && d[i+k-l][j+k] == '#' && d[i][j+k-l] == '#')
                        count++;
    printf("%ld\n", count);}

// *** others ***
