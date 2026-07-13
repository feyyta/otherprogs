# ft_popen & picoshell

![Language](https://img.shields.io/badge/language-C-blue) ![Topic](https://img.shields.io/badge/topic-processes_%26_pipes-red)

Two process-plumbing exercises in plain C: `pipe`, `fork`, `dup2`, `execvp`, `waitpid` — nothing else.

## ft_popen.c

```c
int ft_popen(const char *file, char *const argv[], char type);
```

Re-implementation of `popen(3)` on raw file descriptors: spawns `file` with `execvp` and returns a fd connected to the child's stdout (`type 'r'`) or stdin (`type 'w'`).

```mermaid
flowchart LR
    P["parent<br/>ft_popen(\"ls\", argv, 'r')"] -->|"pipe()"| PIPE[("pipe")]
    P -->|"fork()"| C["child<br/>dup2(pipe, STDOUT)<br/>execvp(\"ls\")"]
    C -- writes --> PIPE
    PIPE -- "returned fd" --> P
```

## picoshell.c

```c
int picoshell(char **cmds[]);
```

Executes an array of commands as a pipeline — `cmds = {{"ls"}, {"grep", ".c"}, {"wc", "-l"}}` behaves like `ls | grep .c | wc -l`: one fork per command, each stdout wired into the next stdin, every unused fd closed, exit status collected from all children.

## Failure points these exercises are about

- leaked file descriptors (forgetting to close pipe ends in the parent)
- zombie processes — every child must be `waitpid`-ed
- failure propagation — a failing `execvp` must not corrupt the pipeline's status
- edge cases: `NULL` argv, single command, invalid type

## Try it

```bash
cc -Wall -Wextra -Werror ft_popen.c test.c -o test && ./test
```
