# Advent Of Code 2026

My effort for the [Advent of Code 2026](https://adventofcode.com/2026) contest.
All times are for Central European Timezone (CET).

I am going to use [MarkDownC](https://github.com/FransFaase/IParse/?tab=readme-ov-file#markdownc)
again, like I did in the past years. MarkDownC is a tool for
performing literatie programming with MarkDown files. It parses one
or more MarkDown files and outputs all the fragments of C code found
in those files, rearranging them such that all the definitions are placed
in an order that can be compiled. When a certain function or variable
declaration is repeated, the last version is put in the output.

I also use the [`runOnSave.sh`](https://github.com/FransFaase/AdventOfCode2026/blob/main/runOnSave.sh)
bash script, which when started with the number of the day (in two digits) will
compile and run the MarkDown file of the day. I am also make use of some
standard definitions including the main program which reads the input into
an array of strings (in `d`) with the number of lines (in `n`) and the length of the
longest line (in `m`). See [`Std.md`](Std.md).

### Tuesday, December 1, 2026

I had set my alarm at 5:40. Around 5:45, I was sitting behind my laptop
making myself familiar with everything again. The first puzzle was quite
a bit harder than what I remember from previous contests. Took me a bit
longer and many tries to solve both parts of the puzzle. At 6:41, there
were only 249 people having solved both puzzles. The numbers seems a bit
lower than previous years. (I forgot to look when I finished not remembering
where I got the numbers from.)

See further [Day 1](Day01.md) and [day01.c](day01.c).

### Wednesday, December 2, 2026

I had set my alarm at 5:40 and started at 6:00 with the puzzle. The first
part, I finished in one try. The second in two tries. I had used a `=` operator
where I should have used an `=+` operator. I also spend some time finding a
'shorter' solution for the second puzzle.

See further [Day 2](Day02.md) and [day02.c](day02.c).

### Thursday, December 3, 2026

I had set my alarm at 5:40 and started at 6:00 with the puzzle. The first
part, took me several tries and some debugging, because my initial solution
counted rectangles instead of sequares. For the second part, I did some
drawing on paper to get everything right. I made use of the library function
`dd`, which returns space of positions outside of the input, to avoid having
to write some conditions. I also struggled a bit with the fact that because
MarkDownC make use of a back-tracking parser was reporting a syntax error at
an earlier location than the actual location of the syntax error.

See further [Day 3](Day03.md) and [day03.c](day03.c).

### Friday, December 4, 2026

I had set my alarm at 5:40 and started at 6:00 with the puzzle. I did the
first part in two tries only because I mixed up two (one letter) variable
names, which required one character to be changed. The second part was
rather simple.

See further [Day 4](Day04.md) and [day04.c](day04.c).

### Saturday, December 5, 2026

I had set my alarm at 5:40 and started at 6:00 with the puzzle. I decided
to not hurry too much with this puzzle and try to write 'solid' code.
Nevertheless, I made some small mistakes and did not understand the
question correctly at first. But I am happy that I sill finished both
puzzles within an hour.

See further [Day 5](Day05.md) and [day05.c](day05.c).

### Sunday, December 6, 2026

I had set my alarm at 5:40 and started at 6:00 with the puzzle. Took
me quite some time to finish the first part of the puzzle. I had the
algorithm correctly to fill the square, but as usual the details took
some time. (Also I mistook the direction to be directional, which after
I finished both puzzles, was explicitly stated as not being the case.
I realized that it was not relevant for the first part of the puzzle,
but considered that it might be for the second part.) I had a bit of
luck with the second part, because my square was already in the right
orientation (one of eight). Afterwards, I spend some time on implementing
a simpler solution for the first part and to implement the second part
for any orientation.

See further [Day 6](Day06.md) and [day06.c](day06.c).

### Monday, December 7, 2026

I had set my alarm at 5:40 and started at 6:02 with the puzzle.
I finished the first part without much problems with a recursive
solution. The rest of the day, I spend working on part two, first
trying to avoid having to implement solving a set of linear equations.
But in the end, I had to resort to it. Took me a long time to get it
implemented correctly from scratch. Maybe I should add it to my
standard library or learn it by heart before the start.

See further [Day 7](Day07.md) and [day07.c](day07.c).

### Tuesday, December 8, 2026

I had set my alarm at 5:40 and started at 6:00 with the puzzle.
When I read the puzzle, I already got a some idea about the second
part of the puzzle and it proved to be correct, except that the
offset was a bit bigger than I had in mind. Figuring out the function
took some time. But I am happy to have finished within two hours.

See further [Day 8](Day08.md) and [day08.c](day08.c).

### Wednesday, December 9, 2026

I woke up a bit before 5:40 and started at 6:00 with the puzzle.
The first part already took me some time to get right. I had no
idea of what the second part would be. I settled for a recursive
function and some bookkeeping of cycles. The idea was good, but
it took me some time to get the code right.

See further [Day 9](Day09.md) and [day09.c](day09.c).

### Thursday, December 10, 2026

I woke up a before 5:40 (not sleeping well due to a cold and
getting a fit of sneezing) and started at 6:00 with the puzzle.
The first part already took just over an hour and I was already
somehow expecting what was going to be part two. I managed to
get some search algorithm working, but it did not find the
minimum distances for the sample input. I decided to take a
break. In the evening, I made some small changes and it worked,
but took more than five minutes to solve everything. I guess
there might be some more optimizations.

See further [Day 10](Day10.md) and [day10.c](day10.c).

### Friday, December 11, 2026

I woke up early (as the cold was still troubling me) and started
at 6:00 with the puzzle. The first part was easy. The second
took me a bit longer. Again implementing a function to merge
ranges.

See further [Day 11](Day11.md) and [day11.c](day11.c).

### Saturday, December 12, 2026

I woke up at 5:40 early and started at 6:00 with the puzzle. It
first took me some time to understand what was requested, but from
there on, I worked in small steps to find the answer. Around 9:00, I
had to take a break to tend to other responsibilities. Around 13:00,
I continued and at 14:20:46, I submitted the correct answer. I felt
that this puzzle was a bit harder than the usual last day puzzles.
Still I think it was a nice puzzle.

See further [Day 12](Day12.md) and [day12.c](day12.c).

### Personal stats

The columns 'Gold' and 'Silver' contain the numbers from the [Stats](https://adventofcode.com/2026/stats)
page after I finished both parts. This gives some idea of my global ranking.

```
Day   -Part 1-   -Part 2-   -Gold-  -Silver-
  1   00:19:40   00:23:15     4102       249    (at 6:41)
  2   00:07:54   00:29:29     1844      1721
  3   00:20:23   00:43:48     1813      2207
  4   00:18:00   00:24:54     1050       271
  5   00:46:57   00:56:36     1855       689
  6   01:34:47   01:56:38     1674      1912
  7   00:40:54   16:18:23     7343     10496
  8   00:38:09   01:53:30     2262      2671
  9   01:27:57   12:32:37     3643      5205
 10   01:00:55   13:29:56     4522      4037
 11   00:18:41   06:46:22     2797      4588
 12   08:20:46   08:20:54     1994       183
```
 
