// This is generated with MarkDownC 0.1 of December 1, 2025.
// from the files:
// - Std.md
// - Day08.md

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
#line 398 "Day08.md"
bool use_sample =FALSE ;
#line 12 "Day08.md"
char passw[2000];
#line 253 "Day08.md"
char passw2[10000];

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
#line 225 "Day08.md"
void solve1();
#line 439 "Day08.md"
void solve2();
#line 415 "Day08.md"
num_t isqrt(num_t v);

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
#line 225 "Day08.md"
void solve1()
{
    strcpy(passw, strstr(d[0], ": ") + 2);
    char *s = strstr(d[1], ": ")+  2;
    int start = parse_number(&s);
    s = strstr(d[2], ": ") + 2;
    int length = parse_number(&s);

    printf("'%s' %d %d\n", passw, start, length);
    printf("%d %d\n", n, m);

    int l = strlen(passw);
    int j =l ;
    int step =1 ;
    while( l < start + length)
    {
        for( int k =0;  k < step; k++)
            passw[j++] = passw[2*step - k - 2];
        passw[j] = '\0';
        l += step;
        step++;}


    for( int a =0;  a < length; a++)
        printf("%c", passw[start - 1 + a]);
    printf("\n");}
#line 439 "Day08.md"
void solve2()
{
    printf("\n");

    strcpy(passw, strstr(d[0], ": ") + 2);
    char *s = strstr(d[1], ": ")+  2;
    num_t start = parse_number(&s)+  100000000000000 ;
    s = strstr(d[2], ": ") + 2;
    num_t length = parse_number(&s);
    num_t passw_len = strlen(passw);

    for( num_t i =0;  i < length; i++)
    {
        num_t j = start + i-  1;
        while( j >= passw_len)
        {
            num_t s = (isqrt(8*(j - passw_len) + 1) - 1)/2;
            num_t p = passw_len+  s*(s + 1)/2;
            j = 2 * s - (j - p);}

        printf("%c", passw[j]);}

    printf("\n");}
#line 415 "Day08.md"
num_t isqrt(num_t v)
{
    num_t d =1 ;
    while( v >= d)
        d <<= 2;
    d >>= 2;

    num_t result =0 ;
    for(;  d != 0; d >>= 2)
    {
        if( v >= result + d)
        {
            v -= result + d;
            result += 2*d;}

        result >>= 1;}

    return result;}

// *** others ***
