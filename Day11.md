# Day 11 of Advent of Code 2026

The code below makes use of [a standard library](Std.md), which
also contains the `main` function that reads the input in the global variable `d`
where `n` contains the number of lines and `m` the length of the longest line,
and than calls the function `solve1` and `solve2`.

```c
void solve1()
{
    printf("%d %d\n", n, m);
    num_t acc = 0;
    for (int i = 0; i < n; i++)
    {
        char *s = d[i] + 6;
        char oper = ' ';
        num_t x = 0;
        if (strncmp(s, "acc + ", 6) == 0)
        {
            s += 6;
            x = parse_number(&s);
            oper = '+';
        }
        else
        {
            x = parse_number(&s);
            s += 6;
            oper = '-';
        }
        bool cond = TRUE;
        if (strncmp(s, " if acc ", 8) == 0)
        {
            s += 8;
            char mode = *s;
            s += 2;
            num_t c = parse_number(&s);
            if (mode == '<')
                cond = acc < c;
            else
                cond = acc > c;
        }
        if (*s != '\0')
        {
            printf("Parsing '%s' at '%s'\n", d[i], s);
            return;
        }
        if (cond)
        {
            if (oper == '+')
                acc += x;
            else
                acc = x - acc;
        }
    }
    
    printf("%lld\n", acc);    
}
```

At 6:12, that did not return the correct answer.

```c
void solve1()
{
    printf("%d %d\n", n, m);
    num_t acc = 2026;
    for (int i = 0; i < n; i++)
    {
        char *s = d[i] + 6;
        char oper = ' ';
        num_t x = 0;
        if (strncmp(s, "acc + ", 6) == 0)
        {
            s += 6;
            x = parse_number(&s);
            oper = '+';
        }
        else
        {
            x = parse_number(&s);
            s += 6;
            oper = '-';
        }
        bool cond = TRUE;
        if (strncmp(s, " if acc ", 8) == 0)
        {
            s += 8;
            char mode = *s;
            if (mode == '<' || mode == '>')
                s += 2;
            num_t c = parse_number(&s);
            if (mode == '<')
                cond = acc < c;
            else
                cond = acc > c;
        }
        if (*s != '\0')
        {
            printf("Parsing '%s' at '%s'\n", d[i], s);
            return;
        }
        if (cond)
        {
            if (oper == '+')
                acc += x;
            else
                acc = x - acc;
        }
        printf("%s: %lld\n", d[i], acc);
    }
    
    printf("%lld\n", acc);
}

```

At 6:18:41, I submitted the correct answer from the code above.

### Second part of the puzzle.

Yes, it is what I feared it would be. We have start working with ranges
again and do everything in the reverse order.

```c

typedef struct range_s range_t, *range_p;
struct range_s
{
    num_t from;
    num_t to;
    range_p next;
};
range_p new_range(num_t f, num_t t)
{
    range_p range = (range_p)malloc(sizeof(range_t));
    range->from = f;
    range->to = t;
    range->next = 0;
    return range;
}

bool use_sample = TRUE;

void solve2()
{
    //range_p ranges = new_range(2026, 2026);
    for (int i = n-1; i >= 0; i--)
    {
        char *s = d[i] + 6;
        char oper = ' ';
        num_t x = 0;
        if (strncmp(s, "acc + ", 6) == 0)
        {
            s += 6;
            x = parse_number(&s);
            oper = '+';
        }
        else
        {
            x = parse_number(&s);
            s += 6;
            oper = '-';
        }
        num_t c = 0;
        char mode = ' ';
        if (strncmp(s, " if acc ", 8) == 0)
        {
            s += 8;
            mode = *s;
            if (mode == '<' || mode == '>')
                s += 2;
            c = parse_number(&s);
        }
        printf("%c %lld %c %lld\n", oper, x, mode, c);
    }
}

```

At 6:29, print out the rules in reverse order. So, let do
some thinking now. It is not with ranges, but with limits.

```c

typedef struct expr_s expr_t, *expr_p;
struct expr_s
{
    char cond;
    num_t value;
    expr_p next;
};

expr_p new_expr(char c, num_t v)
{
    expr_p expr = (expr_p)malloc(sizeof(expr_t));
    expr->cond = c;
    expr->value = v;
    expr->next = NULL;
    return expr;
}

void print(expr_p exprs)
{
    for (expr_p expr = exprs; expr != NULL; expr = expr->next)
        printf(" %c%lld", expr->cond, expr->value);
    printf("\n");
}

void solve2()
{
    expr_p exprs = new_expr('=', 2026);
    for (int i = n-1; i >= 0; i--)
    {
        char *s = d[i] + 6;
        char oper = ' ';
        num_t x = 0;
        if (strncmp(s, "acc + ", 6) == 0)
        {
            s += 6;
            x = parse_number(&s);
            oper = '+';
        }
        else
        {
            x = parse_number(&s);
            s += 6;
            oper = '-';
        }
        num_t c = 0;
        char cond = ' ';
        if (strncmp(s, " if acc ", 8) == 0)
        {
            s += 8;
            cond = *s;
            if (cond == '<' || cond == '>')
                s += 2;
            c = parse_number(&s);
        }
        printf("%c %lld %c %lld\n", oper, x, cond, c);
        if (oper == '+' && cond == ' ')
            for (expr_p expr = exprs; expr != NULL; expr = expr->next)
                expr->value -= x;
        print(exprs);
        break;
    }
}

```

At 6:49, implemented the first rule.

```c
void solve2()
{
    expr_p exprs = new_expr('=', 2026);
    for (int i = n-1; i >= 0; i--)
    {
        char *s = d[i] + 6;
        char oper = ' ';
        num_t x = 0;
        if (strncmp(s, "acc + ", 6) == 0)
        {
            s += 6;
            x = parse_number(&s);
            oper = '+';
        }
        else
        {
            x = parse_number(&s);
            s += 6;
            oper = '-';
        }
        num_t c = 0;
        char cond = ' ';
        if (strncmp(s, " if acc ", 8) == 0)
        {
            s += 8;
            cond = *s;
            if (cond == '<' || cond == '>')
                s += 2;
            c = parse_number(&s);
        }
        printf("%c %lld %c %lld\n", oper, x, cond, c);
        if (oper == '+' && cond == ' ')
            for (expr_p expr = exprs; expr != NULL; expr = expr->next)
                expr->value -= x;
        //else if (oper == '-' && cond == '<')
        //{
        //    for (expr_p expr = exprs; expr != NULL; expr = expr->next)
        //        if (expr->cond == '=')
        //            expr->value = x - expr->value;
        //    expr_p expr = new_expr('>
        //}
        else
            break;
        print(exprs);
    }
}

```

At 6:56, it is not something with conditions, but just a list of numbers;

```c
typedef struct list_s list_t, *list_p;
struct list_s
{
    num_t value;
    list_p next;
};

void insert_item(list_p *ref_list, num_t v)
{
    while ((*ref_list) != NULL && (*ref_list)->value < v)
        ref_list = &(*ref_list)->next;
    if ((*ref_list) == NULL || (*ref_list)->value > v)
    {
        list_p item = (list_p)malloc(sizeof(list_t));
        item->value = v;
        item->next = (*ref_list);
        *ref_list = item;
    }
}

void solve2()
{
    list_p list = NULL;
    insert_item(&list, 2026);
    for (int i = n-1; i >= 0; i--)
    {
        char *s = d[i] + 6;
        char oper = ' ';
        num_t x = 0;
        if (strncmp(s, "acc + ", 6) == 0)
        {
            s += 6;
            x = parse_number(&s);
            oper = '+';
        }
        else
        {
            x = parse_number(&s);
            s += 6;
            oper = '-';
        }
        num_t c = 0;
        char cond = ' ';
        if (strncmp(s, " if acc ", 8) == 0)
        {
            s += 8;
            cond = *s;
            if (cond == '<' || cond == '>')
                s += 2;
            c = parse_number(&s);
        }
        printf("%c %lld %c %lld\n", oper, x, cond, c);
        if (oper == '+')
        {
            if (cond == ' ')
                for (list_p item = list; item != NULL; item = item->next)
                    item->value -= x;
            else if (cond == '<')
            {
                list_p new_list = NULL;
                for (list_p item = list; item != NULL; item = item->next)
                {
                    num_t value = item->value - x;
                    if (value < c)
                        insert_item(&new_list, value);
                    if (item->value >= c)
                        insert_item(&new_list, item->value);
                }
                list = new_list;
            }
            else //if (cond == '>')
            {
                list_p new_list = NULL;
                for (list_p item = list; item != NULL; item = item->next)
                {
                    num_t value = item->value - x;
                    if (value > c)
                        insert_item(&new_list, value);
                    if (item->value <= c)
                        insert_item(&new_list, item->value);
                }
                list = new_list;
            }
        }
        else
        {
            if (cond == ' ')
                for (list_p item = list; item != NULL; item = item->next)
                    item->value = x - item->value;
            else if (cond == '<')
            {
                list_p new_list = NULL;
                for (list_p item = list; item != NULL; item = item->next)
                {
                    num_t value = x - item->value;
                    if (value < c)
                        insert_item(&new_list, value);
                    if (item->value >= c)
                        insert_item(&new_list, item->value);
                }
                list = new_list;
            }
            else //if (cond == '>')
            {
                list_p new_list = NULL;
                for (list_p item = list; item != NULL; item = item->next)
                {
                    num_t value = x - item->value;
                    if (value > c)
                        insert_item(&new_list, value);
                    if (item->value <= c)
                        insert_item(&new_list, item->value);
                }
                list = new_list;
            }
        }
        for (list_p item = list; item != NULL; item = item->next)
            printf(" %lld", item->value);
        printf("\n");
    }
    int count = 0;
    for (list_p item = list; item != NULL; item = item->next)
        count++;
    printf("%d\n", count);
}
```

At 7:26, that returns the correct answer for the sample input.

```c
bool use_sample = TRUE;
```

At 7:28, it looks like we will need ranges anyway. It is about
ranges of numbers.

```c
void insert_number(range_p *ref_range, num_t v)
{
    for (; (*ref_range) != NULL; ref_range = &(*ref_range)->next)
    {
        if (v < (*ref_range)->from - 1)
            break;
        if (v == (*ref_range)->from - 1)
        {
            (*ref_range)->from = v;
            return;
        }
        if ((*ref_range)->from <= v && v <= (*ref_range)->to)
            return;
        if (v == (*ref_range)->to + 1)
        {
            if ((*ref_range)->next != NULL && v == (*ref_range)->next->from - 1)
            {
                (*ref_range)->next->from = (*ref_range)->from;
                (*ref_range) = (*ref_range)->next;
            }
            else
                (*ref_range)->to = v;
            return;
        }
    }

    range_p item = (range_p)malloc(sizeof(range_t));
    item->from = v;
    item->to = v;
    item->next = (*ref_range);
    *ref_range = item;
}

void solve2()
{
    range_p ranges = NULL;
    insert_number(&ranges, 2026);
    for (int i = n-1; i >= 0; i--)
    {
        char *s = d[i] + 6;
        char oper = ' ';
        num_t x = 0;
        if (strncmp(s, "acc + ", 6) == 0)
        {
            s += 6;
            x = parse_number(&s);
            oper = '+';
        }
        else
        {
            x = parse_number(&s);
            s += 6;
            oper = '-';
        }
        num_t c = 0;
        char cond = ' ';
        if (strncmp(s, " if acc ", 8) == 0)
        {
            s += 8;
            cond = *s;
            if (cond == '<' || cond == '>')
                s += 2;
            c = parse_number(&s);
        }
        printf("%c %lld %c %lld\n", oper, x, cond, c);
        if (oper == '+')
        {
            if (cond == ' ')
                for (range_p item = ranges; item != NULL; item = item->next)
                {
                    item->from -= x;
                    item->to -= x;
                }
            else if (cond == '<')
            {
                range_p new_ranges = NULL;
                for (range_p item = ranges; item != NULL; item = item->next)
                    for (num_t value = item->from; value <= item->to; value++)
                    {
                        num_t new_value = value - x;
                        if (new_value < c)
                            insert_number(&new_ranges, new_value);
                        if (value >= c)
                            insert_number(&new_ranges, value);
                    }
                ranges = new_ranges;
            }
            else //if (cond == '>')
            {
                range_p new_ranges = NULL;
                for (range_p item = ranges; item != NULL; item = item->next)
                    for (num_t value = item->from; value <= item->to; value++)
                    {
                        num_t new_value = value - x;
                        if (new_value > c)
                            insert_number(&new_ranges, new_value);
                        if (value <= c)
                            insert_number(&new_ranges, value);
                    }
                ranges = new_ranges;
            }
        }
        else
        {
            if (cond == ' ')
            {
                range_p new_ranges = NULL;
                for (range_p item = ranges; item != NULL; item = item->next)
                    for (num_t value = item->from; value <= item->to; value++)
                        insert_number(&new_ranges, x - value);
                ranges = new_ranges;
            }
            else if (cond == '<')
            {
                range_p new_ranges = NULL;
                for (range_p item = ranges; item != NULL; item = item->next)
                    for (num_t value = item->from; value <= item->to; value++)
                    {
                        num_t new_value = x - value;
                        if (new_value < c)
                            insert_number(&new_ranges, new_value);
                        if (value >= c)
                            insert_number(&new_ranges, value);
                    }
                ranges = new_ranges;
            }
            else //if (cond == '>')
            {
                range_p new_ranges = NULL;
                for (range_p item = ranges; item != NULL; item = item->next)
                    for (num_t value = item->from; value <= item->to; value++)
                    {
                        num_t new_value = x - value;
                        if (new_value > c)
                            insert_number(&new_ranges, new_value);
                        if (value <= c)
                            insert_number(&new_ranges, value);
                    }
                ranges = new_ranges;
            }
        }
        for (range_p item = ranges; item != NULL; item = item->next)
            printf(" %lld-%lld", item->from, item->to);
        printf("\n");
    }
    num_t count = 0;
    for (range_p item = ranges; item != NULL; item = item->next)
        count += item->to - item->from + 1;
    printf("%lld\n", count);
}

bool use_sample = TRUE;
```

At 7:51, that returns the correct answer for the sample input.
```c
bool use_sample = FALSE;
```

At 7:56, still very slow as the ranges are very large.

I took some break between 8:30 and 11:00.

```c
void insert_range(range_p *ref_range, num_t f, num_t t)
{
    if (f > t)
        return;
    //printf(" before: ");
    //range_p *keep = ref_range;
    //for (range_p item = *keep; item != NULL; item = item->next)
    //    printf(" %lld-%lld", item->from, item->to);
    //printf("\n");
    //printf("insert range %lld - %lld\n", f, t);
    for (; (*ref_range) != NULL; ref_range = &(*ref_range)->next)
    {
        if (t < (*ref_range)->from - 1)
            break;
        if (f <= (*ref_range)->to + 1 && (*ref_range)->from - 1 <= t)
        {
            if (f < (*ref_range)->from)
                (*ref_range)->from = f;
            if ((*ref_range)->to < t)
                (*ref_range)->to = t;
            
            while ((*ref_range)->next != NULL && (*ref_range)->next->from - 1 <= t)
            {
                if ((*ref_range)->to < (*ref_range)->next->to)
                    (*ref_range)->to = (*ref_range)->next->to;
                (*ref_range)->next = (*ref_range)->next->next;
            }
            //printf("1 after: ");
            //for (range_p item = *keep; item != NULL; item = item->next)
            //    printf(" %lld-%lld", item->from, item->to);
            //printf("\n");
            return;
        }
    }

    range_p item = (range_p)malloc(sizeof(range_t));
    item->from = f;
    item->to = t;
    item->next = (*ref_range);
    *ref_range = item;

    //printf("3 after: ");
    //for (range_p item = *keep; item != NULL; item = item->next)
    //    printf(" %lld-%lld", item->from, item->to);
    //printf("\n");
}

void solve2()
{
    range_p ranges = NULL;
    insert_range(&ranges, 2026, 2026);
    for (int i = n-1; i >= 0; i--)
    {
        char *s = d[i] + 6;
        char oper = ' ';
        num_t x = 0;
        if (strncmp(s, "acc + ", 6) == 0)
        {
            s += 6;
            x = parse_number(&s);
            oper = '+';
        }
        else
        {
            x = parse_number(&s);
            s += 6;
            oper = '-';
        }
        num_t c = 0;
        char cond = ' ';
        if (strncmp(s, " if acc ", 8) == 0)
        {
            s += 8;
            cond = *s;
            if (cond == '<' || cond == '>')
                s += 2;
            c = parse_number(&s);
        }
        printf("%c %lld %c %lld\n", oper, x, cond, c);
        if (oper == '+')
        {
            if (cond == ' ')
                for (range_p item = ranges; item != NULL; item = item->next)
                {
                    item->from -= x;
                    item->to -= x;
                }
            else if (cond == '<')
            {
                range_p new_ranges = NULL;
                for (range_p item = ranges; item != NULL; item = item->next)
                {
                    num_t new_from = item->from - x;
                    num_t new_to = item->to - x;
                    if (new_from < c)
                        insert_range(&new_ranges, new_from, new_to <= c-1 ? new_to : c-1);
                    if (c <= item->to)
                        insert_range(&new_ranges, item->from < c ? c : item->from, item->to);
                }
                ranges = new_ranges;
            }
            else //if (cond == '>')
            {
                range_p new_ranges = NULL;
                for (range_p item = ranges; item != NULL; item = item->next)
                {
                    num_t new_from = item->from - x;
                    num_t new_to = item->to - x;
                    if (c < new_to)
                        insert_range(&new_ranges, c+1 <= new_from ? new_from : c+1, new_to);
                    if (item->from <= c)
                        insert_range(&new_ranges, item->from, item->to < c ? item->to : c);
                }
                ranges = new_ranges;
            }
        }
        else
        {
            if (cond == ' ')
            {
                range_p new_ranges = NULL;
                for (range_p item = ranges; item != NULL; item = item->next)
                    insert_range(&new_ranges, x - item->to, x - item->from);
                ranges = new_ranges;
            }
            else if (cond == '<')
            {
                range_p new_ranges = NULL;
                for (range_p item = ranges; item != NULL; item = item->next)
                {
                    num_t new_from = x - item->to;
                    num_t new_to = x - item->from;
                    if (new_from < c)
                        insert_range(&new_ranges, new_from, new_to <= c-1 ? new_to : c-1);
                    if (c <= item->to)
                        insert_range(&new_ranges, item->from < c ? c : item->from, item->to);
                }
                ranges = new_ranges;
            }
            else //if (cond == '>')
            {
                range_p new_ranges = NULL;
                for (range_p item = ranges; item != NULL; item = item->next)
                {
                    num_t new_from = x - item->to;
                    num_t new_to = x - item->from;
                    if (c < new_to)
                        insert_range(&new_ranges, c+1 <= new_from ? new_from : c+1, new_to);
                    if (item->from <= c)
                        insert_range(&new_ranges, item->from, item->to < c ? item->to : c);
                }
                ranges = new_ranges;
            }
        }
        for (range_p item = ranges; item != NULL; item = item->next)
            printf(" %lld-%lld", item->from, item->to);
        printf("\n");
    }
    num_t count = 0;
    for (range_p item = ranges; item != NULL; item = item->next)
        count += item->to - item->from + 1;
    printf("%lld\n", count);
}

bool use_sample = FALSE;
```

At 12:46:22, I submitted the correct answer returned by the
above code. I was a little surprised that it was corrected as
I could hardly not believe I had not made a one off error.

### Executing this page

The command to process this markdown file, is:
```
../IParse/software/MarkDownC Std.md Day11.md >day11.c; gcc -g -Wall day11.c -o day11; ./day11
```
I run the bash file [`runOnSave.sh`](runOnSave.sh) with `11` as the argument,
which everytime when I save this file, runs the above command and shows the
result or the first compile errors, if there are any.

The C file that is compiled is [day11.c](day11.c).



