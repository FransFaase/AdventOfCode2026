// This is generated with MarkDownC 0.1 of December 1, 2025.
// from the files:
// - Std.md
// - Day01.md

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
bool use_sample =FALSE ;

// *** function forward declarations ***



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
#line 101 "Day01.md"
void solve1();
#line 157 "Day01.md"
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
#line 101 "Day01.md"
void solve1()
{
    int count[1000];
    for( int i =0;  i < 1000; i++)
        count[i] = 0;

    for( int i =0;  i < n; i++)
    {
        char *s = d[i];
        int nr = parse_number(&s);
        printf("%d ", nr);
        count[nr]++;}


    long highest[3];
    long highest_i[3];
    int nr =0 ;
    for( int i =0;  i < 1000; i++)
    {
        int c = count[i];
        int hi =i ;
        for( int j =0;  j < nr; j++)
            if( c > highest[j])
            {
                int h = highest[j];
                highest[j] = c;
                c = h;
                h = highest_i[j];
                highest_i[j] = hi;
                hi = h;}


        if( nr < 3)
        {
            highest[nr] = c;
            highest_i[nr] = hi;
            nr++;}}
#line 141 "Day01.md"
    long result =1 ;
    for( int i =0;  i < nr; i++)
    {
        printf("%ld: %ld ", highest_i[i], highest[i]);
        result *= highest_i[i];}


    printf("%ld\n", result);}
#line 157 "Day01.md"
void solve2()
{
    int count[1000];
    for( int i =0;  i < 1000; i++)
        count[i] = 0;

    for( int i =0;  i < n; i++)
    {
        char *s = d[i];
        int nr = parse_number(&s);
        count[nr]++;}


    long lowest[3];
    long lowest_i[3];
    int nr =0 ;
    for( int i =0;  i < 1000; i++)
    {
        int c = count[i];
        if( c != 0)
        {
            int hi =i ;
            for( int j =0;  j < nr; j++)
                if( c < lowest[j])
                {
                    int h = lowest[j];
                    lowest[j] = c;
                    c = h;
                    h = lowest_i[j];
                    lowest_i[j] = hi;
                    hi = h;}


            if( nr < 3)
            {
                lowest[nr] = c;
                lowest_i[nr] = hi;
                nr++;}}}
#line 199 "Day01.md"
    long result =1 ;
    for( int i =0;  i < nr; i++)
    {
        printf("%ld: %ld ", lowest_i[i], lowest[i]);
        result *= lowest_i[i];}


    printf("%ld\n", result);}

// *** others ***
