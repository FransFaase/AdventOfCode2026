// This is generated with MarkDownC 0.1 of December 1, 2025.
// from the files:
// - Std.md
// - Day09.md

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
#line 1015 "Day09.md"
#define WALL 0
#define UNDEFINED -1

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
#line 788 "Day09.md"
bool use_sample =FALSE ;
#line 354 "Day09.md"
int v[141][140];
int matched[140*140];
int next =0 ;
#line 1144 "Day09.md"
int next_comp =1 ;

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
#line 158 "Day09.md"
void solve1();
#line 790 "Day09.md"
void find(int i, int j, int vl);
#line 1210 "Day09.md"
void solve2(void);
#line 358 "Day09.md"
int resolve(int i);
#line 365 "Day09.md"
void calculate();
#line 1018 "Day09.md"
int v_above(int i, int j);
#line 1030 "Day09.md"
int v_below(int i, int j);
#line 1042 "Day09.md"
int v_left(int i, int j);
#line 1054 "Day09.md"
int v_right(int i, int j);
#line 1066 "Day09.md"
int get_v(int i, int j);
#line 1176 "Day09.md"
void init_v(void);
#line 1146 "Day09.md"
int connect(int a, int b);
#line 1161 "Day09.md"
void place(int i, int j, char t);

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
#line 158 "Day09.md"
void solve1()
{
    for( bool more =TRUE;  more;)
    {
        more = FALSE;
        for( int i =0;  i < n; i++)
        {
            for( int j =0;  j < m; j++)
                printf("%c", d[i][j]);
            printf("\n");}

        printf("\n");

        for( int i =0;  i < n; i++)
            for( int j =0;  j < m; j++)
                if( d[i][j] == '.')
                {
                    char t;
                    t = i == 0   ? '#':  d[i-1][j]; char a = t == 'L' || t == 'J' || t == '-' || t == '#'?  '#':  t == '7' || t == 'F' || t == '|' ? '|':  '.';
                    t = j == m-1 ? '#':  d[i][j+1]; char r = t == 'F' || t == 'L' || t == '|' || t == '#'?  '#':  t == 'J' || t == '7' || t == '-' ? '-':  '.';
                    t = i == n-1 ? '#':  d[i+1][j]; char b = t == '7' || t == 'F' || t == '-' || t == '#'?  '#':  t == 'L' || t == 'J' || t == '|' ? '|':  '.';
                    t = j == 0   ? '#':  d[i][j-1]; char l = t == 'J' || t == '7' || t == '|' || t == '#'?  '#':  t == 'F' || t == 'L' || t == '-' ? '-':  '.';
                         if(  a == '#' && r != '#' && b != '#' && l == '#') { d[i][j] = 'F'; more = TRUE;}
                    else if(  a == '#' && r == '#' && b != '#' && l != '#') { d[i][j] = '7'; more = TRUE;}
                    else if(  a != '#' && r == '#' && b == '#' && l != '#') { d[i][j] = 'J'; more = TRUE;}
                    else if(  a != '#' && r != '#' && b == '#' && l == '#') { d[i][j] = 'L'; more = TRUE;}
                    else if(  a == '#' && r != '#' && b == '#' && l != '#') { d[i][j] = '-'; more = TRUE;}
                    else if(  a != '#' && r == '#' && b != '#' && l == '#') { d[i][j] = '|'; more = TRUE;}

                    else if(  b == '|' && r == '-') { d[i][j] = 'F'; more = TRUE;}
                    else if(  l == '-' && b == '|') { d[i][j] = '7'; more = TRUE;}
                    else if(  a == '|' && l == '-') { d[i][j] = 'J'; more = TRUE;}
                    else if(  r == '-' && a == '|') { d[i][j] = 'L'; more = TRUE;}
                    else if(  r == '-' && l == '-') { d[i][j] = '-'; more = TRUE;}
                    else if(  a == '|' && b == '|') { d[i][j] = '|'; more = TRUE;}}}


    num_t cost =0 ;
    for( int i =0;  i < n; i++)
        for( int j =0;  j < m; j++)
        {
            num_t factor = 1 + i+  j * 1000;
            switch(d[i][j])
            {
                case '|': cost += factor *  2; break;
                case '-': cost += factor *  3; break;
                case 'F': cost += factor *  5; break;
                case '7': cost += factor *  7; break;
                case 'L': cost += factor * 11; break;
                case 'J': cost += factor * 13; break;}}


    printf("%lld\n", cost);}
#line 790 "Day09.md"
void find(int i, int j, int vl)
{
    if( ++j == m)
    {
        j = 0;
        vl = -1;
        if( ++i == n)
        {
            calculate();
            return;}}
#line 804 "Day09.md"
    if( i == n-1 && j == m-1)
    {
        calculate();
        exit(1);
        return;}


    char t;
    t = i == 0   ? '#':  d[i-1][j]; char a = t == 'L' || t == 'J' || t == '-' || t == '#'?  '#':  t == '7' || t == 'F' || t == '|' ? '|':  '.';
    t = j == 0   ? '#':  d[i][j-1]; char l = t == 'J' || t == '7' || t == '|' || t == '#'?  '#':  t == 'F' || t == 'L' || t == '-' ? '-':  '.';
    if(    a == '.' || (a == '#') != (v[i][j] == -1)
        || l == '.' || (l == '#') != (vl == -1))
    {
        printf("\nERROR %d,%d %c %c %d %d\n", i, j, a, l, v[i][j], vl);
        printf("\n");
        for( int i2 =0;  i2 < n; i2++)
        {
            for( int j2 =0;  j2 < m; j2++)
            {
                printf("%c", d[i2][j2]);
                if( i == i2 && j == j2)
                    printf("*");}

            printf("\n");}

        exit(1);}


    if( d[i][j] == '#')
    {
        v[i+1][j] = -1;
        find(i, j, -1);
        return;}

    if( d[i][j] == 'F')
    {
        matched[next] = next;
        v[i+1][j] = next;
        vl = next;
        next++;
        find(i, j, vl);
        next--;
        return;}

    if( d[i][j] == '7')
    {
        v[i+1][j] = vl;
        find(i, j, -1);
        return;}

    if( d[i][j] == '-')
    {

        v[i+1][j] = -1;
        find(i, j, vl);
        return;}

    if( d[i][j] == '|')
    {
        v[i+1][j] = v[i][j];
        find(i, j, -1);
        return;}

    if( d[i][j] == 'L')
    {
        v[i+1][j] = -1;
        find (i, j, v[i][j]);
        return;}

    if( d[i][j] == 'J')
    {
        v[i+1][j] = -1;
        int rvl = resolve(vl);
        int rva = resolve(v[i][j]);

        if( rvl < rva)
        {
            matched[rva] = rvl;
            find(i, j, -1);
            matched[rva] = rva;}

        else if( rva < rvl)
        {
            matched[rvl] = rva;
            find(i, j, -1);
            matched[rvl] = rvl;}

        else{}
#line 896 "Day09.md"
        return;}
#line 900 "Day09.md"
    t = j == m-1 ? '#':  d[i][j+1]; char r = t == 'F' || t == 'L' || t == '|' || t == '#'?  '#':  t == 'J' || t == '7' || t == '-' ? '-':  '.';
    t = i == n-1 ? '#':  d[i+1][j]; char b = t == '7' || t == 'F' || t == '-' || t == '#'?  '#':  t == 'L' || t == 'J' || t == '|' ? '|':  '.';

    if( vl == -1)
    {
        if( v[i][j] == -1)
        {
            if( r != '#' && b != '#')
            {
                d[i][j] = 'F';
                matched[next] = next;
                v[i+1][j] = next;
                vl = next;
                next++;
                find(i, j, vl);
                next--;}}


        else{

            if( b != '#' && r != '-')
            {
                d[i][j] = '|';
                v[i+1][j] = v[i][j];
                find(i, j, -1);}

            if( b != '|' && r != '#')
            {
                d[i][j] = 'L';
                v[i+1][j] = -1;
                find(i, j, v[i][j]);}}}
#line 934 "Day09.md"
    else{

        if( v[i][j] == -1)
        {
            if( b != '#' && r != '-')
            {
                d[i][j] = '7';
                v[i+1][j] = vl;
                find(i, j, -1);}

            if( b != '|' && r != '#')
            {

                d[i][j] = '-';
                v[i+1][j] = -1;
                find(i, j, vl);}}


        else{

            if( r != '-' && b != '|')
            {
                d[i][j] = 'J';
                v[i+1][j] = -1;
                int rvl = resolve(vl);
                int rva = resolve(v[i][j]);
                if( rvl < rva)
                {
                    matched[rva] = rvl;
                    find(i, j, -1);
                    matched[rva] = rva;}

                else if( rva < rvl)
                {
                    matched[rvl] = rva;
                    find(i, j, -1);
                    matched[rvl] = rvl;}}}}
#line 977 "Day09.md"
    d[i][j] = '.';}
#line 1210 "Day09.md"
void solve2(void)
{
    init_v();

    for( bool more =TRUE;  more;)
    {
        more = FALSE;

        for( int i =0;  i < n; i++)
            for( int j =0;  j < m; j++)
                if( d[i][j] == '.')
                {
                    int a = v_above(i, j);
                    int r = v_right(i, j);
                    int b = v_below(i, j);
                    int l = v_left(i, j);
                    char t ='.' ;
                         if( (a == WALL && l == WALL) || (r > WALL && b > WALL)) t = 'F';
                    else if( (a == WALL && r == WALL) || (b > WALL && l > WALL)) t = '7';
                    else if( (r == WALL && b == WALL) || (a > WALL && l > WALL)) t = 'J';
                    else if( (b == WALL && l == WALL) || (a > WALL && r > WALL)) t = 'L';
                    else if( (a == WALL && b == WALL) || (r > WALL && l > WALL)) t = '-';
                    else if( (r == WALL && l == WALL) || (a > WALL && b > WALL)) t = '|';
                    else if( a == WALL || r == WALL || b == WALL || l == WALL)
                    {
                        int con1 =0 ;
                        int defined_value =0 ;
                        int nr_defined =0 ;
                        int undefined[3];
                        int nr_undefined =0 ;
                        for( int d =0;  d < 4; d++)
                        {
                            int value = d == 0?  a:  d == 1 ? r:  d == 2 ? b:  l;
                            if( value == UNDEFINED)
                                undefined[nr_undefined++] = d;
                            else if( value != WALL)
                            {
                                nr_defined++;
                                con1 = d;
                                defined_value = value;}}


                        if( nr_defined == 1 && nr_undefined == 2)
                        {
                            for( int k =0;  k < 2; k++)
                            {
                                int d = undefined[k];
                                int i2 = i+  (d == 0 ? -1:  d == 2 ? 1:  0);
                                int j2 = j+  (d == 1 ? 1:  d == 3 ? -1:  0);
                                if(    v_above(i2, j2) == defined_value
                                    || v_right(i2, j2) == defined_value
                                    || v_below(i2, j2) == defined_value
                                    || v_left(i2, j2) == defined_value)
                                {
                                    int con2 = undefined[1 - k];
                                    if( con2 < con1) { int h =con2 ; con2 = con1; con1 = h;}
                                    t =    con1 == 0 ? (con2 == 1 ? 'L':  con2 == 2 ? '|':  'J'):
                                           con1 == 1 ? (con2 == 2 ? 'F':  '-'):
                                           '7'
#line 1266 "Day09.md"
                                    ;


                                    break;}}}}
#line 1274 "Day09.md"
                    if( t != '.')
                    {
                        printf("%d,%d=%c ", i, j, t);
                        more = TRUE;
                        place(i, j, t);}}


        printf("\npass\n");}


    printf("\n\n");
    for( int i =0;  i < n; i++)
    {
        for( int j =0;  j < m; j++)
            if( d[i][j] == '.')
                printf(" ");
            else
                printf("%c", d[i][j])
#line 1290 "Day09.md"
            ;

        printf("\n");}

    printf("\n\n");
    num_t cost =0 ;
    for( int i =0;  i < n; i++)
        for( int j =0;  j < m; j++)
        {
            num_t factor = 1 + i+  j * 1000;
            switch(d[i][j])
            {
                case '|': cost += factor *  2; break;
                case '-': cost += factor *  3; break;
                case 'F': cost += factor *  5; break;
                case '7': cost += factor *  7; break;
                case 'L': cost += factor * 11; break;
                case 'J': cost += factor * 13; break;}}


    printf("%lld\n", cost);}
#line 358 "Day09.md"
int resolve(int i)
{
    while( matched[i] != i)
        i = matched[i];
    return i;}


void calculate()
{
    for( int i =0;  i < n; i++)
        for( int j =0;  j + 1 < m; j++)
        {
            char l = d[i][j] == '-' || d[i][j] == 'L' || d[i][j] == 'F'?  '-':  '#';
            char r = d[i][j+1] == '-' || d[i][j+1] == '7' || d[i][j+1] == 'J'?  '-':  '#';
            if( l != r)
                printf("\n%d,%d: %c %c", i, j, l, r);}

    for( int i =0;  i + 1< n; i++)
        for( int j =0;  j + 1 < m; j++)
        {
            char a = d[i][j] == '|' || d[i][j] == 'F' || d[i][j] == '7'?  '|':  '#';
            char b = d[i+1][j] == '|' || d[i+1][j] == 'J' || d[i+1][j] == 'L'?  '|':  '#';
            if( a != b)
                printf("\n%d,%d: %c %c", i, j, a, b);}

    printf("\n");
    for( int i =0;  i < n; i++)
    {
        for( int j =0;  j < m; j++)
            printf("%c", d[i][j]);
        printf("\n");}

    num_t cost =0 ;
    for( int i =0;  i < n; i++)
        for( int j =0;  j < m; j++)
        {
            num_t factor = 1 + i+  j * 1000;
            switch(d[i][j])
            {
                case '|': cost += factor *  2; break;
                case '-': cost += factor *  3; break;
                case 'F': cost += factor *  5; break;
                case '7': cost += factor *  7; break;
                case 'L': cost += factor * 11; break;
                case 'J': cost += factor * 13; break;}}


    printf("%lld\n", cost);}
#line 1018 "Day09.md"
int v_above(int i, int j)
{
    if( i <= 0)
        return WALL;
    char c = d[i-1][j];
    if( c == '.')
        return UNDEFINED;
    if( c == '-' || c == 'J' || c == 'L' || c == '#')
        return WALL;
    return get_v(i-1, j);}


int v_below(int i, int j)
{
    if( i+1 >= n)
        return WALL;
    char c = d[i+1][j];
    if( c == '.')
        return UNDEFINED;
    if( c == '-' || c == 'F' || c == '7' || c == '#')
        return WALL;
    return get_v(i+1, j);}


int v_left(int i, int j)
{
    if( j <= 0)
        return WALL;
    char c = d[i][j-1];
    if( c == '.')
        return UNDEFINED;
    if( c == '|' || c == 'J' || c == '7' || c == '#')
        return WALL;
    return get_v(i, j-1);}


int v_right(int i, int j)
{
    if( j+1 >= m)
        return WALL;
    char c = d[i][j+1];
    if( c == '.')
        return UNDEFINED;
    if( c == '|' || c == 'F' || c == 'L' || c == '#')
        return WALL;
    return get_v(i, j+1);}


int get_v(int i, int j)
{
    int value = v[i][j];
    if( value == UNDEFINED || value == WALL)
        return value;
    while( matched[value] != value)
        value = matched[value];
    v[i][j] = value;
    return value;}
#line 1176 "Day09.md"
void init_v(void)
{
    for( int i =0;  i < 140*140; i++)
        matched[i] = i;

    for( int i =0;  i < n; i++)
        for( int j =0;  j < m; j++)
            v[i][j] = UNDEFINED;

    for( int i =0;  i < n; i++)
        for( int j =0;  j < m; j++)
            if( d[i][j] == '.')
                v[i][j] = UNDEFINED;
            else if( d[i][j] == '#')
                v[i][j] = WALL;
            else
                place(i, j, d[i][j])
#line 1191 "Day09.md"
            ;


    for( int i =0;  i < n; i++)
    {
        for( int j =0;  j < m; j++)
        {
            v[i][j] = get_v(i, j);
            if( v[i][j] == UNDEFINED)
                printf(".");
            else if( v[i][j] == WALL)
                printf("#");
            else
                printf("%c", 'a' + v[i][j] % 26)
#line 1203 "Day09.md"
            ;}


        printf("\n");}}
#line 1146 "Day09.md"
int connect(int a, int b)
{
    if( a == UNDEFINED)
        return b == UNDEFINED ? next_comp++:  b;
    if( b == UNDEFINED)
        return a;
    if( a > b)
    {
        matched[a] = b;
        return b;}

    matched[b] = a;
    return a;}


void place(int i, int j, char t)
{
    if( d[i][j] == '.')
        d[i][j] = t;
    switch(t)
    {
        case 'F': v[i][j] = connect(v_right(i, j), v_below(i, j)); break;
        case '7': v[i][j] = connect(v_below(i, j),  v_left(i, j)); break;
        case 'J': v[i][j] = connect(v_above(i, j),  v_left(i, j)); break;
        case 'L': v[i][j] = connect(v_above(i, j), v_right(i, j)); break;
        case '|': v[i][j] = connect(v_above(i, j), v_below(i, j)); break;
        case '-': v[i][j] = connect(v_right(i, j),  v_left(i, j)); break;}}

// *** others ***
