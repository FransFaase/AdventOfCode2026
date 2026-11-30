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

### Personal stats

The columns 'Gold' and 'Silver' contain the numbers from the [Stats](https://adventofcode.com/2026/stats)
page after I finished both parts. This gives some idea of my global ranking.

```
Day   -Part 1-   -Part 2-   -Gold-  -Silver-

```
 
