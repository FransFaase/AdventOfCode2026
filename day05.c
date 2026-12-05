// This is generated with MarkDownC 0.1 of December 1, 2025.
// from the files:
// - Std.md
// - Day05.md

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
#line 10 "Day05.md"
char *com[20];
int nr_com =0 ;
#line 366 "Day05.md"
int numbers[10000];
#line 217 "Day05.md"
int nr_numbers =0 ;

// *** function forward declarations ***


#line 32 "Std.md"
void read_input(const char *day);
#line 82 "Std.md"
char dd(int i, int j);
#line 73 "Day05.md"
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
#line 219 "Day05.md"
void solve1();
#line 245 "Day05.md"
void find(int i, int v);
#line 301 "Day05.md"
void solve2();
#line 368 "Day05.md"
void findall(int v);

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
#line 73 "Day05.md"
void pre() {}
#line 89 "Std.md"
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
#line 219 "Day05.md"
void solve1()
{
    char *s = d[0];
    for(;;)
    {
        if( *s != '[')
            break;
        s++;
        com[nr_com++] = s;
        while( *s != '\0' && *s != ']')
            s++;
        *s = '\0';
        s++;
        if( *s != ' ')
            break;
        s++;}


    find(0, 0);

    int sum =0 ;
    for( int i =0;  i < nr_numbers; i++)
        sum += numbers[i];
    printf("%d: %d\n", nr_numbers, sum);}


void find(int i, int v)
{
    if( i == 3)
    {
        printf("%d\n", v);
        for( int k =0;  k < nr_numbers; k++)
            if( numbers[k] == v)
                return;
        numbers[nr_numbers++] = v;
        return;}

    i++;

    for( int j =0;  j < nr_com; j++)
    {
        char *c = com[j];
        if( '0' <= *c && *c <= '9' && c[1] == '\0')
            find(i, v * 10 + *c - '0');
        else if( *c == '*' && '0' <= c[1] && c[1] <= '9')
            find(i, v * (c[1] - '0'));
        else if( *c == '/' && '0' <= c[1] && c[1] <= '9')
            find(i, v / (c[1] - '0'));
        else if( '0' <= *c && *c <= '9' && c[1] == '-' && c[2] == '>' && '0' <= c[3] && c[3] <= '9')
        {
            char buffer[20];
            sprintf(buffer, "%d", v);
            int nv =0 ;
            for( char *s =buffer;  *s != '\0'; s++)
                nv = 10 * nv + (*s == *c ? c[3]:  *s) - '0';
            find(i, nv);}

        else if( strcmp(c, "oct") == 0)
        {
            char buffer[20];
            sprintf(buffer, "%o", v);
            int nv =0 ;
            for( char *s =buffer;  *s != '\0'; s++)
                nv = 10 * nv + *s - '0';
            find(i, nv);}

        else if( strcmp(c, "bksp") == 0)
            find(i, v / 10);
        else{

            printf("Unknown command '%s'\n", c);
            exit(-1);}}}
#line 301 "Day05.md"
void solve2()
{
    nr_numbers = 0;
    findall(0);

    int sum =0 ;
    for( int i =0;  i < nr_numbers; i++)
        sum += numbers[i];
    printf("%d: %d\n", nr_numbers, sum);}
#line 368 "Day05.md"
void findall(int v)
{
    printf("%d\n", v);

    if( v > 9999)
        return;

    for( int k =0;  k < nr_numbers; k++)
        if( numbers[k] == v)
            return;

    numbers[nr_numbers++] = v;

    for( int j =0;  j < nr_com; j++)
    {
        char *c = com[j];
        if( '0' <= *c && *c <= '9' && c[1] == '\0')
            findall(v * 10 + *c - '0');
        else if( *c == '*' && '0' <= c[1] && c[1] <= '9')
            findall(v * (c[1] - '0'));
        else if( *c == '/' && '0' <= c[1] && c[1] <= '9')
            findall(v / (c[1] - '0'));
        else if( '0' <= *c && *c <= '9' && c[1] == '-' && c[2] == '>' && '0' <= c[3] && c[3] <= '9')
        {
            char buffer[20];
            sprintf(buffer, "%d", v);
            int nv =0 ;
            for( char *s =buffer;  *s != '\0'; s++)
                nv = 10 * nv + (*s == *c ? c[3]:  *s) - '0';
            findall(nv);}

        else if( strcmp(c, "oct") == 0)
        {
            char buffer[20];
            sprintf(buffer, "%o", v);
            int nv =0 ;
            for( char *s =buffer;  *s != '\0'; s++)
                nv = 10 * nv + *s - '0';
            findall(nv);}

        else if( strcmp(c, "bksp") == 0)
            findall(v / 10);
        else{

            printf("Unknown command '%s'\n", c);
            exit(-1);}}}

// *** others ***
