// This is generated with MarkDownC 0.1 of December 1, 2025.
// from the files:
// - Std.md
// - Day06.md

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
#line 444 "Day06.md"
typedef struct vertex_s vertex_t;

// *** struct declarations ***

struct vertex_s{

    int to[4];
    int nr_to;
#line 492 "Day06.md"
    bool used;}
#line 449 "Day06.md"
 ;

// *** variable declarations ***

#line 27 "Std.md"
char **d;
int n;
int m;
bool use_sample =FALSE ;
#line 37 "Day06.md"
struct{
    int id;
    int ids[4];
    int nr_ids;}
  graph[4000];
int nr_v =0 ;
#line 112 "Day06.md"
int square[41][41];
#line 169 "Day06.md"
bool used[4000];
#line 450 "Day06.md"
vertex_t vertex[2027];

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
#line 303 "Day06.md"
void solve1();
#line 44 "Day06.md"
void read_graph();
#line 114 "Day06.md"
int abs(int i);
#line 242 "Day06.md"
int find_e(int v, int id);
#line 250 "Day06.md"
void fill_square(void);
#line 386 "Day06.md"
void solve2();
#line 421 "Day06.md"
void print_max_id();
#line 456 "Day06.md"
void read_vertices();
#line 495 "Day06.md"
bool have_edge(int v1, int v2);
#line 503 "Day06.md"
void fill_square_2(void);
#line 557 "Day06.md"
void alt_solve2();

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
#line 480 "Day06.md"
    read_vertices();
#line 545 "Day06.md"
    fill_square_2();
    printf("\nAfter:\n%d\n", square[20][20]);
#line 613 "Day06.md"
    alt_solve2();}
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
#line 303 "Day06.md"
void solve1()
{
    read_graph();

    fill_square();

    printf("%d\n", square[20][20]);}
#line 44 "Day06.md"
void read_graph()
{
    for( int i =0;  i < n; i++)
    {
        char *s = d[i];
        int id = parse_number(&s);
        int k =0 ;
        for(;  k < nr_v; k++)
            if( graph[k].id == id)
                break;
        if( k == nr_v)
        {
            graph[nr_v].id = id;
            graph[nr_v].nr_ids = 0;
            nr_v++;}

        s++;
        while( *s != '\0')
        {
            graph[k].ids[graph[k].nr_ids++] = parse_number(&s);
            if( *s != ',')
                break;
            s++;}}
#line 71 "Day06.md"
    int k =nr_v ;
    for( int i =0;  i < k; i++)
        for( int j =0;  j < graph[i].nr_ids && graph[i].ids[j] > 0; j++)
        {
            int o_id = graph[i].ids[j];
            int i2 =0 ;
            for(;  i2 < nr_v; i2++)
                if( graph[i2].id == o_id)
                    break;
            if( i2 == nr_v)
            {
                graph[nr_v].id = o_id;
                graph[nr_v].nr_ids = 0;
                nr_v++;}

            graph[i2].ids[graph[i2].nr_ids++] = -graph[i].id;}}
#line 114 "Day06.md"
int abs(int i) { return i < 0 ? -i:  i;}
#line 242 "Day06.md"
int find_e(int v, int id)
{
    for( int e =0;  e < graph[v].nr_ids; e++)
        if( abs(graph[v].ids[e]) == id)
            return e;
    return -1;}


void fill_square(void)
{
    for( int i =0;  i < 4000; i++)
        used[i] = FALSE;


    int v =0 ;
    for(;  v < nr_v; v++)
        if( graph[v].nr_ids == 2)
            break;
    square[0][0] = graph[v].id;
    used[graph[v].id] = TRUE;


    for( int j =1;  j < 41; j++)
        for( v = 0; v < nr_v; v++)
            if( !used[graph[v].id] && graph[v].nr_ids == (j == 40 ? 2:  3))
            {
                int e = find_e(v, square[0][j-1]);
                if( e != -1)
                {
                    square[0][j] = graph[v].id;
                    used[graph[v].id] = TRUE;
                    break;}}
#line 277 "Day06.md"
    for( int i =1;  i < 41; i++)
        for( int j =0;  j < 41; j++)
            for( v = 0; v < nr_v; v++)
                if( !used[graph[v].id])
                {
                    int e = find_e(v, square[i-1][j]);
                    if( e != -1)
                    {
                        square[i][j] = graph[v].id;
                        used[graph[v].id] = TRUE;
                        break;}}
#line 291 "Day06.md"
    for( int i =0;  i < 41; i++)
    {
        for( int j =0;  j < 41; j++)
            printf("%5d", square[i][j]);
        printf("\n");}}
#line 386 "Day06.md"
void solve2()
{
    int x[4], y[4];
    int tx, ty;
    for( int i =0;  i < 41; i++)
        for( int j =0;  j < 41; j++)
            if( square[i][j] < 4)
            {
                x[square[i][j]] = i;
                y[square[i][j]] = j;}

            else if( square[i][j] == 2026)
            {
                tx = i;
                ty = j;}

    for( int i =1;  i < 4; i++)
        printf("%d: %d,%d\n", i, x[i] + 20, y[i] + 26);
    printf("%d, %d\n", tx + 20, ty + 26);}
#line 421 "Day06.md"
void print_max_id()
{
    int max_id =0 ;
    for( int i =0;  i < n; i++)
    {
        char *s = d[i];
        while( *s != '\0')
        {
            int id = parse_number(&s);
            if( id > max_id)
                max_id = id;
            if( *s != ',')
                break;
            s++;}}


    printf("max id = %d\n", max_id);}
#line 456 "Day06.md"
void read_vertices()
{
    for( int i =0;  i < 2027; i++)
        vertex[i].nr_to = 0;

    for( int i =0;  i < n; i++)
    {
        char *s = d[i];
        int v1 = parse_number(&s);
        while( *s == '-' || *s == ',')
        {
            s++;
            int v2 = parse_number(&s);
            vertex[v1].to[vertex[v1].nr_to++] = v2;
            vertex[v2].to[vertex[v2].nr_to++] = v1;}}}
#line 495 "Day06.md"
bool have_edge(int v1, int v2)
{
    for( int i =0;  i < vertex[v1].nr_to; i++)
        if( vertex[v1].to[i] == v2)
            return TRUE;
    return FALSE;}


void fill_square_2(void)
{
    for( int i =0;  i < 2027; i++)
        vertex[i].used = FALSE;


    for( int v =0;  v < 2027; v++)
        if( vertex[v].nr_to == 2)
        {
            square[0][0] = v;
            vertex[v].used = TRUE;
            break;}
#line 518 "Day06.md"
    for( int j =1;  j < 41; j++)
        for( int v =0;  v < 2027; v++)
            if(    vertex[v].nr_to == (j == 40 ? 2:  3)
                && !vertex[v].used && have_edge(v, square[0][j-1]))
            {
                square[0][j] = v;
                vertex[v].used = TRUE;
                break;}
#line 529 "Day06.md"
    for( int i =1;  i < 41; i++)
        for( int j =0;  j < 41; j++)
            for( int v =0;  v < 2027; v++)
                if( !vertex[v].used && have_edge(v, square[i-1][j]))
                {
                    square[i][j] = v;
                    vertex[v].used = TRUE;
                    break;}}
#line 557 "Day06.md"
void alt_solve2()
{

    int p_x[4];
    int p_y[4];

    for( int x =0;  x < 41; x++)
        for( int y =0;  y < 41; y++)
        {
            int id = square[x][y];
            if( id == 2026)
            {
                p_x[0] = x;
                p_y[0] = y;}

            else if( 0 < id && id < 4)
            {
                p_x[id] = x;
                p_y[id] = y;}}
#line 580 "Day06.md"
    int dx_1_2 = 29-  47;
    int dy_1_2 = 59-  30;
    int dx_1_3 = 56-  47;
    int dy_1_3 = 35-  30;


    int dx = dx_1_2/  (p_x[2] - p_x[1]);
    int dy = dy_1_3/  (p_y[3] - p_y[1]);
    if(     dx * (p_x[2] - p_x[1]) == dx_1_2
        &&  dy * (p_y[2] - p_y[1]) == dy_1_2
        &&  dx * (p_x[3] - p_x[1]) == dx_1_3
        &&  dy * (p_y[3] - p_y[1]) == dy_1_3)
    {
        printf("%d,%d\n", 47 + dx * (p_x[0] - p_x[1]), 30 + dy * (p_y[0] - p_y[1]));}
#line 597 "Day06.md"
    dx = dx_1_2 / (p_y[2] - p_y[1]);
    dy = dy_1_3 / (p_x[3] - p_x[1]);
    if(     dx * (p_y[2] - p_y[1]) == dx_1_2
        &&  dy * (p_x[2] - p_x[1]) == dy_1_2
        &&  dx * (p_y[3] - p_y[1]) == dx_1_3
        &&  dy * (p_x[3] - p_x[1]) == dy_1_3)
    {
        printf("%d,%d\n", 47 + dx * (p_y[0] - p_y[1]), 30 + dy * (p_x[0] - p_x[1]));}}

// *** others ***
