# Day 7 of Advent of Code 2026

The code below makes use of [a standard library](Std.md), which
also contains the `main` function that reads the input in the global variable `d`
where `n` contains the number of lines and `m` the length of the longest line,
and than calls the function `solve1` and `solve2`.

```c
void solve1()
{
    printf("%d %d\n", n, m);
}
```

At 6:07, there are 822 lines in my input. Let try a dumb recursive
function first (with no memorization.

```c

void coordFor(const char *name, int *x, int *y)
{
    int len = strlen(name);
    for (int i = 0; i < n; i++)
    {
        char *s = d[i];
        if (s[len] == ' ' && strncmp(s, name, len) == 0)
        {
            s += len + 4;
            if (strncmp(s, "between ", 8) == 0)
            {
                s += 8;
                char fname[20];
                int i = 0;
                while (*s != ' ')
                    fname[i++] = *s++;
                fname[i] = '\0';
                int fx, fy;
                coordFor(fname, &fx, &fy);
                s += 5;
                char sname[20]; 
                i = 0;
                while (*s != ' ')
                    sname[i++] = *s++;
                sname[i] = '\0';
                int sx, sy;
                coordFor(sname, &sx, &sy);
                *x = (fx + sx) / 2;
                *y = (fy + sy) / 2;
            }
            else if (*s == '+' || *s == '-')
            {
                if (*s == '+') s++;
                int dx = parse_number(&s);
                s++;
                if (*s == '+') s++;
                int dy = parse_number(&s);
                s += 6;
                char fname[20];
                int i = 0;
                while (*s != ' ')
                    fname[i++] = *s++;
                fname[i] = '\0';
                int fx, fy;
                coordFor(fname, &fx, &fy);
                *x = dx + fx;
                *y = dy + fy;
            }
            else if (strncmp(s, "at ", 3) == 0)
            {
                s += 3;
                *x = parse_number(&s);
                s++;
                *y = parse_number(&s);
            }
            else
            {
                printf("Cannot parse %s\n", d[i]);
                exit(-1);
            }
        }
        break;
    }
    printf("Could not find '%s'\n", name);
    exit(-1);
}
            

void solve1()
{
    int x, y;
    coordFor("SHOVEL", &x, &y);
    printf("%d,%d\n", x, y);
}
```

At 6:24, this prints Could not find 'SHOVEL'.

```c

void coordFor(const char *name, int *x, int *y)
{
    int len = strlen(name);
    for (int i = 0; i < n; i++)
    {
        char *s = d[i];
        //printf("'%c' at %d in '%s'\n", s[len], len, s);
        if (s[len] == ' ' && strncmp(s, name, len) == 0)
        {
            s += len + 4;
            if (strncmp(s, "between ", 8) == 0)
            {
                s += 8;
                char fname[20];
                int i = 0;
                while (*s != ' ')
                    fname[i++] = *s++;
                fname[i] = '\0';
                int fx, fy;
                coordFor(fname, &fx, &fy);
                s += 5;
                char sname[20]; 
                i = 0;
                while (*s != ' ')
                    sname[i++] = *s++;
                sname[i] = '\0';
                int sx, sy;
                coordFor(sname, &sx, &sy);
                *x = (fx + sx) / 2;
                *y = (fy + sy) / 2;
            }
            else if (*s == '+' || *s == '-')
            {
                if (*s == '+') s++;
                int dx = parse_number(&s);
                s++;
                if (*s == '+') s++;
                int dy = parse_number(&s);
                s += 6;
                char fname[20];
                int i = 0;
                while (*s != ' ')
                    fname[i++] = *s++;
                fname[i] = '\0';
                int fx, fy;
                coordFor(fname, &fx, &fy);
                *x = dx + fx;
                *y = dy + fy;
            }
            else if (strncmp(s, "at ", 3) == 0)
            {
                s += 3;
                *x = parse_number(&s);
                s++;
                *y = parse_number(&s);
            }
            else
            {
                printf("Cannot parse %s\n", d[i]);
                exit(-1);
            }
            break;
        }
    }
    printf("Could not find '%s'\n", name);
    exit(-1);
}
            
```

The `break` was at the wrong place. 
At 6:28, it returns that it cannot find some name.

```c

void coordFor(const char *name, int *x, int *y)
{
    int len = strlen(name);
    printf("Search for '%s' len %d\n", name, len);
    for (int i = 0; i < n; i++)
    {
        char *s = d[i];
        if (s[len] == ' ' && strncmp(s, name, len) == 0)
        {
            printf("Found '%c' at %d in '%s'\n", s[len], len, s);
            s += len + 4;
            
            if (strncmp(s, "between ", 8) == 0)
            {
                s += 8;
                char fname[20];
                int i = 0;
                while ('A' <= *s && *s <= 'Z')
                    fname[i++] = *s++;
                fname[i] = '\0';
                int fx, fy;
                coordFor(fname, &fx, &fy);
                s += 5;
                char sname[20]; 
                i = 0;
                while ('A' <= *s && *s <= 'Z')
                    sname[i++] = *s++;
                sname[i] = '\0';
                int sx, sy;
                coordFor(sname, &sx, &sy);
                *x = (fx + sx) / 2;
                *y = (fy + sy) / 2;
            }
            else if (*s == '+' || *s == '-')
            {
                if (*s == '+') s++;
                int dx = parse_number(&s);
                s++;
                if (*s == '+') s++;
                int dy = parse_number(&s);
                s += 6;
                char fname[20];
                int i = 0;
                while ('A' <= *s && *s <= 'Z')
                    fname[i++] = *s++;
                fname[i] = '\0';
                int fx, fy;
                coordFor(fname, &fx, &fy);
                *x = dx + fx;
                *y = dy + fy;
            }
            else if (strncmp(s, "at ", 3) == 0)
            {
                s += 3;
                *x = parse_number(&s);
                s++;
                *y = parse_number(&s);
            }
            else
            {
                printf("Cannot parse %s\n", d[i]);
                exit(-1);
            }
            return;
        }
    }
    printf("Could not find '%s'\n", name);
    exit(-1);
}

```

At 6:40:54, I submitted the correct answer with the above code.

### Second part of the puzzle.

```c
void solve2()
{
    int x, y;
    coordFor("X", &x, &y);
    printf("%d,%d\n", x, y);
}

```

At 6:48, I got some idea.

```c
void coordFor(const char *name, int *x, int *y)
{
    int len = strlen(name);
    printf("Search for '%s' len %d\n", name, len);
    for (int i = 0; i < n; i++)
    {
        char *s = d[i];
        if (s[len] == ' ' && strncmp(s, name, len) == 0)
        {
            //printf("Found '%c' at %d in '%s'\n", s[len], len, s);
            s += len + 4;
            
            if (strncmp(s, "between ", 8) == 0)
            {
                s += 8;
                char fname[20];
                int i = 0;
                while ('A' <= *s && *s <= 'Z')
                    fname[i++] = *s++;
                fname[i] = '\0';
                int fx, fy;
                coordFor(fname, &fx, &fy);
                s += 5;
                char sname[20]; 
                i = 0;
                while ('A' <= *s && *s <= 'Z')
                    sname[i++] = *s++;
                sname[i] = '\0';
                int sx, sy;
                coordFor(sname, &sx, &sy);
                *x = (fx + sx) / 2;
                *y = (fy + sy) / 2;
            }
            else if (*s == '+' || *s == '-')
            {
                if (*s == '+') s++;
                int dx = parse_number(&s);
                s++;
                if (*s == '+') s++;
                int dy = parse_number(&s);
                s += 6;
                char fname[20];
                int i = 0;
                while ('A' <= *s && *s <= 'Z')
                    fname[i++] = *s++;
                fname[i] = '\0';
                int fx, fy;
                coordFor(fname, &fx, &fy);
                *x = dx + fx;
                *y = dy + fy;
            }
            else if (strncmp(s, "at ", 3) == 0)
            {
                s += 3;
                *x = parse_number(&s);
                s++;
                *y = parse_number(&s);
            }
            else
            {
                printf("Cannot parse %s\n", d[i]);
                exit(-1);
            }
            return;
        }
    }
    for (int i = 0; i < n; i++)
    {
        char *s = d[i];
        int slen = strlen(s);
        //printf("LINE '%s' %d\n", s, slen);
        if (s[slen - len - 1] == ' ' && strcmp(s + slen - len, name) == 0)
        {
            //printf("Found '%s'\n", s);
            char fname[20];
            int i = 0;
            while ('A' <= *s && *s <= 'Z')
                fname[i++] = *s++;
            fname[i] = '\0';
            int fx, fy;
            coordFor(fname, &fx, &fy);
            if (*s == '+' || *s == '-')
            {
                if (*s == '+') s++;
                int dx = parse_number(&s);
                s++;
                if (*s == '+') s++;
                int dy = parse_number(&s);
                *x = fx - dx;
                *y = fy - dy;
            }
            else
            {
                printf("Cannot parse %s\n", d[i]);
                exit(-1);
            }
            return;
        }
    }
    printf("Could not find '%s'\n", name);
    exit(-1);
}
```
At 7:01, this results in a stack overflow.

```c
void coordFor(const char *name, int *x, int *y)
{
    int len = strlen(name);
    printf("Search for '%s' len %d\n", name, len);
    for (int i = 0; i < n; i++)
    {
        char *s = d[i];
        if (s[len] == ' ' && strncmp(s, name, len) == 0)
        {
            //printf("Found '%c' at %d in '%s'\n", s[len], len, s);
            s += len + 4;
            
            if (strncmp(s, "between ", 8) == 0)
            {
                s += 8;
                char fname[20];
                int i = 0;
                while ('A' <= *s && *s <= 'Z')
                    fname[i++] = *s++;
                fname[i] = '\0';
                int fx, fy;
                coordFor(fname, &fx, &fy);
                s += 5;
                char sname[20]; 
                i = 0;
                while ('A' <= *s && *s <= 'Z')
                    sname[i++] = *s++;
                sname[i] = '\0';
                int sx, sy;
                coordFor(sname, &sx, &sy);
                *x = (fx + sx) / 2;
                *y = (fy + sy) / 2;
            }
            else if (*s == '+' || *s == '-')
            {
                if (*s == '+') s++;
                int dx = parse_number(&s);
                s++;
                if (*s == '+') s++;
                int dy = parse_number(&s);
                s += 6;
                char fname[20];
                int i = 0;
                while ('A' <= *s && *s <= 'Z')
                    fname[i++] = *s++;
                fname[i] = '\0';
                int fx, fy;
                coordFor(fname, &fx, &fy);
                *x = dx + fx;
                *y = dy + fy;
            }
            else if (strncmp(s, "at ", 3) == 0)
            {
                s += 3;
                *x = parse_number(&s);
                s++;
                *y = parse_number(&s);
            }
            else
            {
                printf("Cannot parse %s\n", d[i]);
                exit(-1);
            }
            return;
        }
        else
        {
            int slen = strlen(s);
            //printf("LINE '%s' %d\n", s, slen);
            if (s[slen - len - 1] == ' ' && strcmp(s + slen - len, name) == 0)
            {
                //printf("Found '%s'\n", s);
                char fname[20];
                int i = 0;
                while ('A' <= *s && *s <= 'Z')
                    fname[i++] = *s++;
                fname[i] = '\0';
                int fx, fy;
                coordFor(fname, &fx, &fy);
                if (*s == '+' || *s == '-')
                {
                    if (*s == '+') s++;
                    int dx = parse_number(&s);
                    s++;
                    if (*s == '+') s++;
                    int dy = parse_number(&s);
                    *x = fx - dx;
                    *y = fy - dy;
                }
                else
                {
                    printf("Cannot parse %s\n", d[i]);
                    exit(-1);
                }
                return;
            }
        }
    }
    printf("Could not find '%s'\n", name);
    exit(-1);
}
```

At 7:09, it still keeps running in circles.

```c
void coordFor2(const char *name, const char *from, int *x, int *y)
{
    int len = strlen(name);
    printf("Search for '%s' len %d from '%s'\n", name, len, from);
    for (int i = 0; i < n; i++)
    {
        char *s = d[i];
        if (s[len] == ' ' && strncmp(s, name, len) == 0)
        {
            //printf("Found '%c' at %d in '%s'\n", s[len], len, s);
            s += len + 4;
            
            if (strncmp(s, "between ", 8) == 0)
            {
                s += 8;
                char fname[20];
                int i = 0;
                while ('A' <= *s && *s <= 'Z')
                    fname[i++] = *s++;
                fname[i] = '\0';
                int fx, fy;
                coordFor2(fname, NULL, &fx, &fy);
                s += 5;
                char sname[20]; 
                i = 0;
                while ('A' <= *s && *s <= 'Z')
                    sname[i++] = *s++;
                sname[i] = '\0';
                int sx, sy;
                coordFor2(sname, NULL, &sx, &sy);
                *x = (fx + sx) / 2;
                *y = (fy + sy) / 2;
            }
            else if (*s == '+' || *s == '-')
            {
                if (*s == '+') s++;
                int dx = parse_number(&s);
                s++;
                if (*s == '+') s++;
                int dy = parse_number(&s);
                s += 6;
                char fname[20];
                int i = 0;
                while ('A' <= *s && *s <= 'Z')
                    fname[i++] = *s++;
                fname[i] = '\0';
                int fx, fy;
                coordFor2(fname, name, &fx, &fy);
                *x = dx + fx;
                *y = dy + fy;
            }
            else if (strncmp(s, "at ", 3) == 0)
            {
                s += 3;
                *x = parse_number(&s);
                s++;
                *y = parse_number(&s);
            }
            else
            {
                printf("Cannot parse %s\n", d[i]);
                exit(-1);
            }
            return;
        }
        else
        {
            int slen = strlen(s);
            //printf("LINE '%s' %d\n", s, slen);
            if (s[slen - len - 1] == ' ' && strcmp(s + slen - len, name) == 0)
            {
                //printf("Found '%s'\n", s);
                char fname[20];
                int i = 0;
                while ('A' <= *s && *s <= 'Z')
                    fname[i++] = *s++;
                fname[i] = '\0';
                int fx, fy;
                if (from != NULL && strcmp(fname, from) != 0)
                {
                    coordFor2(fname, name, &fx, &fy);
                    if (*s == '+' || *s == '-')
                    {
                        if (*s == '+') s++;
                        int dx = parse_number(&s);
                        s++;
                        if (*s == '+') s++;
                        int dy = parse_number(&s);
                        *x = fx - dx;
                        *y = fy - dy;
                    }
                    else
                    {
                        printf("Cannot parse %s\n", d[i]);
                        exit(-1);
                    }
                }
                return;
            }
        }
    }
    printf("Could not find '%s'\n", name);
    exit(-1);
}

void solve2()
{
    int x, y;
    coordFor2("X", NULL, &x, &y);
    printf("%d,%d\n", x, y);
}


```
At 7:17, restore old version of `coordFor`:

```c
void coordFor(const char *name, int *x, int *y)
{
    int len = strlen(name);
    printf("Search for '%s' len %d\n", name, len);
    for (int i = 0; i < n; i++)
    {
        char *s = d[i];
        if (s[len] == ' ' && strncmp(s, name, len) == 0)
        {
            printf("Found '%c' at %d in '%s'\n", s[len], len, s);
            s += len + 4;
            
            if (strncmp(s, "between ", 8) == 0)
            {
                s += 8;
                char fname[20];
                int i = 0;
                while ('A' <= *s && *s <= 'Z')
                    fname[i++] = *s++;
                fname[i] = '\0';
                int fx, fy;
                coordFor(fname, &fx, &fy);
                s += 5;
                char sname[20]; 
                i = 0;
                while ('A' <= *s && *s <= 'Z')
                    sname[i++] = *s++;
                sname[i] = '\0';
                int sx, sy;
                coordFor(sname, &sx, &sy);
                *x = (fx + sx) / 2;
                *y = (fy + sy) / 2;
            }
            else if (*s == '+' || *s == '-')
            {
                if (*s == '+') s++;
                int dx = parse_number(&s);
                s++;
                if (*s == '+') s++;
                int dy = parse_number(&s);
                s += 6;
                char fname[20];
                int i = 0;
                while ('A' <= *s && *s <= 'Z')
                    fname[i++] = *s++;
                fname[i] = '\0';
                int fx, fy;
                coordFor(fname, &fx, &fy);
                *x = dx + fx;
                *y = dy + fy;
            }
            else if (strncmp(s, "at ", 3) == 0)
            {
                s += 3;
                *x = parse_number(&s);
                s++;
                *y = parse_number(&s);
            }
            else
            {
                printf("Cannot parse %s\n", d[i]);
                exit(-1);
            }
            return;
        }
    }
    printf("Could not find '%s'\n", name);
    exit(-1);
}
            
```

At 7:08, that returned a strange looking and incorrect result.

```c
void coordFor2(const char *name, const char *from, int *x, int *y)
{
    int len = strlen(name);
    printf("Search for '%s' len %d from '%s'\n", name, len, from);
    for (int i = 0; i < n; i++)
    {
        char *s = d[i];
        if (s[len] == ' ' && strncmp(s, name, len) == 0)
        {
            //printf("Found '%c' at %d in '%s'\n", s[len], len, s);
            s += len + 4;
            
            if (strncmp(s, "between ", 8) == 0)
            {
                s += 8;
                char fname[20];
                int i = 0;
                while ('A' <= *s && *s <= 'Z')
                    fname[i++] = *s++;
                fname[i] = '\0';
                int fx, fy;
                coordFor2(fname, NULL, &fx, &fy);
                s += 5;
                char sname[20]; 
                i = 0;
                while ('A' <= *s && *s <= 'Z')
                    sname[i++] = *s++;
                sname[i] = '\0';
                int sx, sy;
                coordFor2(sname, NULL, &sx, &sy);
                *x = (fx + sx) / 2;
                *y = (fy + sy) / 2;
            }
            else if (*s == '+' || *s == '-')
            {
                if (*s == '+') s++;
                int dx = parse_number(&s);
                s++;
                if (*s == '+') s++;
                int dy = parse_number(&s);
                s += 6;
                char fname[20];
                int i = 0;
                while ('A' <= *s && *s <= 'Z')
                    fname[i++] = *s++;
                fname[i] = '\0';
                int fx, fy;
                coordFor2(fname, name, &fx, &fy);
                *x = dx + fx;
                *y = dy + fy;
            }
            else if (strncmp(s, "at ", 3) == 0)
            {
                s += 3;
                *x = parse_number(&s);
                s++;
                *y = parse_number(&s);
            }
            else
            {
                printf("Cannot parse %s\n", d[i]);
                exit(-1);
            }
            return;
        }
        else
        {
            int slen = strlen(s);
            //printf("LINE '%s' %d\n", s, slen);
            if (s[slen - len - 1] == ' ' && strcmp(s + slen - len, name) == 0)
            {
                printf("Found '%s'\n", s);
                char fname[20];
                int j = 0;
                while ('A' <= *s && *s <= 'Z')
                    fname[j++] = *s++;
                fname[j] = '\0';
                int fx, fy;
                if (from != NULL && strcmp(fname, from) != 0)
                {
                    coordFor2(fname, name, &fx, &fy);
                    if (*s == '+' || *s == '-')
                    {
                        if (*s == '+') s++;
                        int dx = parse_number(&s);
                        s++;
                        if (*s == '+') s++;
                        int dy = parse_number(&s);
                        *x = fx - dx;
                        *y = fy - dy;
                        printf("'%s' %d %d %d %d\n", d[i], fx, fy, dx, dy);
                    }
                    else
                    {
                        printf("Cannot parse %s\n", d[i]);
                        exit(-1);
                    }
                    return;
                }
            }
        }
    }
    printf("Could not find '%s'\n", name);
    exit(-1);
}
```

At 7:24, that still gets into a loop.

```c
void coordFor2(const char *name, const char *from, int *x, int *y)
{
    int len = strlen(name);
    printf("Search for '%s' len %d from '%s'\n", name, len, from);
    for (int i = 0; i < n; i++)
    {
        char *s = d[i];
        if (s[len] == ' ' && strncmp(s, name, len) == 0)
        {
            //printf("Found '%c' at %d in '%s'\n", s[len], len, s);
            s += len + 4;
            
            if (strncmp(s, "between ", 8) == 0)
            {
                s += 8;
                char fname[20];
                int i = 0;
                while ('A' <= *s && *s <= 'Z')
                    fname[i++] = *s++;
                fname[i] = '\0';
                int fx, fy;
                coordFor2(fname, NULL, &fx, &fy);
                s += 5;
                char sname[20]; 
                i = 0;
                while ('A' <= *s && *s <= 'Z')
                    sname[i++] = *s++;
                sname[i] = '\0';
                int sx, sy;
                coordFor2(sname, NULL, &sx, &sy);
                *x = (fx + sx) / 2;
                *y = (fy + sy) / 2;
                return;
            }
            else if (*s == '+' || *s == '-')
            {
                if (*s == '+') s++;
                int dx = parse_number(&s);
                s++;
                if (*s == '+') s++;
                int dy = parse_number(&s);
                s += 6;
                char fname[20];
                int i = 0;
                while ('A' <= *s && *s <= 'Z')
                    fname[i++] = *s++;
                fname[i] = '\0';
                if (from == NULL || strcmp(fname, from) != 0)
                {
                    int fx, fy;
                    coordFor2(fname, name, &fx, &fy);
                    *x = dx + fx;
                    *y = dy + fy;
                    return;
                }
            }
            else if (strncmp(s, "at ", 3) == 0)
            {
                s += 3;
                *x = parse_number(&s);
                s++;
                *y = parse_number(&s);
                return;
            }
            else
            {
                printf("Cannot parse %s\n", d[i]);
                exit(-1);
            }
        }
        else
        {
            int slen = strlen(s);
            //printf("LINE '%s' %d\n", s, slen);
            if (s[slen - len - 1] == ' ' && strcmp(s + slen - len, name) == 0)
            {
                printf("Found '%s'\n", s);
                char fname[20];
                int j = 0;
                while ('A' <= *s && *s <= 'Z')
                    fname[j++] = *s++;
                fname[j] = '\0';
                int fx, fy;
                if (from != NULL && strcmp(fname, from) != 0)
                {
                    coordFor2(fname, name, &fx, &fy);
                    if (*s == '+' || *s == '-')
                    {
                        if (*s == '+') s++;
                        int dx = parse_number(&s);
                        s++;
                        if (*s == '+') s++;
                        int dy = parse_number(&s);
                        *x = fx - dx;
                        *y = fy - dy;
                        printf("'%s' %d %d %d %d\n", d[i], fx, fy, dx, dy);
                    }
                    else
                    {
                        printf("Cannot parse %s\n", d[i]);
                        exit(-1);
                    }
                    return;
                }
            }
        }
    }
    printf("Could not find '%s'\n", name);
    exit(-1);
}
```

At 7:31, still does not work. I am considering another approach.

```c

bool solving[1000];

void coordFor2(const char *name, int *x, int *y)
{
    int len = strlen(name);
    printf("Search for '%s' len %d\n", name, len);
    for (int i = 0; i < n; i++)
        if (!solving[i])
        {
            solving[i] = TRUE;
            char *s = d[i];
            if (s[len] == ' ' && strncmp(s, name, len) == 0)
            {
                //printf("Found '%c' at %d in '%s'\n", s[len], len, s);
                s += len + 4;
                
                if (strncmp(s, "between ", 8) == 0)
                {
                    s += 8;
                    char fname[20];
                    int i = 0;
                    while ('A' <= *s && *s <= 'Z')
                        fname[i++] = *s++;
                    fname[i] = '\0';
                    int fx, fy;
                    coordFor2(fname, &fx, &fy);
                    s += 5;
                    char sname[20]; 
                    i = 0;
                    while ('A' <= *s && *s <= 'Z')
                        sname[i++] = *s++;
                    sname[i] = '\0';
                    int sx, sy;
                    coordFor2(sname, &sx, &sy);
                    *x = (fx + sx) / 2;
                    *y = (fy + sy) / 2;
                }
                else if (*s == '+' || *s == '-')
                {
                    if (*s == '+') s++;
                    int dx = parse_number(&s);
                    s++;
                    if (*s == '+') s++;
                    int dy = parse_number(&s);
                    s += 6;
                    char fname[20];
                    int i = 0;
                    while ('A' <= *s && *s <= 'Z')
                        fname[i++] = *s++;
                    fname[i] = '\0';
                    int fx, fy;
                    coordFor2(fname, &fx, &fy);
                    *x = dx + fx;
                    *y = dy + fy;
                }
                else if (strncmp(s, "at ", 3) == 0)
                {
                    s += 3;
                    *x = parse_number(&s);
                    s++;
                    *y = parse_number(&s);
                    return;
                }
                else
                {
                    printf("Cannot parse %s\n", d[i]);
                    exit(-1);
                }
            }
            else
            {
                int slen = strlen(s);
                //printf("LINE '%s' %d\n", s, slen);
                if (s[slen - len - 1] == ' ' && strcmp(s + slen - len, name) == 0)
                {
                    printf("Found '%s'\n", s);
                    char fname[20];
                    int j = 0;
                    while ('A' <= *s && *s <= 'Z')
                        fname[j++] = *s++;
                    fname[j] = '\0';
                    int fx, fy;
                    coordFor2(fname, &fx, &fy);
                    if (*s == '+' || *s == '-')
                    {
                        if (*s == '+') s++;
                        int dx = parse_number(&s);
                        s++;
                        if (*s == '+') s++;
                        int dy = parse_number(&s);
                        *x = fx - dx;
                        *y = fy - dy;
                        printf("'%s' %d %d %d %d\n", d[i], fx, fy, dx, dy);
                    }
                    else
                    {
                        printf("Cannot parse %s\n", d[i]);
                        exit(-1);
                    }
                }
            }
            solving[i] = FALSE;
        }
    printf("Could not find '%s'\n", name);
    exit(-1);
}

void solve2()
{
    for (int i = 0; i < n; i++)
        solving[i] = FALSE;
    int x, y;
    coordFor2("X", &x, &y);
    printf("%d,%d\n", x, y);
}
```

At 7:39, that seems to avoid the looping, but the problem is more complicated.

```c

struct
{
    char name[20];
    int x;
    int y;
} solved[1000];
int nr_solved = 0;

bool coordFor2(const char *name, int *x, int *y)
{
    for (int i = 0; i < nr_solved; i++)
        if (strcmp(name, solved[i].name) == 0)
        {
            *x = solved[i].x;
            *y = solved[i].y;
            return TRUE;
        }
        
    int len = strlen(name);
    printf("Search for '%s' len %d\n", name, len);
    for (int i = 0; i < n; i++)
        if (!solving[i])
        {
            solving[i] = TRUE;
            char *s = d[i];
            char *found = strstr(s, name);
            if (   found != 0
                && (found == s || found[-1] == ' ')
                && (found[len] == '\0' || found[len] == ' '))
            {
                char name1[20];
                int j = 0;
                while ('A' <= *s && *s <= 'Z')
                    name1[j++] = *s++;
                name1[j] = '\0';
                bool value1 = strcmp(name, name1) != 0;
                int x1, y1;
                if (value1)
                    coordFor2(name1, &x1, &y1);
                s += 4;
                if (strncmp(s, "between ", 8) == 0)
                {
                    s += 8;
                    char name2[20];
                    int j = 0;
                    while ('A' <= *s && *s <= 'Z')
                        name2[j++] = *s++;
                    name2[j] = '\0';
                    bool value2 = strcmp(name, name2) != 0;
                    int x2, y2;
                    if (value2)
                        coordFor2(name2, &x2, &y2);
                    s += 5;
                    char name3[20]; 
                    j = 0;
                    while ('A' <= *s && *s <= 'Z')
                        name3[j++] = *s++;
                    name3[j] = '\0';
                    bool value3 = strcmp(name, name3) != 0;
                    int x3, y3;
                    if (value3)
                        coordFor2(name3, &x3, &y3);
                    if (!value1 && value2 && value3)
                    {
                        *x = (x2 + x3) / 2;
                        *y = (y2 + y3) / 2;
                    }
                    else if (value1 && !value2 && value3)
                    {
                        *x = 2 * x1 - x3;
                        *y = 2 * y1 - y3; 
                    }
                    else if (value1 && value2 && !value3)
                    {
                        *x = 2 * x1 - x2;
                        *y = 2 * y1 - y2;  
                    }
                    else
                    {
                        printf("Cannot solve '%s'", d[i]);
                        exit(1);
                    }
                }
                else if (*s == '+' || *s == '-')
                {
                    if (*s == '+') s++;
                    int dx = parse_number(&s);
                    s++;
                    if (*s == '+') s++;
                    int dy = parse_number(&s);
                    s += 6;
                    char name2[20];
                    int j = 0;
                    while ('A' <= *s && *s <= 'Z')
                        name2[j++] = *s++;
                    name2[j] = '\0';
                    bool value2 = strcmp(name, name2) != 0;
                    int x2, y2;
                    if (value2)
                        coordFor2(name2, &x2, &y2);
                    if (!value1 && value2)
                    {
                        *x = x2 + dx;
                        *y = y2 + dy;
                    }
                    else if (value1 && !value2)
                    {
                        *x = x1 - dx;
                        *y = y1 - dy;
                    }
                    else
                    {
                        printf("Cannot solve '%s'\n", d[i]);
                        exit(1);
                    }
                }
                else if (strncmp(s, "at ", 3) == 0)
                {
                    s += 3;
                    *x = parse_number(&s);
                    s++;
                    *y = parse_number(&s);
                }
                else
                {
                    printf("Cannot parse '%s' from '%s'\n", d[i], s);
                    exit(-1);
                }
                strcpy(solved[nr_solved].name, name);
                solved[nr_solved].x = *s;
                solved[nr_solved].y = *y;
                nr_solved++;
                return TRUE;
            }
            solving[i] = FALSE;
        }
    return FALSE;
}

void solve2()
{
    for (int i = 0; i < n; i++)
        solving[i] = FALSE;
    int x, y;
    coordFor2("X", &x, &y);
    printf("%d,%d\n", x, y);
}
```

At 8:27, that did return an answer, but it was not correct.

```c
void coordFor2(const char *name, int *x, int *y)
{
    for (int i = 0; i < nr_solved; i++)
        if (strcmp(name, solved[i].name) == 0)
        {
            *x = solved[i].x;
            *y = solved[i].y;
            printf("%s = %d,%d (cached)\n", name, *x, *y); 
            return;
        }
        
    int len = strlen(name);
    //printf("Search for '%s' len %d\n", name, len);
    for (int i = 0; i < n; i++)
        if (!solving[i])
        {
            char *s = d[i];
            char *found = strstr(s, name);
            if (   found != 0
                && (found == s || found[-1] == ' ')
                && (found[len] == '\0' || found[len] == ' '))
            {
                solving[i] = TRUE;
                char name1[20];
                int j = 0;
                while ('A' <= *s && *s <= 'Z')
                    name1[j++] = *s++;
                name1[j] = '\0';
                bool value1 = strcmp(name, name1) != 0;
                int x1, y1;
                if (value1)
                    coordFor2(name1, &x1, &y1);
                s += 4;
                if (strncmp(s, "between ", 8) == 0)
                {
                    s += 8;
                    char name2[20];
                    int j = 0;
                    while ('A' <= *s && *s <= 'Z')
                        name2[j++] = *s++;
                    name2[j] = '\0';
                    bool value2 = strcmp(name, name2) != 0;
                    int x2, y2;
                    if (value2)
                        coordFor2(name2, &x2, &y2);
                    s += 5;
                    char name3[20]; 
                    j = 0;
                    while ('A' <= *s && *s <= 'Z')
                        name3[j++] = *s++;
                    name3[j] = '\0';
                    bool value3 = strcmp(name, name3) != 0;
                    int x3, y3;
                    if (value3)
                        coordFor2(name3, &x3, &y3);
                    if (!value1 && value2 && value3)
                    {
                        *x = (x2 + x3) / 2;
                        *y = (y2 + y3) / 2;
                    }
                    else if (value1 && !value2 && value3)
                    {
                        *x = 2 * x1 - x3;
                        *y = 2 * y1 - y3; 
                    }
                    else if (value1 && value2 && !value3)
                    {
                        *x = 2 * x1 - x2;
                        *y = 2 * y1 - y2;  
                    }
                    else
                    {
                        printf("Cannot solve '%s'", d[i]);
                        exit(1);
                    }
                }
                else if (*s == '+' || *s == '-')
                {
                    if (*s == '+') s++;
                    int dx = parse_number(&s);
                    s++;
                    if (*s == '+') s++;
                    int dy = parse_number(&s);
                    s += 6;
                    char name2[20];
                    int j = 0;
                    while ('A' <= *s && *s <= 'Z')
                        name2[j++] = *s++;
                    name2[j] = '\0';
                    bool value2 = strcmp(name, name2) != 0;
                    int x2, y2;
                    if (value2)
                        coordFor2(name2, &x2, &y2);
                    if (!value1 && value2)
                    {
                        *x = x2 + dx;
                        *y = y2 + dy;
                    }
                    else if (value1 && !value2)
                    {
                        *x = x1 - dx;
                        *y = y1 - dy;
                    }
                    else
                    {
                        printf("Cannot solve '%s'\n", d[i]);
                        exit(1);
                    }
                }
                else if (strncmp(s, "at ", 3) == 0)
                {
                    s += 3;
                    *x = parse_number(&s);
                    s++;
                    *y = parse_number(&s);
                }
                else
                {
                    printf("Cannot parse '%s' from '%s'\n", d[i], s);
                    exit(-1);
                }
                printf("%s = %d,%d from '%s'\n", name, *x, *y, d[i]); 
                strcpy(solved[nr_solved].name, name);
                solved[nr_solved].x = *x;
                solved[nr_solved].y = *y;
                nr_solved++;
                solving[i] = FALSE;
                return;
            }
        }
    return;
}
```

At 8:41, this returned two large negative numbers. Maybe I have to use large numbers.

```c
struct
{
    char name[20];
    num_t x;
    num_t y;
} solved[1000];

void coordFor2(const char *name, num_t *x, num_t *y)
{
    for (int i = 0; i < nr_solved; i++)
        if (strcmp(name, solved[i].name) == 0)
        {
            *x = solved[i].x;
            *y = solved[i].y;
            printf("%s = %d,%d (cached)\n", name, *x, *y); 
            return;
        }
        
    int len = strlen(name);
    //printf("Search for '%s' len %d\n", name, len);
    for (int i = 0; i < n; i++)
        if (!solving[i])
        {
            char *s = d[i];
            char *found = strstr(s, name);
            if (   found != 0
                && (found == s || found[-1] == ' ')
                && (found[len] == '\0' || found[len] == ' '))
            {
                solving[i] = TRUE;
                char name1[20];
                int j = 0;
                while ('A' <= *s && *s <= 'Z')
                    name1[j++] = *s++;
                name1[j] = '\0';
                bool value1 = strcmp(name, name1) != 0;
                num_t x1, y1;
                if (value1)
                    coordFor2(name1, &x1, &y1);
                s += 4;
                if (strncmp(s, "between ", 8) == 0)
                {
                    s += 8;
                    char name2[20];
                    int j = 0;
                    while ('A' <= *s && *s <= 'Z')
                        name2[j++] = *s++;
                    name2[j] = '\0';
                    bool value2 = strcmp(name, name2) != 0;
                    num_t x2, y2;
                    if (value2)
                        coordFor2(name2, &x2, &y2);
                    s += 5;
                    char name3[20]; 
                    j = 0;
                    while ('A' <= *s && *s <= 'Z')
                        name3[j++] = *s++;
                    name3[j] = '\0';
                    bool value3 = strcmp(name, name3) != 0;
                    num_t x3, y3;
                    if (value3)
                        coordFor2(name3, &x3, &y3);
                    if (!value1 && value2 && value3)
                    {
                        *x = (x2 + x3) / 2;
                        *y = (y2 + y3) / 2;
                    }
                    else if (value1 && !value2 && value3)
                    {
                        *x = 2 * x1 - x3;
                        *y = 2 * y1 - y3; 
                    }
                    else if (value1 && value2 && !value3)
                    {
                        *x = 2 * x1 - x2;
                        *y = 2 * y1 - y2;  
                    }
                    else
                    {
                        printf("Cannot solve '%s'", d[i]);
                        exit(1);
                    }
                }
                else if (*s == '+' || *s == '-')
                {
                    if (*s == '+') s++;
                    num_t dx = parse_number(&s);
                    s++;
                    if (*s == '+') s++;
                    num_t dy = parse_number(&s);
                    s += 6;
                    char name2[20];
                    int j = 0;
                    while ('A' <= *s && *s <= 'Z')
                        name2[j++] = *s++;
                    name2[j] = '\0';
                    bool value2 = strcmp(name, name2) != 0;
                    num_t x2, y2;
                    if (value2)
                        coordFor2(name2, &x2, &y2);
                    if (!value1 && value2)
                    {
                        *x = x2 + dx;
                        *y = y2 + dy;
                    }
                    else if (value1 && !value2)
                    {
                        *x = x1 - dx;
                        *y = y1 - dy;
                    }
                    else
                    {
                        printf("Cannot solve '%s'\n", d[i]);
                        exit(1);
                    }
                }
                else if (strncmp(s, "at ", 3) == 0)
                {
                    s += 3;
                    *x = parse_number(&s);
                    s++;
                    *y = parse_number(&s);
                }
                else
                {
                    printf("Cannot parse '%s' from '%s'\n", d[i], s);
                    exit(-1);
                }
                printf("%s = %d,%d from '%s'\n", name, *x, *y, d[i]); 
                strcpy(solved[nr_solved].name, name);
                solved[nr_solved].x = *x;
                solved[nr_solved].y = *y;
                nr_solved++;
                solving[i] = FALSE;
                return;
            }
        }
    return;
}

void solve2()
{
    for (int i = 0; i < n; i++)
        solving[i] = FALSE;
    num_t x, y;
    coordFor2("X", &x, &y);
    printf("%lld,%lld\n", x, y);
}

```

At 8:48, still did not return the correct answer.

```c
void coordFor2(const char *name, num_t *x, num_t *y)
{
    for (int i = 0; i < nr_solved; i++)
        if (strcmp(name, solved[i].name) == 0)
        {
            *x = solved[i].x;
            *y = solved[i].y;
            printf("%s = %lld,%lld (cached)\n", name, *x, *y); 
            return;
        }
        
    int len = strlen(name);
    //printf("Search for '%s' len %d\n", name, len);
    for (int i = 0; i < n; i++)
        if (!solving[i])
        {
            char *s = d[i];
            char *found = strstr(s, name);
            if (   found != 0
                && (found == s || found[-1] == ' ')
                && (found[len] == '\0' || found[len] == ' '))
            {
                solving[i] = TRUE;
                char name1[20];
                int j = 0;
                while ('A' <= *s && *s <= 'Z')
                    name1[j++] = *s++;
                name1[j] = '\0';
                bool value1 = strcmp(name, name1) != 0;
                num_t x1, y1;
                if (value1)
                    coordFor2(name1, &x1, &y1);
                s += 4;
                if (strncmp(s, "between ", 8) == 0)
                {
                    s += 8;
                    char name2[20];
                    int j = 0;
                    while ('A' <= *s && *s <= 'Z')
                        name2[j++] = *s++;
                    name2[j] = '\0';
                    bool value2 = strcmp(name, name2) != 0;
                    num_t x2, y2;
                    if (value2)
                        coordFor2(name2, &x2, &y2);
                    s += 5;
                    char name3[20]; 
                    j = 0;
                    while ('A' <= *s && *s <= 'Z')
                        name3[j++] = *s++;
                    name3[j] = '\0';
                    bool value3 = strcmp(name, name3) != 0;
                    num_t x3, y3;
                    if (value3)
                        coordFor2(name3, &x3, &y3);
                    if (!value1 && value2 && value3)
                    {
                        *x = (x2 + x3) / 2;
                        *y = (y2 + y3) / 2;
                    }
                    else if (value1 && !value2 && value3)
                    {
                        *x = 2 * x1 - x3;
                        *y = 2 * y1 - y3; 
                    }
                    else if (value1 && value2 && !value3)
                    {
                        *x = 2 * x1 - x2;
                        *y = 2 * y1 - y2;  
                    }
                    else
                    {
                        printf("Cannot solve '%s'", d[i]);
                        exit(1);
                    }
                }
                else if (*s == '+' || *s == '-')
                {
                    if (*s == '+') s++;
                    num_t dx = parse_number(&s);
                    s++;
                    if (*s == '+') s++;
                    num_t dy = parse_number(&s);
                    s += 6;
                    char name2[20];
                    int j = 0;
                    while ('A' <= *s && *s <= 'Z')
                        name2[j++] = *s++;
                    name2[j] = '\0';
                    bool value2 = strcmp(name, name2) != 0;
                    num_t x2, y2;
                    if (value2)
                        coordFor2(name2, &x2, &y2);
                    if (!value1 && value2)
                    {
                        *x = x2 + dx;
                        *y = y2 + dy;
                    }
                    else if (value1 && !value2)
                    {
                        *x = x1 - dx;
                        *y = y1 - dy;
                    }
                    else
                    {
                        printf("Cannot solve '%s'\n", d[i]);
                        exit(1);
                    }
                }
                else if (strncmp(s, "at ", 3) == 0)
                {
                    s += 3;
                    *x = parse_number(&s);
                    s++;
                    *y = parse_number(&s);
                }
                else
                {
                    printf("Cannot parse '%s' from '%s'\n", d[i], s);
                    exit(-1);
                }
                printf("%s = %lld,%lld from '%s'\n", name, *x, *y, d[i]); 
                strcpy(solved[nr_solved].name, name);
                solved[nr_solved].x = *x;
                solved[nr_solved].y = *y;
                nr_solved++;
                solving[i] = FALSE;
                return;
            }
        }
    printf("%s = ??\n", name);
    return;
}
```
At 8:59, I discover that it is even more trickier than I thought.
Appearantly, in the input, there are lines like:

```
C is between A and B
D is between B and A
```

From which you have to conclude that C and D are equal. Now I am going
to wonder if there even more trickier rules and that it basically comes
down to solve a very large set of linear equations.
 
```c
bool coordFor2(const char *name, num_t *x, num_t *y)
{
    for (int i = 0; i < nr_solved; i++)
        if (strcmp(name, solved[i].name) == 0)
        {
            *x = solved[i].x;
            *y = solved[i].y;
            printf("%s = %lld,%lld (cached)\n", name, *x, *y); 
            return TRUE;
        }

    printf("Solve %s\n", name);        
    int len = strlen(name);
    //printf("Search for '%s' len %d\n", name, len);
    for (int i = 0; i < n; i++)
        if (!solving[i])
        {
            char *s = d[i];
            char *found = strstr(s, name);
            if (   found != 0
                && (found == s || found[-1] == ' ')
                && (found[len] == '\0' || found[len] == ' '))
            {
                solving[i] = TRUE;
                char name1[20];
                int j = 0;
                while ('A' <= *s && *s <= 'Z')
                    name1[j++] = *s++;
                name1[j] = '\0';
                num_t x1, y1;
                bool value1 = strcmp(name, name1) != 0 && coordFor2(name1, &x1, &y1);
                s += 4;
                if (strncmp(s, "between ", 8) == 0)
                {
                    s += 8;
                    char name2[20];
                    int j = 0;
                    while ('A' <= *s && *s <= 'Z')
                        name2[j++] = *s++;
                    name2[j] = '\0';
                    s += 5;
                    char name3[20]; 
                    j = 0;
                    while ('A' <= *s && *s <= 'Z')
                        name3[j++] = *s++;
                    name3[j] = '\0';

                    bool found = FALSE;
                    printf("Search for other line with %s and %s\n", name2, name3);
                    for (int i2 = 0; i2 < n; i2++)
                    {
                        if (i != i2 && strstr(d[i2], " between ") != NULL)
                        {
                            char *s2 = d[i2];
                            char *f_name2 = strstr(s2, name2);
                            char *f_name3 = strstr(s2, name3);
                            if (f_name2 != NULL && f_name3 != NULL && f_name2 > s2 && f_name3 > s2)
                            {
                                char f_name2_e = f_name2[strlen(f_name2)];
                                char f_name3_e = f_name3[strlen(f_name3)];
                                if (   (f_name2_e == '\0' || f_name2_e == ' ')
                                    && (f_name3_e == '\0' || f_name2_e == ' '))
                                {
                                    printf("Found '%s'\n", s2);
                                    char name4[20];
                                    int j = 0;
                                    while ('A' <= *s && *s <= 'Z')
                                        name4[j++] = *s++;
                                    name4[j] = '\0';
                                    solving[i2] = TRUE;
                                    found = coordFor2(name4, x, y);
                                    solving[i2] = FALSE;
                                    break;
                                }
                            }
                        }
                    }

                    if (!found)
                    {
                        num_t x2, y2;
                        bool value2 = strcmp(name, name2) != 0 && coordFor2(name2, &x2, &y2);
                        num_t x3, y3;
                        bool value3 = strcmp(name, name3) != 0 && coordFor2(name3, &x3, &y3);
    
                        if (!value1 && value2 && value3)
                        {
                            *x = (x2 + x3) / 2;
                            *y = (y2 + y3) / 2;
                        }
                        else if (value1 && !value2 && value3)
                        {
                            *x = 2 * x1 - x3;
                            *y = 2 * y1 - y3; 
                        }
                        else if (value1 && value2 && !value3)
                        {
                            *x = 2 * x1 - x2;
                            *y = 2 * y1 - y2;  
                        }
                        else
                        {
                            printf("Cannot solve '%s'", d[i]);
                            exit(1);
                        }
                    }
                }
                else if (*s == '+' || *s == '-')
                {
                    if (*s == '+') s++;
                    num_t dx = parse_number(&s);
                    s++;
                    if (*s == '+') s++;
                    num_t dy = parse_number(&s);
                    s += 6;
                    char name2[20];
                    int j = 0;
                    while ('A' <= *s && *s <= 'Z')
                        name2[j++] = *s++;
                    name2[j] = '\0';
                    num_t x2, y2;
                    bool value2 = strcmp(name, name2) != 0 && coordFor2(name2, &x2, &y2);
                    if (!value1 && value2)
                    {
                        *x = x2 + dx;
                        *y = y2 + dy;
                    }
                    else if (value1 && !value2)
                    {
                        *x = x1 - dx;
                        *y = y1 - dy;
                    }
                    else
                    {
                        printf("Cannot solve '%s'\n", d[i]);
                        exit(1);
                    }
                }
                else if (strncmp(s, "at ", 3) == 0)
                {
                    s += 3;
                    *x = parse_number(&s);
                    s++;
                    *y = parse_number(&s);
                }
                else
                {
                    printf("Cannot parse '%s' from '%s'\n", d[i], s);
                    exit(-1);
                }
                printf("%s = %lld,%lld from '%s'\n", name, *x, *y, d[i]); 
                strcpy(solved[nr_solved].name, name);
                solved[nr_solved].x = *x;
                solved[nr_solved].y = *y;
                nr_solved++;
                solving[i] = FALSE;
                return TRUE;
            }
        }
    printf("%s = ??\n", name);
    return FALSE;
}
```

At 9:29, still not working. Maybe first add that have a defined value.

```c
void solve2()
{
    for (int i = 0; i < n; i++)
        solving[i] = FALSE;

    for (int i = 0; i < n; i++)
    {
        char *s = d[i];
        char name[20];
        int j = 0;
        while ('A' <= *s && *s <= 'Z')
            name[j++] = *s++;
        name[j] = '\0';
        s += 4;
        if (strncmp(s, "between ", 8) != 0 && *s != '+' && *s != '-')
        {
            s += 3;
            num_t x = parse_number(&s);
            s++;
            num_t y = parse_number(&s);
            printf("%s = %lld,%lld from '%s'\n", name, x, y, d[i]); 
            strcpy(solved[nr_solved].name, name);
            solved[nr_solved].x = x;
            solved[nr_solved].y = y;
            nr_solved++;
        }
    }
        
    num_t x, y;
    coordFor2("X", &x, &y);
    printf("%lld,%lld\n", x, y);
}

int depth = 0;

bool coordFor2(const char *name, num_t *x, num_t *y)
{
    for (int i = 0; i < nr_solved; i++)
        if (strcmp(name, solved[i].name) == 0)
        {
            *x = solved[i].x;
            *y = solved[i].y;
            printf("%*.*s%s = %lld,%lld (cached)\n", depth, depth, "", name, *x, *y); 
            return TRUE;
        }

    printf("%*.*sSolve %s\n", depth, depth, "", name);        
    int len = strlen(name);
    //printf("Search for '%s' len %d\n", name, len);
    for (int i = 0; i < n; i++)
        if (!solving[i])
        {
            char *s = d[i];
            char *found = strstr(s, name);
            if (   found != 0
                && (found == s || found[-1] == ' ')
                && (found[len] == '\0' || found[len] == ' '))
            {
                solving[i] = TRUE;
                depth += 2;
                char name1[20];
                int j = 0;
                while ('A' <= *s && *s <= 'Z')
                    name1[j++] = *s++;
                name1[j] = '\0';
                num_t x1, y1;
                bool value1 = strcmp(name, name1) != 0 && coordFor2(name1, &x1, &y1);
                s += 4;
                if (strncmp(s, "between ", 8) == 0)
                {
                    s += 8;
                    char name2[20];
                    int j = 0;
                    while ('A' <= *s && *s <= 'Z')
                        name2[j++] = *s++;
                    name2[j] = '\0';
                    s += 5;
                    char name3[20]; 
                    j = 0;
                    while ('A' <= *s && *s <= 'Z')
                        name3[j++] = *s++;
                    name3[j] = '\0';

                    bool found = FALSE;
                    printf("%*.*sSearch for other line with %s and %s\n", depth, depth, "", name2, name3);
                    for (int i2 = 0; i2 < n; i2++)
                    {
                        if (i != i2 && strstr(d[i2], " between ") != NULL)
                        {
                            char *s2 = d[i2];
                            char *f_name2 = strstr(s2, name2);
                            char *f_name3 = strstr(s2, name3);
                            if (f_name2 != NULL && f_name3 != NULL && f_name2 > s2 && f_name3 > s2)
                            {
                                char f_name2_e = f_name2[strlen(f_name2)];
                                char f_name3_e = f_name3[strlen(f_name3)];
                                if (   (f_name2_e == '\0' || f_name2_e == ' ')
                                    && (f_name3_e == '\0' || f_name2_e == ' '))
                                {
                                    printf("%*.*sFound '%s'\n", depth, depth, "", s2);
                                    char name4[20];
                                    int j = 0;
                                    while ('A' <= *s2 && *s2 <= 'Z')
                                        name4[j++] = *s2++;
                                    name4[j] = '\0';
                                    solving[i2] = TRUE;
                                    depth += 2;
                                    found = coordFor2(name4, x, y);
                                    depth -= 2;
                                    solving[i2] = FALSE;
                                    break;
                                }
                            }
                        }
                    }

                    if (!found)
                    {
                        num_t x2, y2;
                        bool value2 = strcmp(name, name2) != 0 && coordFor2(name2, &x2, &y2);
                        num_t x3, y3;
                        bool value3 = strcmp(name, name3) != 0 && coordFor2(name3, &x3, &y3);
    
                        if (!value1 && value2 && value3)
                        {
                            *x = (x2 + x3) / 2;
                            *y = (y2 + y3) / 2;
                        }
                        else if (value1 && !value2 && value3)
                        {
                            *x = 2 * x1 - x3;
                            *y = 2 * y1 - y3; 
                        }
                        else if (value1 && value2 && !value3)
                        {
                            *x = 2 * x1 - x2;
                            *y = 2 * y1 - y2;  
                        }
                        else
                        {
                            printf("Cannot solve '%s'", d[i]);
                            exit(1);
                        }
                    }
                }
                else if (*s == '+' || *s == '-')
                {
                    if (*s == '+') s++;
                    num_t dx = parse_number(&s);
                    s++;
                    if (*s == '+') s++;
                    num_t dy = parse_number(&s);
                    s += 6;
                    char name2[20];
                    int j = 0;
                    while ('A' <= *s && *s <= 'Z')
                        name2[j++] = *s++;
                    name2[j] = '\0';
                    num_t x2, y2;
                    bool value2 = strcmp(name, name2) != 0 && coordFor2(name2, &x2, &y2);
                    if (!value1 && value2)
                    {
                        *x = x2 + dx;
                        *y = y2 + dy;
                    }
                    else if (value1 && !value2)
                    {
                        *x = x1 - dx;
                        *y = y1 - dy;
                    }
                    else
                    {
                        printf("Cannot solve '%s'\n", d[i]);
                        exit(1);
                    }
                }
                else if (strncmp(s, "at ", 3) == 0)
                {
                    s += 3;
                    *x = parse_number(&s);
                    s++;
                    *y = parse_number(&s);
                }
                else
                {
                    printf("Cannot parse '%s' from '%s'\n", d[i], s);
                    exit(-1);
                }
                printf("%*.*s%s = %lld,%lld from '%s'\n", depth, depth, "", name, *x, *y, d[i]); 
                strcpy(solved[nr_solved].name, name);
                solved[nr_solved].x = *x;
                solved[nr_solved].y = *y;
                nr_solved++;
                depth -= 2;
                solving[i] = FALSE;
                return TRUE;
            }
        }
    printf("%*.*s%s = ??\n", depth, depth, "", name);
    return FALSE;
}

```

At 9:46, that did get a lot further, but not find the solution.

```c
bool coordFor2(const char *name, num_t *x, num_t *y)
{
    for (int i = 0; i < nr_solved; i++)
        if (strcmp(name, solved[i].name) == 0)
        {
            *x = solved[i].x;
            *y = solved[i].y;
            printf("%*.*s%s = %lld,%lld (cached)\n", depth, depth, "", name, *x, *y); 
            return TRUE;
        }

    printf("%*.*sSolve %s\n", depth, depth, "", name);        
    int len = strlen(name);
    //printf("Search for '%s' len %d\n", name, len);
    for (int i = 0; i < n; i++)
        if (!solving[i])
        {
            char *s = d[i];
            char *match = strstr(s, name);
            if (   match != 0
                && (match == s || match[-1] == ' ')
                && (match[len] == '\0' || match[len] == ' '))
            {
                bool found = FALSE;
                solving[i] = TRUE;
                depth += 2;
                char name1[20];
                int j = 0;
                while ('A' <= *s && *s <= 'Z')
                    name1[j++] = *s++;
                name1[j] = '\0';
                num_t x1, y1;
                bool value1 = strcmp(name, name1) != 0 && coordFor2(name1, &x1, &y1);
                s += 4;
                if (strncmp(s, "between ", 8) == 0)
                {
                    s += 8;
                    char name2[20];
                    int j = 0;
                    while ('A' <= *s && *s <= 'Z')
                        name2[j++] = *s++;
                    name2[j] = '\0';
                    s += 5;
                    char name3[20]; 
                    j = 0;
                    while ('A' <= *s && *s <= 'Z')
                        name3[j++] = *s++;
                    name3[j] = '\0';

                    printf("%*.*sSearch for other line with %s and %s\n", depth, depth, "", name2, name3);
                    for (int i2 = 0; i2 < n; i2++)
                    {
                        if (i != i2 && strstr(d[i2], " between ") != NULL)
                        {
                            char *s2 = d[i2];
                            char *f_name2 = strstr(s2, name2);
                            char *f_name3 = strstr(s2, name3);
                            if (f_name2 != NULL && f_name3 != NULL && f_name2 > s2 && f_name3 > s2)
                            {
                                char f_name2_e = f_name2[strlen(f_name2)];
                                char f_name3_e = f_name3[strlen(f_name3)];
                                if (   (f_name2_e == '\0' || f_name2_e == ' ')
                                    && (f_name3_e == '\0' || f_name2_e == ' '))
                                {
                                    printf("%*.*sFound '%s'\n", depth, depth, "", s2);
                                    char name4[20];
                                    int j = 0;
                                    while ('A' <= *s2 && *s2 <= 'Z')
                                        name4[j++] = *s2++;
                                    name4[j] = '\0';
                                    solving[i2] = TRUE;
                                    depth += 2;
                                    found = coordFor2(name4, x, y);
                                    depth -= 2;
                                    solving[i2] = FALSE;
                                    break;
                                }
                            }
                        }
                    }

                    if (!found)
                    {
                        num_t x2, y2;
                        bool value2 = strcmp(name, name2) != 0 && coordFor2(name2, &x2, &y2);
                        num_t x3, y3;
                        bool value3 = strcmp(name, name3) != 0 && coordFor2(name3, &x3, &y3);
    
                        if (!value1 && value2 && value3)
                        {
                            *x = (x2 + x3) / 2;
                            *y = (y2 + y3) / 2;
                            found = TRUE;
                        }
                        else if (value1 && !value2 && value3)
                        {
                            *x = 2 * x1 - x3;
                            *y = 2 * y1 - y3; 
                            found = TRUE;
                        }
                        else if (value1 && value2 && !value3)
                        {
                            *x = 2 * x1 - x2;
                            *y = 2 * y1 - y2;  
                            found = TRUE;
                        }
                        else
                        {
                            //printf("Cannot solve '%s'", d[i]);
                            //exit(1);
                        }
                    }
                }
                else if (*s == '+' || *s == '-')
                {
                    if (*s == '+') s++;
                    num_t dx = parse_number(&s);
                    s++;
                    if (*s == '+') s++;
                    num_t dy = parse_number(&s);
                    s += 6;
                    char name2[20];
                    int j = 0;
                    while ('A' <= *s && *s <= 'Z')
                        name2[j++] = *s++;
                    name2[j] = '\0';
                    num_t x2, y2;
                    bool value2 = strcmp(name, name2) != 0 && coordFor2(name2, &x2, &y2);
                    if (!value1 && value2)
                    {
                        *x = x2 + dx;
                        *y = y2 + dy;
                        found = TRUE;
                    }
                    else if (value1 && !value2)
                    {
                        *x = x1 - dx;
                        *y = y1 - dy;
                        found = TRUE;
                    }
                    else
                    {
                        //printf("Cannot solve '%s'\n", d[i]);
                        //exit(1);
                    }
                }
                else if (strncmp(s, "at ", 3) == 0)
                {
                    s += 3;
                    *x = parse_number(&s);
                    s++;
                    *y = parse_number(&s);
                    found = TRUE;
                }
                else
                {
                    printf("Cannot parse '%s' from '%s'\n", d[i], s);
                    exit(-1);
                }
                if (found)
                {
                    printf("%*.*s%s = %lld,%lld from '%s'\n", depth, depth, "", name, *x, *y, d[i]); 
                    strcpy(solved[nr_solved].name, name);
                    solved[nr_solved].x = *x;
                    solved[nr_solved].y = *y;
                    nr_solved++;
                    depth -= 2;
                    solving[i] = FALSE;
                    return TRUE;
                }
            }
        }
    printf("%*.*s%s = ??\n", depth, depth, "", name);
    return FALSE;
}

```

At 9:53, that did also not fix the problem. I am going to take a break.

At 10:14, I decided to give it one more attempt:

```c

bool coordFor2(const char *name, num_t *x, num_t *y)
{
    for (int i = 0; i < nr_solved; i++)
        if (strcmp(name, solved[i].name) == 0)
        {
            *x = solved[i].x;
            *y = solved[i].y;
            printf("%*.*s%s = %lld,%lld (cached)\n", depth, depth, "", name, *x, *y); 
            return TRUE;
        }

    printf("%*.*sSolve %s\n", depth, depth, "", name);        
    int len = strlen(name);
    //printf("Search for '%s' len %d\n", name, len);
    for (int i = 0; i < n; i++)
        if (!solving[i])
        {
            char *s = d[i];
            char *match = strstr(s, name);
            if (   match != 0
                && (match == s || match[-1] == ' ')
                && (match[len] == '\0' || match[len] == ' '))
            {
                solving[i] = TRUE;
                depth += 2;

                bool found = FALSE;
                char name1[20];
                int j = 0;
                while ('A' <= *s && *s <= 'Z')
                    name1[j++] = *s++;
                name1[j] = '\0';
                s += 4;
                if (strncmp(s, "between ", 8) == 0)
                {
                    s += 8;
                    char name2[20];
                    int j = 0;
                    while ('A' <= *s && *s <= 'Z')
                        name2[j++] = *s++;
                    name2[j] = '\0';
                    s += 5;
                    char name3[20]; 
                    j = 0;
                    while ('A' <= *s && *s <= 'Z')
                        name3[j++] = *s++;
                    name3[j] = '\0';

                    printf("%*.*sSearch for other line for '%s'\n", depth, depth, "", d[i]);
                    for (int i2 = 0; i2 < n; i2++)
                        if (!solving[i2] && strstr(d[i2], " between ") != NULL)
                        {
                            char o_name1[20];
                            int j = 0;
                            while ('A' <= *s && *s <= 'Z')
                                o_name1[j++] = *s++;
                            o_name1[j] = '\0';
                            if (strcmp(o_name1, name) != 0)
                            {
                                s += 12;
                                char o_name2[20];
                                int j = 0;
                                while ('A' <= *s && *s <= 'Z')
                                    o_name2[j++] = *s++;
                                o_name2[j] = '\0';
                                s += 5;
                                char o_name3[20]; 
                                j = 0;
                                while ('A' <= *s && *s <= 'Z')
                                    o_name3[j++] = *s++;
                                o_name3[j] = '\0';

                                solving[i2] = TRUE;
                                depth += 2;

                                if (   (strcmp(o_name2, name2) == 0 && strcmp(o_name3, name3) == 0)
                                    || (strcmp(o_name2, name3) == 0 && strcmp(o_name3, name2) == 0))
                                {
                                    printf("%*.*sMatch with '%s'\n", depth, depth, "", d[i2]);
                                    found = coordFor2(o_name1, x, y);
                                }
                                else if (strcmp(o_name1, name1) == 0)
                                {
                                    if (strcmp(name2, name) == 0)
                                    {
                                        if (strcmp(name3, o_name2) == 0 && strcmp(o_name3, name) != 0)
                                        {
                                            printf("%*.*sMatch with '%s'\n", depth, depth, "", d[i2]);
                                            found = coordFor2(o_name3, x, y);
                                        }
                                        else if (strcmp(name3, o_name3) == 0 && strcmp(o_name2, name) != 0)
                                        {
                                            printf("%*.*sMatch with '%s'\n", depth, depth, "", d[i2]);
                                            found = coordFor2(o_name2, x, y);
                                        }
                                    }
                                    else if (strcmp(name3, name) == 0)
                                    {
                                        if (strcmp(name2, o_name2) == 0 && strcmp(o_name3, name) != 0)
                                        {
                                            printf("%*.*sMatch with '%s'\n", depth, depth, "", d[i2]);
                                            found = coordFor2(o_name3, x, y);
                                        }
                                        else if (strcmp(name2, o_name3) == 0 && strcmp(o_name2, name) != 0)
                                        {
                                            printf("%*.*sMatch with '%s'\n", depth, depth, "", d[i2]);
                                            found = coordFor2(o_name2, x, y);
                                        }
                                    }
                                }

                                depth -= 2;
                                solving[i2] = FALSE;
                                
                                if (found)
                                    break;
                            }
                        }

                    if (!found)
                    {
                        num_t x1, y1;
                        bool value1 = strcmp(name, name1) != 0 && coordFor2(name1, &x1, &y1);
                        num_t x2, y2;
                        bool value2 = strcmp(name, name2) != 0 && coordFor2(name2, &x2, &y2);
                        num_t x3, y3;
                        bool value3 = strcmp(name, name3) != 0 && coordFor2(name3, &x3, &y3);
    
                        if (!value1 && value2 && value3)
                        {
                            *x = (x2 + x3) / 2;
                            *y = (y2 + y3) / 2;
                            found = TRUE;
                        }
                        else if (value1 && !value2 && value3)
                        {
                            *x = 2 * x1 - x3;
                            *y = 2 * y1 - y3; 
                            found = TRUE;
                        }
                        else if (value1 && value2 && !value3)
                        {
                            *x = 2 * x1 - x2;
                            *y = 2 * y1 - y2;  
                            found = TRUE;
                        }
                        else
                        {
                            //printf("Cannot solve '%s'", d[i]);
                            //exit(1);
                        }
                    }
                }
                else if (*s == '+' || *s == '-')
                {
                    if (*s == '+') s++;
                    num_t dx = parse_number(&s);
                    s++;
                    if (*s == '+') s++;
                    num_t dy = parse_number(&s);
                    s += 6;
                    char name2[20];
                    int j = 0;
                    while ('A' <= *s && *s <= 'Z')
                        name2[j++] = *s++;
                    name2[j] = '\0';
                    num_t x1, y1;
                    bool value1 = strcmp(name, name1) != 0 && coordFor2(name1, &x1, &y1);
                    num_t x2, y2;
                    bool value2 = strcmp(name, name2) != 0 && coordFor2(name2, &x2, &y2);
                    if (!value1 && value2)
                    {
                        *x = x2 + dx;
                        *y = y2 + dy;
                        found = TRUE;
                    }
                    else if (value1 && !value2)
                    {
                        *x = x1 - dx;
                        *y = y1 - dy;
                        found = TRUE;
                    }
                    else
                    {
                        //printf("Cannot solve '%s'\n", d[i]);
                        //exit(1);
                    }
                }
                else
                {
                    printf("Cannot parse '%s' from '%s'\n", d[i], s);
                    exit(-1);
                }

                depth -= 2;
                solving[i] = FALSE;

                if (found)
                {
                    printf("%*.*s%s = %lld,%lld from '%s'\n", depth, depth, "", name, *x, *y, d[i]); 
                    strcpy(solved[nr_solved].name, name);
                    solved[nr_solved].x = *x;
                    solved[nr_solved].y = *y;
                    nr_solved++;
                    return TRUE;
                }
            }
        }
    printf("%*.*s%s = ??\n", depth, depth, "", name);
    return FALSE;
}

```

At 11:20, that returend an incorrect answer. Maybe I should go for an itterative approach?

```c

bool insolved(const char *name, num_t *x, num_t *y)
{
    for (int i = 0; i < nr_solved; i++)
        if (strcmp(name, solved[i].name) == 0)
        {
            *x = solved[i].x;
            *y = solved[i].y;
            //printf("  {%s} = %lld,%lld (cached)\n", name, *x, *y); 
            return TRUE;
        }
    return FALSE;
}

bool progress = FALSE;

void addsolved(const char *name, num_t x, num_t y, const char *line)
{
    for (int i = 0; i < nr_solved; i++)
        if (strcmp(name, solved[i].name) == 0)
            return;
    strcpy(solved[nr_solved].name, name);
    solved[nr_solved].x = x;
    solved[nr_solved].y = y;
    printf("%s = %lld,%lld from '%s'\n", solved[nr_solved].name, solved[nr_solved].x, solved[nr_solved].y, line);
    nr_solved++;
    progress = TRUE;
}

void solve2()
{
    for (int i = 0; i < n; i++)
        solving[i] = FALSE;

    for (int i = 0; i < n; i++)
    {
        char *s = d[i];
        char name[20];
        int j = 0;
        while ('A' <= *s && *s <= 'Z')
            name[j++] = *s++;
        name[j] = '\0';
        s += 4;
        if (strncmp(s, "between ", 8) != 0 && *s != '+' && *s != '-')
        {
            s += 3;
            num_t x = parse_number(&s);
            s++;
            num_t y = parse_number(&s);
            addsolved(name, x, y, d[i]); 
        }
    }
    
    for (;;)
    {
        progress = FALSE;
            
        for (int i = 0; i < n; i++)
        {
            char *s = d[i];
            if (strstr(s, " from ") != 0)
            {
                char name1[20];
                int j = 0;
                while ('A' <= *s && *s <= 'Z')
                    name1[j++] = *s++;
                name1[j] = '\0';
                s += 6;
                if (*s == '+') s++;
                num_t dx = parse_number(&s);
                s++;
                if (*s == '+') s++;
                num_t dy = parse_number(&s);
                s += 6;
                char name2[20];
                j = 0;
                while ('A' <= *s && *s <= 'Z')
                    name2[j++] = *s++;
                name2[j] = '\0';
                
                num_t x1, y1;
                bool solved1 = insolved(name1, &x1, &y1);
                num_t x2, y2;
                bool solved2 = insolved(name2, &x2, &y2);
                if (!solved1 && solved2)
                    addsolved(name1, x2 + dx, y2 + dy, d[i]);
                else if (solved1 && !solved2)
                    addsolved(name2, x1 - dx, y1 - dy, d[i]);
            }    
        }
        
        
        // Solve between
        for (int i = 0; i < n; i++)
        {
            char *s = d[i];
            if (strstr(s, " between ") != 0)
            {
                char name1[20];
                int j = 0;
                while ('A' <= *s && *s <= 'Z')
                    name1[j++] = *s++;
                name1[j] = '\0';
                s += 12;
                char name2[20];
                j = 0;
                while ('A' <= *s && *s <= 'Z')
                    name2[j++] = *s++;
                name2[j] = '\0';
                s += 5;
                char name3[20]; 
                j = 0;
                while ('A' <= *s && *s <= 'Z')
                    name3[j++] = *s++;
                name3[j] = '\0';

                num_t x1, y1;
                bool solved1 = insolved(name1, &x1, &y1);
                num_t x2, y2;
                bool solved2 = insolved(name1, &x2, &y2);
                num_t x3, y3;
                bool solved3 = insolved(name3, &x3, &y3);
        
                if (!solved1 && solved2 && solved3)
                    addsolved(name1, (x2 + x3) / 2, (y2 + y3) / 2, d[i]);
                else if (solved1 && !solved2 && solved3)
                    addsolved(name2, 2 * x1 - x3, 2 * y1 - y3, d[i]);
                else if (solved1 && solved2 && !solved3)
                    addsolved(name3, 2 * x1 - x2, 2 * y1 - y2, d[i]);
                else if (solved1 + solved2 + solved3 == 1)
                {
                    for (int i2 = 0; i2 < n; i2++)
                    {
                        char *s = d[i2];
                        if (i2 != i && strstr(s, " between ") != 0)
                        {
                            char o_name1[20];
                            int j = 0;
                            while ('A' <= *s && *s <= 'Z')
                                o_name1[j++] = *s++;
                            o_name1[j] = '\0';
                            s += 12;
                            char o_name2[20];
                            j = 0;
                            while ('A' <= *s && *s <= 'Z')
                                o_name2[j++] = *s++;
                            name2[j] = '\0';
                            s += 5;
                            char o_name3[20]; 
                            j = 0;
                            while ('A' <= *s && *s <= 'Z')
                                o_name3[j++] = *s++;
                            o_name3[j] = '\0';
                            if (solved3)
                            {
                                if (strcmp(name1, o_name1) == 0)
                                {
                                    printf("TRY ");
                                    if (strcmp(name2, o_name2) == 0)
                                        addsolved(o_name3, x3, y3, d[i2]);
                                    else if (strcmp(name2, o_name3) == 0)
                                        addsolved(o_name2, x3, y3, d[i2]);
                                    else
                                        printf("not\n");
                                }
                                        
                            }
                            else
                                printf("TO %d %d %d\n", solved1, solved2, solved3);
                        }
                    }
                }
            }
        }
        
        if (!progress)
            break;
    }
            
    num_t x, y;
    if (insolved("X", &x, &y))
        printf("X = %lld,%lld\n", x, y);
}
```

At 13:13, okay that also does not work. At 13:30, taking a break.

At 16:01, I decided to write the logic to determine with locations are
the same:

```c
struct
{
    char from[20];
    char to[20];
} equals[2000];
int nr_equals = 0;

const char *find_equal(const char *name)
{
    for (int i = 0; i < nr_equals; i++)
        if (strcmp(name, equals[i].from) == 0)
            return equals[i].to;
    return name;
}

bool more_equal = TRUE;

void add_equal(const char *name1, const char *name2, const char *line1, const char *line2)
{
    if (strcmp(name1, name2) == 0)
        return;
    const char *name1_to = find_equal(name1);
    const char *name2_to = find_equal(name2);
    if (strcmp(name1_to, name2_to) == 0)
        return;
    printf("1: %s\n2: %s\n=> %s equal %s\n\n", line1, line2, name1, name2);
    more_equal = TRUE;
    for (int i = 0; i < nr_equals; i++)
        if (strcmp(equals[i].from, name1) == 0)
        {
            printf("!=> %s %s\n", equals[i].from, name2_to);
            strcpy(equals[i].to, name2_to);
        }
    strcpy(equals[nr_equals].from, name1);
    strcpy(equals[nr_equals].to, name2_to);
    nr_equals++;
}

void find_all_equal()
{
    for (;more_equal;)
    {
        printf("--- pass ---\n");
        more_equal = FALSE;
            
        for (int i = 0; i < n; i++)
        {
            char *s = d[i];
            if (strstr(s, " between ") != 0)
            {
                char name1[20];
                int j = 0;
                while ('A' <= *s && *s <= 'Z')
                    name1[j++] = *s++;
                name1[j] = '\0';
                strcpy(name1, find_equal(name1));
                s += 12;
                char name2[20];
                j = 0;
                while ('A' <= *s && *s <= 'Z')
                    name2[j++] = *s++;
                name2[j] = '\0';
                strcpy(name2, find_equal(name2));
                s += 5;
                char name3[20]; 
                j = 0;
                while ('A' <= *s && *s <= 'Z')
                    name3[j++] = *s++;
                name3[j] = '\0';
                strcpy(name3, find_equal(name3));


                for (int i2 = i + 1; i2 < n; i2++)
                {
                    char *s = d[i2];
                    if (strstr(s, " between ") != 0)
                    {
                        char o_name1[20];
                        int j = 0;
                        while ('A' <= *s && *s <= 'Z')
                            o_name1[j++] = *s++;
                        o_name1[j] = '\0';
                        strcpy(o_name1, find_equal(o_name1));
                        s += 12;
                        char o_name2[20];
                        j = 0;
                        while ('A' <= *s && *s <= 'Z')
                            o_name2[j++] = *s++;
                        o_name2[j] = '\0';
                        strcpy(o_name2, find_equal(o_name2));
                        s += 5;
                        char o_name3[20]; 
                        j = 0;
                        while ('A' <= *s && *s <= 'Z')
                            o_name3[j++] = *s++;
                        o_name3[j] = '\0';
                        strcpy(o_name3, find_equal(o_name3));

                        if (strcmp(name1, o_name1) == 0)
                        {
                            if (strcmp(name2, o_name2) == 0)
                                add_equal(name3, o_name3, d[i], d[i2]);
                            else if (strcmp(name3, o_name3) == 0)
                                add_equal(name3, o_name3, d[i], d[i2]);
                            else if (strcmp(name2, o_name3) == 0)
                                add_equal(name3, o_name2, d[i], d[i2]);
                            else if (strcmp(name3, o_name2) == 0)
                                add_equal(name2, o_name3, d[i], d[i2]);
                        }
                        else if (   (strcmp(name2, o_name2) == 0 && strcmp(name3, o_name3) == 0)
                                 || (strcmp(name2, o_name3) == 0 && strcmp(name3, o_name2) == 0))
                            add_equal(name1, o_name1, d[i], d[i2]);
                    }
                }
            }
        }
    }
    printf("--- done ---\n\n");
}

bool insolved(const char *name, num_t *x, num_t *y)
{
    const char *eq_name = find_equal(name);
    for (int i = 0; i < nr_solved; i++)
        if (strcmp(eq_name, solved[i].name) == 0)
        {
            *x = solved[i].x;
            *y = solved[i].y;
            //printf("  {%s} = %lld,%lld (cached)\n", name, *x, *y); 
            return TRUE;
        }
    return FALSE;
}

bool progress = FALSE;

void addsolved(const char *name, num_t x, num_t y, const char *line)
{
    const char *eq_name = find_equal(name);
    for (int i = 0; i < nr_solved; i++)
        if (strcmp(eq_name, solved[i].name) == 0)
            return;
    strcpy(solved[nr_solved].name, eq_name);
    solved[nr_solved].x = x;
    solved[nr_solved].y = y;
    printf("%s (%s) = %lld,%lld from '%s'\n", name, eq_name, solved[nr_solved].x, solved[nr_solved].y, line);
    nr_solved++;
    progress = TRUE;
}

void solve2()
{
    for (int i = 0; i < n; i++)
        solving[i] = FALSE;

    find_all_equal();
    
    for (int i = 0; i < n; i++)
    {
        char *s = d[i];
        char name[20];
        int j = 0;
        while ('A' <= *s && *s <= 'Z')
            name[j++] = *s++;
        name[j] = '\0';
        strcpy(name, find_equal(name));
        s += 4;
        if (strncmp(s, "between ", 8) != 0 && *s != '+' && *s != '-')
        {
            s += 3;
            num_t x = parse_number(&s);
            s++;
            num_t y = parse_number(&s);
            addsolved(name, x, y, d[i]); 
        }
    }
    
    printf("-- constants --\n");
    
    for (;;)
    {
        printf("--- pass ---\n");
        progress = FALSE;
            
        for (int i = 0; i < n; i++)
        {
            char *s = d[i];
            if (strstr(s, " from ") != 0)
            {
                char name1[20];
                int j = 0;
                while ('A' <= *s && *s <= 'Z')
                    name1[j++] = *s++;
                name1[j] = '\0';
                s += 6;
                if (*s == '+') s++;
                num_t dx = parse_number(&s);
                s++;
                if (*s == '+') s++;
                num_t dy = parse_number(&s);
                s += 6;
                char name2[20];
                j = 0;
                while ('A' <= *s && *s <= 'Z')
                    name2[j++] = *s++;
                name2[j] = '\0';
                
                num_t x1, y1;
                bool solved1 = insolved(name1, &x1, &y1);
                num_t x2, y2;
                bool solved2 = insolved(name2, &x2, &y2);
                if (!solved1 && solved2)
                    addsolved(name1, x2 + dx, y2 + dy, d[i]);
                else if (solved1 && !solved2)
                    addsolved(name2, x1 - dx, y1 - dy, d[i]);
            }    
        }
        
        
        // Solve between
        for (int i = 0; i < n; i++)
        {
            char *s = d[i];
            if (strstr(s, " between ") != 0)
            {
                char name1[20];
                int j = 0;
                while ('A' <= *s && *s <= 'Z')
                    name1[j++] = *s++;
                name1[j] = '\0';
                s += 12;
                char name2[20];
                j = 0;
                while ('A' <= *s && *s <= 'Z')
                    name2[j++] = *s++;
                name2[j] = '\0';
                s += 5;
                char name3[20]; 
                j = 0;
                while ('A' <= *s && *s <= 'Z')
                    name3[j++] = *s++;
                name3[j] = '\0';

                num_t x1, y1;
                bool solved1 = insolved(name1, &x1, &y1);
                num_t x2, y2;
                bool solved2 = insolved(name1, &x2, &y2);
                num_t x3, y3;
                bool solved3 = insolved(name3, &x3, &y3);
        
                if (!solved1 && solved2 && solved3)
                    addsolved(name1, (x2 + x3) / 2, (y2 + y3) / 2, d[i]);
                else if (solved1 && !solved2 && solved3)
                    addsolved(name2, 2 * x1 - x3, 2 * y1 - y3, d[i]);
                else if (solved1 && solved2 && !solved3)
                    addsolved(name3, 2 * x1 - x2, 2 * y1 - y2, d[i]);
            }
        }
        
        if (!progress)
            break;
    }
            
    num_t x, y;
    if (insolved("X", &x, &y))
        printf("X = %lld,%lld\n", x, y);
}

```

At 17:12, is still seems we have to implement a linear equation solver again.
Lets first determine the number of variables.

```c
char vars[2000][20];
int nr_vars;

int var_nr(const char *name)
{
    for (int i = 0; i < nr_vars; i++)
        if (strcmp(vars[i], name) == 0)
            return i;
    strcpy(vars[nr_vars++], name);
    return nr_vars - 1;
}

int parse_var(char **ref_s, num_t *x, num_t *y)
{
    char *s = *ref_s;
    char name[20];
    int i = 0;
    while ('A' <= *s && *s <= 'Z')
        name[i++] = *s++;
    name[i] = '\0';
    *ref_s = s;
    strcpy(name, find_equal(name));
    if (insolved(name, x, y))
        return -1;
    return var_nr(name);
}

void solve2()
{
    ...
    
    for (int i = 0; i < n; i++)
    {
        char *s = d[i];
        num_t x1, y1;
        int v1 = parse_var(&s, &x1, &y1);
        s += 4;
        
        if (strncmp(s, "between ", 8) == 0)
        {
            s += 8;
            num_t x2, y2;
            int v2 = parse_var(&s, &x2, &y2);
            s += 5;
            num_t x3, y3;
            int v3 = parse_var(&s, &x3, &y3);
            printf("%d between %d and %d\n", v1, v2, v3);
        }
        else if (*s == '+' || *s == '-')
        {
            if (*s == '+') s++;
            int dx = parse_number(&s);
            s++;
            if (*s == '+') s++;
            int dy = parse_number(&s);
            s += 6;
            num_t x2, y2;
            int v2 = parse_var(&s, &x2, &y2);
            printf("%d from %d,%d %d\n", v1, dx, dy, v2);
        }
        else if (strncmp(s, "at ", 3) == 0)
        {
            s += 3;
            int x = parse_number(&s);
            s++;
            int y = parse_number(&s);
            printf("%d = %d,%d\n", v1, x, y);
        }
        if (*s != '\0')
        {
            printf("Cannot parse %s\n", d[i]);
            exit(-1);
        }
    }
    
    printf("nr_vars = %d\n", nr_vars);
}
```
    
That is quite a number of variables.

At 18:15, I discover a bug in my earlier code,

```c

#define NR_EQ     500
#define NR_VAR    600
num_t mat[NR_EQ][NR_VAR];
num_t c_x[NR_EQ];
num_t c_y[NR_EQ];
bool cleared[NR_EQ];

void solve2()
{
    for (int i = 0; i < n; i++)
        solving[i] = FALSE;

    find_all_equal();
    
    for (int i = 0; i < n; i++)
    {
        char *s = d[i];
        char name[20];
        int j = 0;
        while ('A' <= *s && *s <= 'Z')
            name[j++] = *s++;
        name[j] = '\0';
        strcpy(name, find_equal(name));
        s += 4;
        if (strncmp(s, "between ", 8) != 0 && *s != '+' && *s != '-')
        {
            s += 3;
            num_t x = parse_number(&s);
            s++;
            num_t y = parse_number(&s);
            addsolved(name, x, y, d[i]); 
        }
    }
    
    printf("-- constants --\n");
    
    for (;;)
    {
        printf("--- pass ---\n");
        progress = FALSE;
            
        for (int i = 0; i < n; i++)
        {
            char *s = d[i];
            if (strstr(s, " from ") != 0)
            {
                char name1[20];
                int j = 0;
                while ('A' <= *s && *s <= 'Z')
                    name1[j++] = *s++;
                name1[j] = '\0';
                s += 6;
                if (*s == '+') s++;
                num_t dx = parse_number(&s);
                s++;
                if (*s == '+') s++;
                num_t dy = parse_number(&s);
                s += 6;
                char name2[20];
                j = 0;
                while ('A' <= *s && *s <= 'Z')
                    name2[j++] = *s++;
                name2[j] = '\0';
                
                num_t x1, y1;
                bool solved1 = insolved(name1, &x1, &y1);
                num_t x2, y2;
                bool solved2 = insolved(name2, &x2, &y2);
                if (!solved1 && solved2)
                    addsolved(name1, x2 + dx, y2 + dy, d[i]);
                else if (solved1 && !solved2)
                    addsolved(name2, x1 - dx, y1 - dy, d[i]);
            }    
        }
        
        
        // Solve between
        for (int i = 0; i < n; i++)
        {
            char *s = d[i];
            if (strstr(s, " between ") != 0)
            {
                char name1[20];
                int j = 0;
                while ('A' <= *s && *s <= 'Z')
                    name1[j++] = *s++;
                name1[j] = '\0';
                s += 12;
                char name2[20];
                j = 0;
                while ('A' <= *s && *s <= 'Z')
                    name2[j++] = *s++;
                name2[j] = '\0';
                s += 5;
                char name3[20]; 
                j = 0;
                while ('A' <= *s && *s <= 'Z')
                    name3[j++] = *s++;
                name3[j] = '\0';

                num_t x1, y1;
                bool solved1 = insolved(name1, &x1, &y1);
                num_t x2, y2;
                bool solved2 = insolved(name2, &x2, &y2);
                num_t x3, y3;
                bool solved3 = insolved(name3, &x3, &y3);
        
                if (!solved1 && solved2 && solved3)
                    addsolved(name1, (x2 + x3) / 2, (y2 + y3) / 2, d[i]);
                else if (solved1 && !solved2 && solved3)
                    addsolved(name2, 2 * x1 - x3, 2 * y1 - y3, d[i]);
                else if (solved1 && solved2 && !solved3)
                    addsolved(name3, 2 * x1 - x2, 2 * y1 - y2, d[i]);
            }
        }
        
        if (!progress)
            break;
    }
            
    num_t x, y;
    if (insolved("X", &x, &y))
        printf("X = %lld,%lld\n", x, y);
        
    for (int e = 0; e < NR_EQ; e++)
    {
        for (int v = 0; v < NR_VAR; v++)
            mat[e][v] = 0;
        c_x[e] = 0;
        c_y[e] = 0;
        cleared[e] = FALSE;
    }
    
    var_nr("X");

    int nr_equations = 0;
    for (int i = 0; i < n; i++)
    {
        char *s = d[i];
        num_t x1, y1;
        int v1 = parse_var(&s, &x1, &y1);
        s += 4;
        
        if (strncmp(s, "between ", 8) == 0)
        {
            s += 8;
            num_t x2, y2;
            int v2 = parse_var(&s, &x2, &y2);
            s += 5;
            num_t x3, y3;
            int v3 = parse_var(&s, &x3, &y3);
            printf("%d between %d and %d\n", v1, v2, v3);
            if (v1 != -1 || v2 != -1 || v3 != -1)
            {
                if (v1 != -1)
                    mat[nr_equations][v1] = -2;
                else
                {
                    c_x[nr_equations] -= 2 * x1;
                    c_y[nr_equations] -= 2 * y1;
                }
                if (v2 != -1)
                    mat[nr_equations][v2] = 1;
                else
                {
                    c_x[nr_equations] += x2;
                    c_y[nr_equations] += y2;
                }
                if (v3 != -1)
                    mat[nr_equations][v3] = 1;
                else
                {
                    c_x[nr_equations] += x2;
                    c_y[nr_equations] += y2;
                }
                nr_equations++;
            }
        }
        else if (*s == '+' || *s == '-')
        {
            if (*s == '+') s++;
            int dx = parse_number(&s);
            s++;
            if (*s == '+') s++;
            int dy = parse_number(&s);
            s += 6;
            num_t x2, y2;
            int v2 = parse_var(&s, &x2, &y2);
            printf("%d from %d,%d %d\n", v1, dx, dy, v2);
            if (v1 != -1 && v2 != -1)
            {
                mat[nr_equations][v1] = -1;
                mat[nr_equations][v2] = 1;
                c_x[nr_equations] += dx;
                c_y[nr_equations] += dy;
                nr_equations++;
            }
        }
        else if (strncmp(s, "at ", 3) == 0)
        {
            s += 3;
            int x = parse_number(&s);
            s++;
            int y = parse_number(&s);
            printf("%d = %d,%d\n", v1, x, y);
        }
        if (*s != '\0')
        {
            printf("Cannot parse %s\n", d[i]);
            exit(-1);
        }
    }
    
    printf("nr_vars = %d, nr_equations = %d\n\n", nr_vars, nr_equations);

    int e = 0;
    for (int v = 0; v < nr_vars; v++)
    {
        for (int e1 = 0; e1 < nr_equations; e1++)
            if (!cleared[e1] && mat[e1][v] != 0)
            {
                printf("\nUse: ");
                for (int v = 0; v < nr_vars; v++)
                    if (mat[e1][v] != 0)
                        printf("%lld*v%d ", mat[e1][v], v);
                printf("= %lld,%lld\n", c_x[e1], c_y[e1]);

                cleared[e1] = TRUE;
                for (int e2 = 0; e2 < nr_equations; e2++)
                    if (e1 != e2 && mat[e2][v] != 0)
                    {
                        num_t g = gcd(mat[e][v], mat[e2][v]);
                        num_t a = mat[e1][v] / g;
                        num_t b = mat[e2][v] / g;
                        printf("Clear:  ");
                        for (int v = 0; v < nr_vars; v++)
                            if (mat[e2][v] != 0)
                                printf("%lld*v%d ", mat[e2][v], v);
                        printf("= %lld,%lld factor %lld and %lld\n", c_x[e2], c_y[e2], a, b);

                        for (int v1 = 0; v1 < nr_vars; v1++)
                            mat[e2][v1] = a * mat[e2][v1] - b * mat[e1][v1];
                        c_x[e2] = a * c_x[e1] - b * c_x[e1];
                        c_y[e2] = a * c_y[e1] - b * c_y[e1];
                        printf("into:   ");
                        for (int v = 0; v < nr_vars; v++)
                            if (mat[e2][v] != 0)
                                printf("%lld*v%d ", mat[e2][v], v);
                        printf("= %lld,%lld\n", c_x[e2], c_y[e2]);
                    }
                break;
            }
    }
    
    for (int e = 0; e < nr_equations; e++)
    {
        for (int v = 0; v < nr_vars; v++)
            if (mat[e][v] != 0)
                printf("%lld*v%d ", mat[e][v], v);
        printf("= %lld,%lld\n", c_x[e], c_y[e]);
    }
}
```
At 19:35, it does not sweep everything, as expected;

```c
#define NR_EQ     2000
#define NR_VAR    1000

void solve2()
{
    for (int e = 0; e < NR_EQ; e++)
    {
        for (int v = 0; v < NR_VAR; v++)
            mat[e][v] = 0;
        c_x[e] = 0;
        c_y[e] = 0;
        cleared[e] = FALSE;
    }
    
    var_nr("X");

    int nr_equations = 0;
    for (int i = 0; i < n; i++)
    {
        char *s = d[i];
        num_t x1, y1;
        int v1 = parse_var(&s, &x1, &y1);
        s += 4;
        
        if (strncmp(s, "between ", 8) == 0)
        {
            s += 8;
            num_t x2, y2;
            int v2 = parse_var(&s, &x2, &y2);
            s += 5;
            num_t x3, y3;
            int v3 = parse_var(&s, &x3, &y3);
            printf("%d between %d and %d\n", v1, v2, v3);
            if (v1 != -1 || v2 != -1 || v3 != -1)
            {
                if (v1 != -1)
                    mat[nr_equations][v1] = -2;
                else
                {
                    c_x[nr_equations] -= 2 * x1;
                    c_y[nr_equations] -= 2 * y1;
                }
                if (v2 != -1)
                    mat[nr_equations][v2] = 1;
                else
                {
                    c_x[nr_equations] += x2;
                    c_y[nr_equations] += y2;
                }
                if (v3 != -1)
                    mat[nr_equations][v3] = 1;
                else
                {
                    c_x[nr_equations] += x2;
                    c_y[nr_equations] += y2;
                }
                nr_equations++;
            }
        }
        else if (*s == '+' || *s == '-')
        {
            if (*s == '+') s++;
            int dx = parse_number(&s);
            s++;
            if (*s == '+') s++;
            int dy = parse_number(&s);
            s += 6;
            num_t x2, y2;
            int v2 = parse_var(&s, &x2, &y2);
            printf("%d from %d,%d %d\n", v1, dx, dy, v2);
            if (v1 != -1 && v2 != -1)
            {
                mat[nr_equations][v1] = -1;
                mat[nr_equations][v2] = 1;
                c_x[nr_equations] += dx;
                c_y[nr_equations] += dy;
                nr_equations++;
            }
        }
        else if (strncmp(s, "at ", 3) == 0)
        {
            s += 3;
            int x = parse_number(&s);
            s++;
            int y = parse_number(&s);
            printf("%d = %d,%d\n", v1, x, y);
        }
        if (*s != '\0')
        {
            printf("Cannot parse %s\n", d[i]);
            exit(-1);
        }
    }
    
    printf("nr_vars = %d, nr_equations = %d\n\n", nr_vars, nr_equations);
    for (int e = 0; e < nr_equations; e++)
    {
        for (int v = 0; v < nr_vars; v++)
            if (mat[e][v] != 0)
                printf("%lld*v%d ", mat[e][v], v);
        printf("= %lld,%lld\n", c_x[e], c_y[e]);
    }

    int e = 0;
    for (int v = 0; v < nr_vars; v++)
    {
        for (int e1 = 0; e1 < nr_equations; e1++)
            if (!cleared[e1] && mat[e1][v] != 0)
            {
                printf("\nUse: ");
                for (int v = 0; v < nr_vars; v++)
                    if (mat[e1][v] != 0)
                        printf("%lld*v%d ", mat[e1][v], v);
                printf("= %lld,%lld\n", c_x[e1], c_y[e1]);

                cleared[e1] = TRUE;
                for (int e2 = 0; e2 < nr_equations; e2++)
                    if (e1 != e2 && mat[e2][v] != 0)
                    {
                        num_t g = gcd(mat[e][v], mat[e2][v]);
                        num_t a = mat[e1][v] / g;
                        num_t b = mat[e2][v] / g;
                        printf("Clear:  ");
                        for (int v = 0; v < nr_vars; v++)
                            if (mat[e2][v] != 0)
                                printf("%lld*v%d ", mat[e2][v], v);
                        printf("= %lld,%lld factor %lld and %lld\n", c_x[e2], c_y[e2], a, b);

                        for (int v1 = 0; v1 < nr_vars; v1++)
                            mat[e2][v1] = a * mat[e2][v1] - b * mat[e1][v1];
                        c_x[e2] = a * c_x[e1] - b * c_x[e1];
                        c_y[e2] = a * c_y[e1] - b * c_y[e1];
                        printf("into:   ");
                        for (int v = 0; v < nr_vars; v++)
                            if (mat[e2][v] != 0)
                                printf("%lld*v%d ", mat[e2][v], v);
                        printf("= %lld,%lld\n", c_x[e2], c_y[e2]);
                    }
                break;
            }
    }
    
    for (int e = 0; e < nr_equations; e++)
    {
        for (int v = 0; v < nr_vars; v++)
            if (mat[e][v] != 0)
                printf("%lld*v%d ", mat[e][v], v);
        printf("= %lld,%lld\n", c_x[e], c_y[e]);
    }
}
```

At 19:43, this does also not sweep. I am going to look at reddit.

At 19:52, testing code with:

```
X is at 0,0
D is at 2,0

X is between B and C
D is between B and E
C is between D and E
```

```c
bool use_sample = TRUE;
```
At 20:16, I think I found a stupid bug. Forgot to add the constant equations.

```c
#define NR_EQ     1000
#define NR_VAR    1000

void solve2()
{
    for (int e = 0; e < NR_EQ; e++)
    {
        for (int v = 0; v < NR_VAR; v++)
            mat[e][v] = 0;
        c_x[e] = 0;
        c_y[e] = 0;
        cleared[e] = FALSE;
    }
    
    var_nr("X");

    int nr_equations = 0;
    for (int i = 0; i < n; i++)
    {
        char *s = d[i];
        num_t x1, y1;
        int v1 = parse_var(&s, &x1, &y1);
        s += 4;
        
        if (strncmp(s, "between ", 8) == 0)
        {
            s += 8;
            num_t x2, y2;
            int v2 = parse_var(&s, &x2, &y2);
            s += 5;
            num_t x3, y3;
            int v3 = parse_var(&s, &x3, &y3);
            printf("%d between %d and %d\n", v1, v2, v3);
            if (v1 != -1 || v2 != -1 || v3 != -1)
            {
                if (v1 != -1)
                    mat[nr_equations][v1] = -2;
                else
                {
                    c_x[nr_equations] -= 2 * x1;
                    c_y[nr_equations] -= 2 * y1;
                }
                if (v2 != -1)
                    mat[nr_equations][v2] = 1;
                else
                {
                    c_x[nr_equations] += x2;
                    c_y[nr_equations] += y2;
                }
                if (v3 != -1)
                    mat[nr_equations][v3] = 1;
                else
                {
                    c_x[nr_equations] += x2;
                    c_y[nr_equations] += y2;
                }
                nr_equations++;
            }
        }
        else if (*s == '+' || *s == '-')
        {
            if (*s == '+') s++;
            int dx = parse_number(&s);
            s++;
            if (*s == '+') s++;
            int dy = parse_number(&s);
            s += 6;
            num_t x2, y2;
            int v2 = parse_var(&s, &x2, &y2);
            printf("%d from %d,%d %d\n", v1, dx, dy, v2);
            if (v1 != -1 && v2 != -1)
            {
                mat[nr_equations][v1] = -1;
                mat[nr_equations][v2] = 1;
                c_x[nr_equations] += dx;
                c_y[nr_equations] += dy;
                nr_equations++;
            }
        }
        else if (strncmp(s, "at ", 3) == 0)
        {
            s += 3;
            int x = parse_number(&s);
            s++;
            int y = parse_number(&s);
            printf("%d = %d,%d\n", v1, x, y);
            mat[nr_equations][v1] = -1;
            c_x[nr_equations] = x;
            c_y[nr_equations] = y;
            nr_equations++;
        }
        if (*s != '\0')
        {
            printf("Cannot parse %s\n", d[i]);
            exit(-1);
        }
    }
    
    printf("nr_vars = %d, nr_equations = %d\n\n", nr_vars, nr_equations);
    for (int e = 0; e < nr_equations; e++)
    {
        for (int v = 0; v < nr_vars; v++)
            if (mat[e][v] != 0)
                printf("%lld*v%d ", mat[e][v], v);
        printf("= %lld,%lld\n", c_x[e], c_y[e]);
    }

    int e = 0;
    for (int v = 0; v < nr_vars; v++)
    {
        for (int e1 = 0; e1 < nr_equations; e1++)
            if (!cleared[e1] && mat[e1][v] != 0)
            {
                printf("\nUse: ");
                for (int v = 0; v < nr_vars; v++)
                    if (mat[e1][v] != 0)
                        printf("%lld*v%d ", mat[e1][v], v);
                printf("= %lld,%lld\n", c_x[e1], c_y[e1]);

                cleared[e1] = TRUE;
                for (int e2 = 0; e2 < nr_equations; e2++)
                    if (e1 != e2 && mat[e2][v] != 0)
                    {
                        num_t g = gcd(mat[e][v], mat[e2][v]);
                        num_t a = mat[e1][v] / g;
                        num_t b = mat[e2][v] / g;
                        printf("Clear:  ");
                        for (int v = 0; v < nr_vars; v++)
                            if (mat[e2][v] != 0)
                                printf("%lld*v%d ", mat[e2][v], v);
                        printf("= %lld,%lld factor %lld and %lld\n", c_x[e2], c_y[e2], a, b);

                        for (int v1 = 0; v1 < nr_vars; v1++)
                            mat[e2][v1] = a * mat[e2][v1] - b * mat[e1][v1];
                        c_x[e2] = a * c_x[e1] - b * c_x[e1];
                        c_y[e2] = a * c_y[e1] - b * c_y[e1];
                        printf("into:   ");
                        for (int v = 0; v < nr_vars; v++)
                            if (mat[e2][v] != 0)
                                printf("%lld*v%d ", mat[e2][v], v);
                        printf("= %lld,%lld\n", c_x[e2], c_y[e2]);
                    }
                break;
            }
    }
    
    for (int e = 0; e < nr_equations; e++)
    {
        for (int v = 0; v < nr_vars; v++)
            if (mat[e][v] != 0)
                printf("%lld*v%d ", mat[e][v], v);
        printf("= %lld,%lld\n", c_x[e], c_y[e]);
    }
}
```

At 20:18, that solves the ssample input, but not for all variables.

```c
void solve2()
{
    for (int e = 0; e < NR_EQ; e++)
    {
        for (int v = 0; v < NR_VAR; v++)
            mat[e][v] = 0;
        c_x[e] = 0;
        c_y[e] = 0;
        cleared[e] = FALSE;
    }
    
    var_nr("X");

    int nr_equations = 0;
    for (int i = 0; i < n; i++)
    {
        char *s = d[i];
        num_t x1, y1;
        int v1 = parse_var(&s, &x1, &y1);
        s += 4;
        
        if (strncmp(s, "between ", 8) == 0)
        {
            s += 8;
            num_t x2, y2;
            int v2 = parse_var(&s, &x2, &y2);
            s += 5;
            num_t x3, y3;
            int v3 = parse_var(&s, &x3, &y3);
            printf("%d between %d and %d\n", v1, v2, v3);
            if (v1 != -1 || v2 != -1 || v3 != -1)
            {
                if (v1 != -1)
                    mat[nr_equations][v1] = -2;
                else
                {
                    c_x[nr_equations] -= 2 * x1;
                    c_y[nr_equations] -= 2 * y1;
                }
                if (v2 != -1)
                    mat[nr_equations][v2] = 1;
                else
                {
                    c_x[nr_equations] += x2;
                    c_y[nr_equations] += y2;
                }
                if (v3 != -1)
                    mat[nr_equations][v3] = 1;
                else
                {
                    c_x[nr_equations] += x2;
                    c_y[nr_equations] += y2;
                }
                nr_equations++;
            }
        }
        else if (*s == '+' || *s == '-')
        {
            if (*s == '+') s++;
            int dx = parse_number(&s);
            s++;
            if (*s == '+') s++;
            int dy = parse_number(&s);
            s += 6;
            num_t x2, y2;
            int v2 = parse_var(&s, &x2, &y2);
            printf("%d from %d,%d %d\n", v1, dx, dy, v2);
            if (v1 != -1 && v2 != -1)
            {
                mat[nr_equations][v1] = -1;
                mat[nr_equations][v2] = 1;
                c_x[nr_equations] += dx;
                c_y[nr_equations] += dy;
                nr_equations++;
            }
        }
        else if (strncmp(s, "at ", 3) == 0)
        {
            s += 3;
            int x = parse_number(&s);
            s++;
            int y = parse_number(&s);
            printf("%d = %d,%d\n", v1, x, y);
            mat[nr_equations][v1] = -1;
            c_x[nr_equations] = x;
            c_y[nr_equations] = y;
            nr_equations++;
        }
        if (*s != '\0')
        {
            printf("Cannot parse %s\n", d[i]);
            exit(-1);
        }
    }
    
    printf("nr_vars = %d, nr_equations = %d\n\n", nr_vars, nr_equations);
    for (int e = 0; e < nr_equations; e++)
    {
        for (int v = 0; v < nr_vars; v++)
            if (mat[e][v] != 0)
                printf("%lld*v%d ", mat[e][v], v);
        printf("= %lld,%lld\n", c_x[e], c_y[e]);
    }

    for (int v = 0; v < nr_vars; v++)
    {
        for (int e1 = 0; e1 < nr_equations; e1++)
            if (!cleared[e1] && mat[e1][v] != 0)
            {
                printf("\nUse: ");
                for (int v = 0; v < nr_vars; v++)
                    if (mat[e1][v] != 0)
                        printf("%lld*v%d ", mat[e1][v], v);
                printf("= %lld,%lld\n", c_x[e1], c_y[e1]);

                cleared[e1] = TRUE;
                for (int e2 = 0; e2 < nr_equations; e2++)
                    if (e1 != e2 && mat[e2][v] != 0)
                    {
                        num_t g = gcd(mat[e1][v], mat[e2][v]);
                        num_t a = mat[e1][v] / g;
                        num_t b = mat[e2][v] / g;
                        printf("Clear:  ");
                        for (int v = 0; v < nr_vars; v++)
                            if (mat[e2][v] != 0)
                                printf("%lld*v%d ", mat[e2][v], v);
                        printf("= %lld,%lld factor %lld and %lld\n", c_x[e2], c_y[e2], a, b);

                        for (int v1 = 0; v1 < nr_vars; v1++)
                            mat[e2][v1] = a * mat[e2][v1] - b * mat[e1][v1];
                        c_x[e2] = a * c_x[e2] - b * c_x[e1];
                        c_y[e2] = a * c_y[e2] - b * c_y[e1];
                        printf("into:   ");
                        for (int v = 0; v < nr_vars; v++)
                            if (mat[e2][v] != 0)
                                printf("%lld*v%d ", mat[e2][v], v);
                        printf("= %lld,%lld\n", c_x[e2], c_y[e2]);
                    }
                break;
            }
    }
    
    for (int e = 0; e < nr_equations; e++)
    {
        for (int v = 0; v < nr_vars; v++)
            if (mat[e][v] != 0)
                printf("%lld*v%d ", mat[e][v], v);
        printf("= %lld,%lld\n", c_x[e], c_y[e]);
    }
}
```
At 20:53, that solves all variables in the example input.

At 20:58, but the answers are incorrect.

```c

num_t mgcd(num_t a, num_t b)
{
    if (a < 0) a = -a;
    if (b < 0) b = -b;
        
    if (a == 0) return b;
    if (b == 0) return a;
    return gcd(a, b);
}

void solve2()
{
    for (int e = 0; e < NR_EQ; e++)
    {
        for (int v = 0; v < NR_VAR; v++)
            mat[e][v] = 0;
        c_x[e] = 0;
        c_y[e] = 0;
        cleared[e] = FALSE;
    }
    
    var_nr("X");

    int nr_equations = 0;
    for (int i = 0; i < n; i++)
    {
        char *s = d[i];
        num_t x1, y1;
        int v1 = parse_var(&s, &x1, &y1);
        s += 4;
        
        if (strncmp(s, "between ", 8) == 0)
        {
            s += 8;
            num_t x2, y2;
            int v2 = parse_var(&s, &x2, &y2);
            s += 5;
            num_t x3, y3;
            int v3 = parse_var(&s, &x3, &y3);
            printf("%d between %d and %d\n", v1, v2, v3);
            if (v1 != -1 || v2 != -1 || v3 != -1)
            {
                if (v1 != -1)
                    mat[nr_equations][v1] = -2;
                else
                {
                    c_x[nr_equations] -= 2 * x1;
                    c_y[nr_equations] -= 2 * y1;
                }
                if (v2 != -1)
                    mat[nr_equations][v2] = 1;
                else
                {
                    c_x[nr_equations] += x2;
                    c_y[nr_equations] += y2;
                }
                if (v3 != -1)
                    mat[nr_equations][v3] = 1;
                else
                {
                    c_x[nr_equations] += x2;
                    c_y[nr_equations] += y2;
                }
                nr_equations++;
            }
        }
        else if (*s == '+' || *s == '-')
        {
            if (*s == '+') s++;
            int dx = parse_number(&s);
            s++;
            if (*s == '+') s++;
            int dy = parse_number(&s);
            s += 6;
            num_t x2, y2;
            int v2 = parse_var(&s, &x2, &y2);
            printf("%d from %d,%d %d\n", v1, dx, dy, v2);
            if (v1 != -1 && v2 != -1)
            {
                mat[nr_equations][v1] = -1;
                mat[nr_equations][v2] = 1;
                c_x[nr_equations] = -dx;
                c_y[nr_equations] = -dy;
                nr_equations++;
            }
        }
        else if (strncmp(s, "at ", 3) == 0)
        {
            s += 3;
            int x = parse_number(&s);
            s++;
            int y = parse_number(&s);
            printf("%d = %d,%d\n", v1, x, y);
            mat[nr_equations][v1] = 1;
            c_x[nr_equations] = x;
            c_y[nr_equations] = y;
            nr_equations++;
        }
        if (*s != '\0')
        {
            printf("Cannot parse %s\n", d[i]);
            exit(-1);
        }
    }
    
    printf("nr_vars = %d, nr_equations = %d\n\n", nr_vars, nr_equations);
    for (int e = 0; e < nr_equations; e++)
    {
        for (int v = 0; v < nr_vars; v++)
            if (mat[e][v] != 0)
                printf("%lld*v%d ", mat[e][v], v);
        printf("= %lld,%lld\n", c_x[e], c_y[e]);
    }

    for (int v = 0; v < nr_vars; v++)
    {
        for (int e1 = 0; e1 < nr_equations; e1++)
            if (!cleared[e1] && mat[e1][v] != 0)
            {
                printf("\nUse: ");
                for (int v = 0; v < nr_vars; v++)
                    if (mat[e1][v] != 0)
                        printf("%lld*v%d ", mat[e1][v], v);
                printf("= %lld,%lld\n", c_x[e1], c_y[e1]);

                cleared[e1] = TRUE;
                for (int e2 = 0; e2 < nr_equations; e2++)
                    if (e1 != e2 && mat[e2][v] != 0)
                    {
                        num_t a = mat[e1][v];
                        num_t b = mat[e2][v];;
                        printf("Clear:  ");
                        for (int v = 0; v < nr_vars; v++)
                            if (mat[e2][v] != 0)
                                printf("%lld*v%d ", mat[e2][v], v);
                        printf("= %lld,%lld factor %lld and %lld\n", c_x[e2], c_y[e2], a, b);

                        num_t g = 0;
                        for (int v1 = 0; v1 < nr_vars; v1++)
                        {
                            mat[e2][v1] = a * mat[e2][v1] - b * mat[e1][v1];
                            g = mgcd(g, mat[e2][v1]);
                        }
                        c_x[e2] = a * c_x[e2] - b * c_x[e1];
                        g = mgcd(g, c_x[e2]);
                        c_y[e2] = a * c_y[e2] - b * c_y[e1];
                        g = mgcd(g, c_y[e2]);
                        
                        printf("into:   ");
                        for (int v = 0; v < nr_vars; v++)
                            if (mat[e2][v] != 0)
                                printf("%lld*v%d ", mat[e2][v], v);
                        printf("= %lld,%lld\n", c_x[e2], c_y[e2]);

                        if (g > 1)
                        {
                            for (int v1 = 0; v1 < nr_vars; v1++)
                                mat[e2][v1] /= g;
                            c_x[e2] /= g;
                            c_y[e2] /= g;
                        }
                    }
                break;
            }
    }
    
    for (int e = 0; e < nr_equations; e++)
    {
        for (int v = 0; v < nr_vars; v++)
            if (mat[e][v] != 0)
                printf("%lld*v%d ", mat[e][v], v);
        printf("= %lld,%lld\n", c_x[e], c_y[e]);
    }
}
```
At 21:02, it returns the correct answer. Removed the minus sign for the 'at' rules. 

```c
bool use_sample = FALSE;

void solve1()
{
}
void solve2()
{
    ...
    for (int e = 0; e < nr_equations; e++)
        if (mat[e][0] != 0)
        {
            printf("\n%lld,%lld (%lld,%lld) %lld\n",
                c_x[e] / mat[e][0], c_y[e] / mat[e][0], 
                c_x[e] % mat[e][0], c_y[e] % mat[e][0], mat[e][0]);
        }
}
```

At 22:18:23, I finally submitted the correct answer. I had to fix another sign problem
in the 'from' rules.

### Executing this page

The command to process this markdown file, is:
```
../IParse/software/MarkDownC Std.md Day07.md >day07.c; gcc -g -Wall day07.c -o day07; ./day07
```
I run the bash file [`runOnSave.sh`](runOnSave.sh) with `07` as the argument,
which everytime when I save this file, runs the above command and shows the
result or the first compile errors, if there are any.

The C file that is compiled is [day07.c](day07.c).



