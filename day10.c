/* Warning 524.1: redefinition of struct_d state_s from 330.1 */
// This is generated with MarkDownC 0.1 of December 1, 2025.
// from the files:
// - Std.md
// - Day10.md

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
#line 329 "Day10.md"
typedef struct state_s state_t, *state_p;

// *** struct declarations ***

#line 524 "Day10.md"
struct state_s{

    int length;
    int min_dist;
    int min_left;
    char x[12];
    char y[12];
    state_p next;
    state_p from;
    char n;}
#line 337 "Day10.md"
 ;

// *** variable declarations ***

#line 27 "Std.md"
char **d;
int n;
int m;
#line 876 "Day10.md"
bool use_sample =FALSE ;
#line 13 "Day10.md"
int dist[100][100];
#line 266 "Day10.md"
int dist2[12][100][100];
#line 339 "Day10.md"
state_p free_states =NULL ;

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
#line 176 "Day10.md"
int solveAt(int di, int dj, int n, int m);
#line 69 "Day10.md"
void solve1();
#line 712 "Day10.md"
void solve2();
#line 268 "Day10.md"
void solveAt2(int r, int di, int dj, int n, int m);
#line 340 "Day10.md"
state_p alloc_state();
#line 354 "Day10.md"
void free_state(state_p state);
#line 536 "Day10.md"
void print_instructions(state_p state);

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
#line 176 "Day10.md"
int solveAt(int di, int dj, int n, int m)
{
#line 186 "Day10.md"
    for( int i =0;  i < n; i++)
        for( int j =0;  j < m; j++)
            dist[i][j] = 10000;

    dist[1][1] = 0;
    for( bool more =TRUE;  more;)
    {
        more = FALSE;
        for( int i =0;  i < n; i++)
            for( int j =0;  j < m; j++)
                if( d[i+di][j+dj] != '#')
                {
                    int min =1000 ;
                    if( dist[i+1][j] < min) min = dist[i+1][j];
                    if( dist[i-1][j] < min) min = dist[i-1][j];
                    if( dist[i][j+1] < min) min = dist[i][j+1];
                    if( dist[i][j-1] < min) min = dist[i][j-1];
                    min++;
                    if( min < dist[i][j])
                    {
                        more = TRUE;
                        dist[i][j] = min;}}}
#line 211 "Day10.md"
    for( int i =0;  i < n; i++)
    {
        for( int j =0;  j < m; j++)
            if( dist[i][j] == 10000)
                printf("  #");
            else
                printf("%3d", dist[i][j])
#line 216 "Day10.md"
            ;

        printf("\n");}

    printf("\n");

    return dist[n-2][m-2];}
#line 69 "Day10.md"
void solve1()
{
    num_t product =1 ;
    for( int i =0;  i < n;)
    {
        num_t sum =0 ;
        int h =0 ;
        while( i+h < n && d[i+h][0] == '#')
            h++;
        int total_width = strlen(d[i]);
        int nr_robots =0 ;
        for( int j =0;  j < m; j++)
            if( d[i+1][j] == '@')
                nr_robots++;
        int width = total_width/  nr_robots;
        printf("%d %d %d\n", h, width, nr_robots);
        for( int r =0;  r < nr_robots; r++)
        {
            int length = solveAt(i, r*width, h, width+1);
            printf("%d ", length);
            sum += length;}

        i += h + 1;
        product *= sum;
        printf("\n\n");}

    printf("%lld\n", product);}
#line 712 "Day10.md"
void solve2()
{
    num_t product =1 ;
    for( int i =0;  i < n;)
    {
        int h =0 ;
        while( i+h < n && d[i+h][0] == '#')
            h++;
        int total_width = strlen(d[i]);
        int nr_robots =0 ;
        for( int j =0;  j < m; j++)
            if( d[i+1][j] == '@')
                nr_robots++;
        int width = total_width/  nr_robots;
        for( int r =0;  r < nr_robots; r++)
            solveAt2(r, i, r*width, h, width+1);

        for( int r =0;  r < nr_robots; r++)
        {
            for( int i =0;  i < h; i++)
            {
                for( int j =0;  j < width; j++)
                    if( dist2[r][i][j] == 10000)
                        printf("  #");
                    else
                        printf("%3d", dist2[r][i][j])
#line 736 "Day10.md"
                    ;

                printf("\n");}

            printf("\n");}

        state_p states = alloc_state();
        states->length = 0;
        states->min_dist = 0;
        for( int r =0;  r < nr_robots; r++)
        {
            states->x[r] = 1;
            states->y[r] = 1;
            if( dist2[r][1][1] > states->min_dist)
                states->min_dist = dist2[r][1][1];}

        states->from = NULL;

        int min_length =- 1;
        for( state_p state =states;  state != NULL && min_length == -1; state = state->next)
        {
#line 761 "Day10.md"
            for( int dir =0;  dir < 4; dir++)
            {

                char dx =0 ;
                char dy =0 ;
                     if( dir == 0) dx =  1;
                else if( dir == 1) dx = -1;
                else if( dir == 2) dy =  1;
                else if( dir == 3) dy = -1;

                state_p new_state = alloc_state();
                new_state->n = "RLDU"[dir];
                new_state->from = state;
                new_state->length = state->length + 1;

                int min_left =0 ;
                for( int r =0;  r < nr_robots; r++)
                {
                    int x = state->x[r];
                    int y = state->y[r];
                    int old_left = dist2[r][x][     y]     ;
                    int new_left = dist2[r][x + dx][y + dy];
                    if( new_left == 10000)
                    {
                        new_state->x[r] = x;
                        new_state->y[r] = y;
                        new_left = old_left;}

                    else{

                        new_state->x[r] = x + dx;
                        new_state->y[r] = y + dy;}
#line 797 "Day10.md"
                    if( new_left > min_left)
                        min_left = new_left;}
#line 805 "Day10.md"
                if( min_left == 0)
                {

                    print_instructions(new_state);
                    min_length = new_state->length;
                    break;}
#line 815 "Day10.md"
                {

                    new_state->min_left = min_left;
                    new_state->min_dist = new_state->length + min_left;
                    state_p *ref_state =& states;
                    for(;  (*ref_state) != NULL; ref_state = &(*ref_state)->next)
                        if( (*ref_state)->min_left == new_state->min_left)
                        {
                            bool equal =TRUE ;
                            for( int r =0;  r < nr_robots; r++)
                                if(    (*ref_state)->x[r] != new_state->x[r]
                                    || (*ref_state)->y[r] != new_state->y[r])
                                {
                                    equal = FALSE;
                                    break;}

                            if( equal)
                            {
                                if( (*ref_state)->length > new_state->length)
                                {
                                    state_p old_state =( *ref_state);;
                                    (*ref_state) = old_state->next;
                                    free_state(old_state);}

                                else{

                                    free_state(new_state);
                                    new_state = NULL;}
#line 849 "Day10.md"
                                break;}}


                    if( new_state != NULL)
                    {
                        ref_state = &state->next;
                        while(    (*ref_state) != NULL
                               && (   (*ref_state)->min_dist < new_state->min_dist
                                   || (   (*ref_state)->min_dist == new_state->min_dist
                                          && (*ref_state)->length >= new_state->length)))
                            ref_state = &(*ref_state)->next;
                        new_state->next = (*ref_state);
                        (*ref_state) = new_state;}}}}
#line 868 "Day10.md"
        printf("min_length = %d\n", min_length);
        product *= min_length;

        i += h + 1;}

    printf("%lld\n", product);}
#line 268 "Day10.md"
void solveAt2(int r, int di, int dj, int n, int m)
{
    for( int i =0;  i < n; i++)
        for( int j =0;  j < m; j++)
            dist2[r][i][j] = 10000;

    dist2[r][n-2][m-2] = 0;
    for( bool more =TRUE;  more;)
    {
        more = FALSE;
        for( int i =0;  i < n; i++)
            for( int j =0;  j < m; j++)
                if( d[i+di][j+dj] != '#')
                {
                    int min =1000 ;
                    if( dist2[r][i+1][j] < min) min = dist2[r][i+1][j];
                    if( dist2[r][i-1][j] < min) min = dist2[r][i-1][j];
                    if( dist2[r][i][j+1] < min) min = dist2[r][i][j+1];
                    if( dist2[r][i][j-1] < min) min = dist2[r][i][j-1];
                    min++;
                    if( min < dist2[r][i][j])
                    {
                        more = TRUE;
                        dist2[r][i][j] = min;}}}}
#line 340 "Day10.md"
state_p alloc_state()
{
    if( free_states != NULL)
    {
        state_p result =free_states ;
        free_states = result->next;
        result->next = NULL;
        return result;}

    state_p result =( state_p)malloc(sizeof(state_t));
    result->next = NULL;
    return result;}


void free_state(state_p state)
{
    state->next = free_states;
    free_states = state;}
#line 536 "Day10.md"
void print_instructions(state_p state)
{
    if( state == NULL || state->from == NULL)
        return;
    print_instructions(state->from);
    printf("%c", state->n);}

// *** others ***
