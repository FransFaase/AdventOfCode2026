// This is generated with MarkDownC 0.1 of December 1, 2025.
// from the files:
// - Std.md
// - Day02.md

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
#line 111 "Day02.md"
int max =0 ;
char max_perm[7];
int min =10000 ;
char min_perm[7];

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
#line 9 "Day02.md"
void solve1();
#line 89 "Day02.md"
void solve2();
#line 127 "Day02.md"
void permutations(char *perm, int s);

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
#line 9 "Day02.md"
void solve1()
{
    const char *p ="roygbv" ;
    long pos =0 ;

    for( char *s = d[0]; *s != '\0'; s++)
    {
        pos++;
        while( p[pos % 6] != *s)
            pos++;}


    printf("%ld\n", pos);}
#line 89 "Day02.md"
void solve2()
{
    long pos =0 ;
    int last =0 ;
    for( int i =0;  i < 6; i++)
        for( char *s = d[0]; *s != '\0'; s++)
            if( *s == "rvbgyo"[i])
            {
                pos += 6 - (i - last);
                last = i;}

    printf("%ld\n", pos);
#line 120 "Day02.md"
    char perm[7] ="rvbgyo" ;
    permutations(perm, 0);

    printf("\n%s %d\n", min_perm, min);
    printf("%s %d\n", max_perm, max);}


void permutations(char *perm, int s)
{
    if( s == 5)
    {
        long pos =0 ;

        for( char *s = d[0]; *s != '\0'; s++)
        {
            pos++;
            while( perm[pos % 6] != *s)
                pos++;}


        printf("%s %ld\n", perm, pos);
        if( pos > max)
        {
            max = pos;
            strcpy(max_perm, perm);}

        if( pos < min)
        {
            min = pos;
            strcpy(min_perm, perm);}}


    else{

        char h1 = perm[s];
        for( int i = s+  1; i < 6; i++)
        {
            char h2 = perm[i];
            perm[s] = h2;
            perm[i] = h1;

            permutations(perm, s + 1);

            perm[i] = h2;}

        perm[s] = h1;}}

// *** others ***
