// This is generated with MarkDownC 0.1 of December 1, 2025.
// from the files:
// - Std.md
// - Day11.md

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
#line 126 "Day11.md"
typedef struct range_s range_t, *range_p;
#line 185 "Day11.md"
typedef struct expr_s expr_t, *expr_p;
#line 305 "Day11.md"
typedef struct list_s list_t, *list_p;

// *** struct declarations ***

#line 127 "Day11.md"
struct range_s{

    num_t from;
    num_t to;
    range_p next;}
 ;
#line 186 "Day11.md"
struct expr_s{

    char cond;
    num_t value;
    expr_p next;}
 ;
#line 306 "Day11.md"
struct list_s{

    num_t value;
    list_p next;}
 ;

// *** variable declarations ***

#line 27 "Std.md"
char **d;
int n;
int m;
#line 770 "Day11.md"
bool use_sample =FALSE ;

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
#line 63 "Day11.md"
void solve1();
#line 133 "Day11.md"
range_p new_range(num_t f, num_t t);
#line 653 "Day11.md"
void solve2();
#line 193 "Day11.md"
expr_p new_expr(char c, num_t v);
#line 202 "Day11.md"
void print(expr_p exprs);
#line 312 "Day11.md"
void insert_item(list_p *ref_list, num_t v);
#line 442 "Day11.md"
void insert_number(range_p *ref_range, num_t v);
#line 606 "Day11.md"
void insert_range(range_p *ref_range, num_t f, num_t t);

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
#line 63 "Day11.md"
void solve1()
{
    printf("%d %d\n", n, m);
    num_t acc =2026 ;
    for( int i =0;  i < n; i++)
    {
        char *s = d[i]+  6;
        char oper =' ' ;
        num_t x =0 ;
        if( strncmp(s, "acc + ", 6) == 0)
        {
            s += 6;
            x = parse_number(&s);
            oper = '+';}

        else{

            x = parse_number(&s);
            s += 6;
            oper = '-';}

        bool cond =TRUE ;
        if( strncmp(s, " if acc ", 8) == 0)
        {
            s += 8;
            char mode =* s;
            if( mode == '<' || mode == '>')
                s += 2;
            num_t c = parse_number(&s);
            if( mode == '<')
                cond = acc < c;
            else
                cond = acc > c
#line 94 "Day11.md"
            ;}


        if( *s != '\0')
        {
            printf("Parsing '%s' at '%s'\n", d[i], s);
            return;}

        if( cond)
        {
            if( oper == '+')
                acc += x;
            else
                acc = x - acc
#line 106 "Day11.md"
            ;}


        printf("%s: %lld\n", d[i], acc);}


    printf("%lld\n", acc);}
#line 133 "Day11.md"
range_p new_range(num_t f, num_t t)
{
    range_p range =( range_p)malloc(sizeof(range_t));
    range->from = f;
    range->to = t;
    range->next = 0;
    return range;}
#line 653 "Day11.md"
void solve2()
{
    range_p ranges =NULL ;
    insert_range(&ranges, 2026, 2026);
    for( int i = n-1; i >= 0; i--)
    {
        char *s = d[i]+  6;
        char oper =' ' ;
        num_t x =0 ;
        if( strncmp(s, "acc + ", 6) == 0)
        {
            s += 6;
            x = parse_number(&s);
            oper = '+';}

        else{

            x = parse_number(&s);
            s += 6;
            oper = '-';}

        num_t c =0 ;
        char cond =' ' ;
        if( strncmp(s, " if acc ", 8) == 0)
        {
            s += 8;
            cond = *s;
            if( cond == '<' || cond == '>')
                s += 2;
            c = parse_number(&s);}

        printf("%c %lld %c %lld\n", oper, x, cond, c);
        if( oper == '+')
        {
            if( cond == ' ')
                for( range_p item =ranges;  item != NULL; item = item->next)
                {
                    item->from -= x;
                    item->to -= x;}

            else if( cond == '<')
            {
                range_p new_ranges =NULL ;
                for( range_p item =ranges;  item != NULL; item = item->next)
                {
                    num_t new_from = item->from-  x;
                    num_t new_to = item->to-  x;
                    if( new_from < c)
                        insert_range(&new_ranges, new_from, new_to <= c-1 ? new_to:  c-1);
                    if( c <= item->to)
                        insert_range(&new_ranges, item->from < c ? c:  item->from, item->to);}

                ranges = new_ranges;}

            else{

                range_p new_ranges =NULL ;
                for( range_p item =ranges;  item != NULL; item = item->next)
                {
                    num_t new_from = item->from-  x;
                    num_t new_to = item->to-  x;
                    if( c < new_to)
                        insert_range(&new_ranges, c+1 <= new_from ? new_from:  c+1, new_to);
                    if( item->from <= c)
                        insert_range(&new_ranges, item->from, item->to < c ? item->to:  c);}

                ranges = new_ranges;}}


        else{

            if( cond == ' ')
            {
                range_p new_ranges =NULL ;
                for( range_p item =ranges;  item != NULL; item = item->next)
                    insert_range(&new_ranges, x - item->to, x - item->from);
                ranges = new_ranges;}

            else if( cond == '<')
            {
                range_p new_ranges =NULL ;
                for( range_p item =ranges;  item != NULL; item = item->next)
                {
                    num_t new_from = x-  item->to;
                    num_t new_to = x-  item->from;
                    if( new_from < c)
                        insert_range(&new_ranges, new_from, new_to <= c-1 ? new_to:  c-1);
                    if( c <= item->to)
                        insert_range(&new_ranges, item->from < c ? c:  item->from, item->to);}

                ranges = new_ranges;}

            else{

                range_p new_ranges =NULL ;
                for( range_p item =ranges;  item != NULL; item = item->next)
                {
                    num_t new_from = x-  item->to;
                    num_t new_to = x-  item->from;
                    if( c < new_to)
                        insert_range(&new_ranges, c+1 <= new_from ? new_from:  c+1, new_to);
                    if( item->from <= c)
                        insert_range(&new_ranges, item->from, item->to < c ? item->to:  c);}

                ranges = new_ranges;}}


        for( range_p item =ranges;  item != NULL; item = item->next)
            printf(" %lld-%lld", item->from, item->to);
        printf("\n");}

    num_t count =0 ;
    for( range_p item =ranges;  item != NULL; item = item->next)
        count += item->to - item->from + 1;
    printf("%lld\n", count);}
#line 193 "Day11.md"
expr_p new_expr(char c, num_t v)
{
    expr_p expr =( expr_p)malloc(sizeof(expr_t));
    expr->cond = c;
    expr->value = v;
    expr->next = NULL;
    return expr;}


void print(expr_p exprs)
{
    for( expr_p expr =exprs;  expr != NULL; expr = expr->next)
        printf(" %c%lld", expr->cond, expr->value);
    printf("\n");}
#line 312 "Day11.md"
void insert_item(list_p *ref_list, num_t v)
{
    while( (*ref_list) != NULL && (*ref_list)->value < v)
        ref_list = &(*ref_list)->next;
    if( (*ref_list) == NULL || (*ref_list)->value > v)
    {
        list_p item =( list_p)malloc(sizeof(list_t));
        item->value = v;
        item->next = (*ref_list);
        *ref_list = item;}}
#line 442 "Day11.md"
void insert_number(range_p *ref_range, num_t v)
{
    for(;  (*ref_range) != NULL; ref_range = &(*ref_range)->next)
    {
        if( v < (*ref_range)->from - 1)
            break;
        if( v == (*ref_range)->from - 1)
        {
            (*ref_range)->from = v;
            return;}

        if( (*ref_range)->from <= v && v <= (*ref_range)->to)
            return;
        if( v == (*ref_range)->to + 1)
        {
            if( (*ref_range)->next != NULL && v == (*ref_range)->next->from - 1)
            {
                (*ref_range)->next->from = (*ref_range)->from;
                (*ref_range) = (*ref_range)->next;}

            else
                (*ref_range)->to = v
#line 462 "Day11.md"
            ;

            return;}}
#line 468 "Day11.md"
    range_p item =( range_p)malloc(sizeof(range_t));
    item->from = v;
    item->to = v;
    item->next = (*ref_range);
    *ref_range = item;}
#line 606 "Day11.md"
void insert_range(range_p *ref_range, num_t f, num_t t)
{
    if( f > t)
        return;
#line 616 "Day11.md"
    for(;  (*ref_range) != NULL; ref_range = &(*ref_range)->next)
    {
        if( t < (*ref_range)->from - 1)
            break;
        if( f <= (*ref_range)->to + 1 && (*ref_range)->from - 1 <= t)
        {
            if( f < (*ref_range)->from)
                (*ref_range)->from = f;
            if( (*ref_range)->to < t)
                (*ref_range)->to = t;

            while( (*ref_range)->next != NULL && (*ref_range)->next->from - 1 <= t)
            {
                if( (*ref_range)->to < (*ref_range)->next->to)
                    (*ref_range)->to = (*ref_range)->next->to;
                (*ref_range)->next = (*ref_range)->next->next;}
#line 637 "Day11.md"
            return;}}
#line 641 "Day11.md"
    range_p item =( range_p)malloc(sizeof(range_t));
    item->from = f;
    item->to = t;
    item->next = (*ref_range);
    *ref_range = item;}

// *** others ***
