// This is generated with MarkDownC 0.1 of December 1, 2025.
// from the files:
// - Std.md
// - Day07.md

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
#line 3367 "Day07.md"
#define NR_EQ 1000
#define NR_VAR 1000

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
#line 3861 "Day07.md"
bool use_sample =FALSE ;
#line 894 "Day07.md"
bool solving[1000];
#line 1304 "Day07.md"
struct{

    char name[20];
    num_t x;
    num_t y;}
  solved[1000];
#line 1021 "Day07.md"
int nr_solved =0 ;
#line 1805 "Day07.md"
int depth =0 ;
#line 2705 "Day07.md"
bool progress =FALSE ;
#line 2571 "Day07.md"
struct{

    char from[20];
    char to[20];}
  equals[2000];
int nr_equals =0 ;
#line 2586 "Day07.md"
bool more_equal =TRUE ;
#line 2845 "Day07.md"
char vars[2000][20];
int nr_vars;
#line 2932 "Day07.md"
num_t mat[NR_EQ][NR_VAR];
num_t c_x[NR_EQ];
num_t c_y[NR_EQ];
bool cleared[NR_EQ];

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
#line 3863 "Day07.md"
void solve1();
#line 593 "Day07.md"
void coordFor(const char *name, int *x, int *y);
#line 3693 "Day07.md"
void solve2();
#line 2163 "Day07.md"
bool coordFor2(const char *name, num_t *x, num_t *y);
#line 2691 "Day07.md"
bool insolved(const char *name, num_t *x, num_t *y);
#line 2707 "Day07.md"
void addsolved(const char *name, num_t x, num_t y, const char *line);
#line 2578 "Day07.md"
const char *find_equal(const char *name);
#line 2588 "Day07.md"
void add_equal(const char *name1, const char *name2, const char *line1, const char *line2);
#line 2609 "Day07.md"
void find_all_equal();
#line 2848 "Day07.md"
int var_nr(const char *name);
#line 2857 "Day07.md"
int parse_var(char **ref_s, num_t *x, num_t *y);
#line 3683 "Day07.md"
num_t mgcd(num_t a, num_t b);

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
#line 3863 "Day07.md"
void solve1()
{}
#line 593 "Day07.md"
void coordFor(const char *name, int *x, int *y)
{
    int len = strlen(name);
    printf("Search for '%s' len %d\n", name, len);
    for( int i =0;  i < n; i++)
    {
        char *s = d[i];
        if( s[len] == ' ' && strncmp(s, name, len) == 0)
        {
            printf("Found '%c' at %d in '%s'\n", s[len], len, s);
            s += len + 4;

            if( strncmp(s, "between ", 8) == 0)
            {
                s += 8;
                char fname[20];
                int i =0 ;
                while( 'A' <= *s && *s <= 'Z')
                    fname[i++] = *s++;
                fname[i] = '\0';
                int fx, fy;
                coordFor(fname, &fx, &fy);
                s += 5;
                char sname[20];
                i = 0;
                while( 'A' <= *s && *s <= 'Z')
                    sname[i++] = *s++;
                sname[i] = '\0';
                int sx, sy;
                coordFor(sname, &sx, &sy);
                *x = (fx + sx) / 2;
                *y = (fy + sy) / 2;}

            else if( *s == '+' || *s == '-')
            {
                if( *s == '+') s++;
                int dx = parse_number(&s);
                s++;
                if( *s == '+') s++;
                int dy = parse_number(&s);
                s += 6;
                char fname[20];
                int i =0 ;
                while( 'A' <= *s && *s <= 'Z')
                    fname[i++] = *s++;
                fname[i] = '\0';
                int fx, fy;
                coordFor(fname, &fx, &fy);
                *x = dx + fx;
                *y = dy + fy;}

            else if( strncmp(s, "at ", 3) == 0)
            {
                s += 3;
                *x = parse_number(&s);
                s++;
                *y = parse_number(&s);}

            else{

                printf("Cannot parse %s\n", d[i]);
                exit(-1);}

            return;}}


    printf("Could not find '%s'\n", name);
    exit(-1);}
#line 3693 "Day07.md"
void solve2()
{
    for( int e =0;  e < NR_EQ; e++)
    {
        for( int v =0;  v < NR_VAR; v++)
            mat[e][v] = 0;
        c_x[e] = 0;
        c_y[e] = 0;
        cleared[e] = FALSE;}


    var_nr("X");

    int nr_equations =0 ;
    for( int i =0;  i < n; i++)
    {
        char *s = d[i];
        num_t x1, y1;
        int v1 = parse_var(&s, &x1, &y1);
        s += 4;

        if( strncmp(s, "between ", 8) == 0)
        {
            s += 8;
            num_t x2, y2;
            int v2 = parse_var(&s, &x2, &y2);
            s += 5;
            num_t x3, y3;
            int v3 = parse_var(&s, &x3, &y3);
            printf("%d between %d and %d\n", v1, v2, v3);
            if( v1 != -1 || v2 != -1 || v3 != -1)
            {
                if( v1 != -1)
                    mat[nr_equations][v1] = -2;
                else{

                    c_x[nr_equations] -= 2 * x1;
                    c_y[nr_equations] -= 2 * y1;}

                if( v2 != -1)
                    mat[nr_equations][v2] = 1;
                else{

                    c_x[nr_equations] += x2;
                    c_y[nr_equations] += y2;}

                if( v3 != -1)
                    mat[nr_equations][v3] = 1;
                else{

                    c_x[nr_equations] += x2;
                    c_y[nr_equations] += y2;}

                nr_equations++;}}


        else if( *s == '+' || *s == '-')
        {
            if( *s == '+') s++;
            int dx = parse_number(&s);
            s++;
            if( *s == '+') s++;
            int dy = parse_number(&s);
            s += 6;
            num_t x2, y2;
            int v2 = parse_var(&s, &x2, &y2);
            printf("%d from %d,%d %d\n", v1, dx, dy, v2);
            if( v1 != -1 && v2 != -1)
            {
                mat[nr_equations][v1] = -1;
                mat[nr_equations][v2] = 1;
                c_x[nr_equations] = -dx;
                c_y[nr_equations] = -dy;
                nr_equations++;}}


        else if( strncmp(s, "at ", 3) == 0)
        {
            s += 3;
            int x = parse_number(&s);
            s++;
            int y = parse_number(&s);
            printf("%d = %d,%d\n", v1, x, y);
            mat[nr_equations][v1] = 1;
            c_x[nr_equations] = x;
            c_y[nr_equations] = y;
            nr_equations++;}

        if( *s != '\0')
        {
            printf("Cannot parse %s\n", d[i]);
            exit(-1);}}
#line 3788 "Day07.md"
    printf("nr_vars = %d, nr_equations = %d\n\n", nr_vars, nr_equations);
    for( int e =0;  e < nr_equations; e++)
    {
        for( int v =0;  v < nr_vars; v++)
            if( mat[e][v] != 0)
                printf("%lld*v%d ", mat[e][v], v);
        printf("= %lld,%lld\n", c_x[e], c_y[e]);}


    for( int v =0;  v < nr_vars; v++)
    {
        for( int e1 =0;  e1 < nr_equations; e1++)
            if( !cleared[e1] && mat[e1][v] != 0)
            {
                printf("\nUse: ");
                for( int v =0;  v < nr_vars; v++)
                    if( mat[e1][v] != 0)
                        printf("%lld*v%d ", mat[e1][v], v);
                printf("= %lld,%lld\n", c_x[e1], c_y[e1]);

                cleared[e1] = TRUE;
                for( int e2 =0;  e2 < nr_equations; e2++)
                    if( e1 != e2 && mat[e2][v] != 0)
                    {
                        num_t a = mat[e1][v];
                        num_t b = mat[e2][v];;
                        printf("Clear:  ");
                        for( int v =0;  v < nr_vars; v++)
                            if( mat[e2][v] != 0)
                                printf("%lld*v%d ", mat[e2][v], v);
                        printf("= %lld,%lld factor %lld and %lld\n", c_x[e2], c_y[e2], a, b);

                        num_t g =0 ;
                        for( int v1 =0;  v1 < nr_vars; v1++)
                        {
                            mat[e2][v1] = a * mat[e2][v1] - b * mat[e1][v1];
                            g = mgcd(g, mat[e2][v1]);}

                        c_x[e2] = a * c_x[e2] - b * c_x[e1];
                        g = mgcd(g, c_x[e2]);
                        c_y[e2] = a * c_y[e2] - b * c_y[e1];
                        g = mgcd(g, c_y[e2]);

                        printf("into:   ");
                        for( int v =0;  v < nr_vars; v++)
                            if( mat[e2][v] != 0)
                                printf("%lld*v%d ", mat[e2][v], v);
                        printf("= %lld,%lld\n", c_x[e2], c_y[e2]);

                        if( g > 1)
                        {
                            for( int v1 =0;  v1 < nr_vars; v1++)
                                mat[e2][v1] /= g;
                            c_x[e2] /= g;
                            c_y[e2] /= g;}}


                break;}}
#line 3849 "Day07.md"
    for( int e =0;  e < nr_equations; e++)
    {
        for( int v =0;  v < nr_vars; v++)
            if( mat[e][v] != 0)
                printf("%lld*v%d ", mat[e][v], v);
        printf("= %lld,%lld\n", c_x[e], c_y[e]);}
#line 3869 "Day07.md"
    for( int e =0;  e < nr_equations; e++)
        if( mat[e][0] != 0)
        {
            printf("\n%lld,%lld (%lld,%lld) %lld\n", 
                c_x[e] / mat[e][0], c_y[e] / mat[e][0], 
                c_x[e] % mat[e][0], c_y[e] % mat[e][0], mat[e][0])
#line 3872 "Day07.md"
            ;}}
#line 2163 "Day07.md"
bool coordFor2(const char *name, num_t *x, num_t *y)
{
    for( int i =0;  i < nr_solved; i++)
        if( strcmp(name, solved[i].name) == 0)
        {
            *x = solved[i].x;
            *y = solved[i].y;
            printf("%*.*s%s = %lld,%lld (cached)\n", depth, depth, "", name, *x, *y);
            return TRUE;}


    printf("%*.*sSolve %s\n", depth, depth, "", name);
    int len = strlen(name);

    for( int i =0;  i < n; i++)
        if( !solving[i])
        {
            char *s = d[i];
            char *match = strstr(s, name);
            if(    match != 0
                && (match == s || match[-1] == ' ')
                && (match[len] == '\0' || match[len] == ' '))
            {
                solving[i] = TRUE;
                depth += 2;

                bool found =FALSE ;
                char name1[20];
                int j =0 ;
                while( 'A' <= *s && *s <= 'Z')
                    name1[j++] = *s++;
                name1[j] = '\0';
                s += 4;
                if( strncmp(s, "between ", 8) == 0)
                {
                    s += 8;
                    char name2[20];
                    int j =0 ;
                    while( 'A' <= *s && *s <= 'Z')
                        name2[j++] = *s++;
                    name2[j] = '\0';
                    s += 5;
                    char name3[20];
                    j = 0;
                    while( 'A' <= *s && *s <= 'Z')
                        name3[j++] = *s++;
                    name3[j] = '\0';

                    printf("%*.*sSearch for other line for '%s'\n", depth, depth, "", d[i]);
                    for( int i2 =0;  i2 < n; i2++)
                        if( !solving[i2] && strstr(d[i2], " between ") != NULL)
                        {
                            char o_name1[20];
                            int j =0 ;
                            while( 'A' <= *s && *s <= 'Z')
                                o_name1[j++] = *s++;
                            o_name1[j] = '\0';
                            if( strcmp(o_name1, name) != 0)
                            {
                                s += 12;
                                char o_name2[20];
                                int j =0 ;
                                while( 'A' <= *s && *s <= 'Z')
                                    o_name2[j++] = *s++;
                                o_name2[j] = '\0';
                                s += 5;
                                char o_name3[20];
                                j = 0;
                                while( 'A' <= *s && *s <= 'Z')
                                    o_name3[j++] = *s++;
                                o_name3[j] = '\0';

                                solving[i2] = TRUE;
                                depth += 2;

                                if(    (strcmp(o_name2, name2) == 0 && strcmp(o_name3, name3) == 0)
                                    || (strcmp(o_name2, name3) == 0 && strcmp(o_name3, name2) == 0))
                                {
                                    printf("%*.*sMatch with '%s'\n", depth, depth, "", d[i2]);
                                    found = coordFor2(o_name1, x, y);}

                                else if( strcmp(o_name1, name1) == 0)
                                {
                                    if( strcmp(name2, name) == 0)
                                    {
                                        if( strcmp(name3, o_name2) == 0 && strcmp(o_name3, name) != 0)
                                        {
                                            printf("%*.*sMatch with '%s'\n", depth, depth, "", d[i2]);
                                            found = coordFor2(o_name3, x, y);}

                                        else if( strcmp(name3, o_name3) == 0 && strcmp(o_name2, name) != 0)
                                        {
                                            printf("%*.*sMatch with '%s'\n", depth, depth, "", d[i2]);
                                            found = coordFor2(o_name2, x, y);}}


                                    else if( strcmp(name3, name) == 0)
                                    {
                                        if( strcmp(name2, o_name2) == 0 && strcmp(o_name3, name) != 0)
                                        {
                                            printf("%*.*sMatch with '%s'\n", depth, depth, "", d[i2]);
                                            found = coordFor2(o_name3, x, y);}

                                        else if( strcmp(name2, o_name3) == 0 && strcmp(o_name2, name) != 0)
                                        {
                                            printf("%*.*sMatch with '%s'\n", depth, depth, "", d[i2]);
                                            found = coordFor2(o_name2, x, y);}}}
#line 2274 "Day07.md"
                                depth -= 2;
                                solving[i2] = FALSE;

                                if( found)
                                    break;}}
#line 2282 "Day07.md"
                    if( !found)
                    {
                        num_t x1, y1;
                        bool value1 = strcmp(name, name1) != 0&&  coordFor2(name1, &x1, &y1);
                        num_t x2, y2;
                        bool value2 = strcmp(name, name2) != 0&&  coordFor2(name2, &x2, &y2);
                        num_t x3, y3;
                        bool value3 = strcmp(name, name3) != 0&&  coordFor2(name3, &x3, &y3);

                        if( !value1 && value2 && value3)
                        {
                            *x = (x2 + x3) / 2;
                            *y = (y2 + y3) / 2;
                            found = TRUE;}

                        else if( value1 && !value2 && value3)
                        {
                            *x = 2 * x1 - x3;
                            *y = 2 * y1 - y3;
                            found = TRUE;}

                        else if( value1 && value2 && !value3)
                        {
                            *x = 2 * x1 - x2;
                            *y = 2 * y1 - y2;
                            found = TRUE;}

                        else{}}}
#line 2316 "Day07.md"
                else if( *s == '+' || *s == '-')
                {
                    if( *s == '+') s++;
                    num_t dx = parse_number(&s);
                    s++;
                    if( *s == '+') s++;
                    num_t dy = parse_number(&s);
                    s += 6;
                    char name2[20];
                    int j =0 ;
                    while( 'A' <= *s && *s <= 'Z')
                        name2[j++] = *s++;
                    name2[j] = '\0';
                    num_t x1, y1;
                    bool value1 = strcmp(name, name1) != 0&&  coordFor2(name1, &x1, &y1);
                    num_t x2, y2;
                    bool value2 = strcmp(name, name2) != 0&&  coordFor2(name2, &x2, &y2);
                    if( !value1 && value2)
                    {
                        *x = x2 + dx;
                        *y = y2 + dy;
                        found = TRUE;}

                    else if( value1 && !value2)
                    {
                        *x = x1 - dx;
                        *y = y1 - dy;
                        found = TRUE;}

                    else{}}
#line 2351 "Day07.md"
                else{

                    printf("Cannot parse '%s' from '%s'\n", d[i], s);
                    exit(-1);}


                depth -= 2;
                solving[i] = FALSE;

                if( found)
                {
                    printf("%*.*s%s = %lld,%lld from '%s'\n", depth, depth, "", name, *x, *y, d[i]);
                    strcpy(solved[nr_solved].name, name);
                    solved[nr_solved].x = *x;
                    solved[nr_solved].y = *y;
                    nr_solved++;
                    return TRUE;}}}
#line 2371 "Day07.md"
    printf("%*.*s%s = ??\n", depth, depth, "", name);
    return FALSE;}
#line 2691 "Day07.md"
bool insolved(const char *name, num_t *x, num_t *y)
{
    const char *eq_name = find_equal(name);
    for( int i =0;  i < nr_solved; i++)
        if( strcmp(eq_name, solved[i].name) == 0)
        {
            *x = solved[i].x;
            *y = solved[i].y;

            return TRUE;}

    return FALSE;}
#line 2707 "Day07.md"
void addsolved(const char *name, num_t x, num_t y, const char *line)
{
    const char *eq_name = find_equal(name);
    for( int i =0;  i < nr_solved; i++)
        if( strcmp(eq_name, solved[i].name) == 0)
            return;
    strcpy(solved[nr_solved].name, eq_name);
    solved[nr_solved].x = x;
    solved[nr_solved].y = y;
    printf("%s (%s) = %lld,%lld from '%s'\n", name, eq_name, solved[nr_solved].x, solved[nr_solved].y, line);
    nr_solved++;
    progress = TRUE;}
#line 2578 "Day07.md"
const char *find_equal(const char *name)
{
    for( int i =0;  i < nr_equals; i++)
        if( strcmp(name, equals[i].from) == 0)
            return equals[i].to;
    return name;}
#line 2588 "Day07.md"
void add_equal(const char *name1, const char *name2, const char *line1, const char *line2)
{
    if( strcmp(name1, name2) == 0)
        return;
    const char *name1_to = find_equal(name1);
    const char *name2_to = find_equal(name2);
    if( strcmp(name1_to, name2_to) == 0)
        return;
    printf("1: %s\n2: %s\n=> %s equal %s\n\n", line1, line2, name1, name2);
    more_equal = TRUE;
    for( int i =0;  i < nr_equals; i++)
        if( strcmp(equals[i].from, name1) == 0)
        {
            printf("!=> %s %s\n", equals[i].from, name2_to);
            strcpy(equals[i].to, name2_to);}

    strcpy(equals[nr_equals].from, name1);
    strcpy(equals[nr_equals].to, name2_to);
    nr_equals++;}


void find_all_equal()
{
    for(; more_equal;)
    {
        printf("--- pass ---\n");
        more_equal = FALSE;

        for( int i =0;  i < n; i++)
        {
            char *s = d[i];
            if( strstr(s, " between ") != 0)
            {
                char name1[20];
                int j =0 ;
                while( 'A' <= *s && *s <= 'Z')
                    name1[j++] = *s++;
                name1[j] = '\0';
                strcpy(name1, find_equal(name1));
                s += 12;
                char name2[20];
                j = 0;
                while( 'A' <= *s && *s <= 'Z')
                    name2[j++] = *s++;
                name2[j] = '\0';
                strcpy(name2, find_equal(name2));
                s += 5;
                char name3[20];
                j = 0;
                while( 'A' <= *s && *s <= 'Z')
                    name3[j++] = *s++;
                name3[j] = '\0';
                strcpy(name3, find_equal(name3));


                for( int i2 = i+  1; i2 < n; i2++)
                {
                    char *s = d[i2];
                    if( strstr(s, " between ") != 0)
                    {
                        char o_name1[20];
                        int j =0 ;
                        while( 'A' <= *s && *s <= 'Z')
                            o_name1[j++] = *s++;
                        o_name1[j] = '\0';
                        strcpy(o_name1, find_equal(o_name1));
                        s += 12;
                        char o_name2[20];
                        j = 0;
                        while( 'A' <= *s && *s <= 'Z')
                            o_name2[j++] = *s++;
                        o_name2[j] = '\0';
                        strcpy(o_name2, find_equal(o_name2));
                        s += 5;
                        char o_name3[20];
                        j = 0;
                        while( 'A' <= *s && *s <= 'Z')
                            o_name3[j++] = *s++;
                        o_name3[j] = '\0';
                        strcpy(o_name3, find_equal(o_name3));

                        if( strcmp(name1, o_name1) == 0)
                        {
                            if( strcmp(name2, o_name2) == 0)
                                add_equal(name3, o_name3, d[i], d[i2]);
                            else if( strcmp(name3, o_name3) == 0)
                                add_equal(name3, o_name3, d[i], d[i2]);
                            else if( strcmp(name2, o_name3) == 0)
                                add_equal(name3, o_name2, d[i], d[i2]);
                            else if( strcmp(name3, o_name2) == 0)
                                add_equal(name2, o_name3, d[i], d[i2]);}

                        else if(    (strcmp(name2, o_name2) == 0 && strcmp(name3, o_name3) == 0)
                                 || (strcmp(name2, o_name3) == 0 && strcmp(name3, o_name2) == 0))
                            add_equal(name1, o_name1, d[i], d[i2]);}}}}}
#line 2688 "Day07.md"
    printf("--- done ---\n\n");}
#line 2848 "Day07.md"
int var_nr(const char *name)
{
    for( int i =0;  i < nr_vars; i++)
        if( strcmp(vars[i], name) == 0)
            return i;
    strcpy(vars[nr_vars++], name);
    return nr_vars - 1;}


int parse_var(char **ref_s, num_t *x, num_t *y)
{
    char *s =* ref_s;
    char name[20];
    int i =0 ;
    while( 'A' <= *s && *s <= 'Z')
        name[i++] = *s++;
    name[i] = '\0';
    *ref_s = s;
    strcpy(name, find_equal(name));
    if( insolved(name, x, y))
        return -1;
    return var_nr(name);}
#line 3683 "Day07.md"
num_t mgcd(num_t a, num_t b)
{
    if( a < 0) a = -a;
    if( b < 0) b = -b;

    if( a == 0) return b;
    if( b == 0) return a;
    return gcd(a, b);}

// *** others ***
