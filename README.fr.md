# ft_popen & picoshell

![Language](https://img.shields.io/badge/langage-C-blue) ![Topic](https://img.shields.io/badge/sujet-processus_%26_pipes-red)

Deux exercices de plomberie de processus en C pur : `pipe`, `fork`, `dup2`, `execvp`, `waitpid` — rien d'autre.

## ft_popen.c

```c
int ft_popen(const char *file, char *const argv[], char type);
```

Réimplémentation de `popen(3)` sur descripteurs bruts : lance `file` avec `execvp` et renvoie un fd connecté au stdout de l'enfant (`type 'r'`) ou à son stdin (`type 'w'`).

```mermaid
flowchart LR
    P["parent<br/>ft_popen(\"ls\", argv, 'r')"] -->|"pipe()"| PIPE[("pipe")]
    P -->|"fork()"| C["enfant<br/>dup2(pipe, STDOUT)<br/>execvp(\"ls\")"]
    C -- écrit --> PIPE
    PIPE -- "fd renvoyé" --> P
```

## picoshell.c

```c
int picoshell(char **cmds[]);
```

Exécute un tableau de commandes en pipeline — `cmds = {{"ls"}, {"grep", ".c"}, {"wc", "-l"}}` se comporte comme `ls | grep .c | wc -l` : un fork par commande, chaque stdout branché sur le stdin suivant, chaque fd inutilisé fermé, code de sortie collecté sur tous les enfants.

## Les points de rupture visés par ces exercices

- descripteurs de fichiers qui fuient (oublier de fermer les bouts du pipe dans le parent)
- processus zombies — chaque enfant doit être `waitpid`-é
- propagation d'échec — un `execvp` qui échoue ne doit pas corrompre le statut du pipeline
- cas limites : argv `NULL`, commande unique, type invalide

## Pour essayer

```bash
cc -Wall -Wextra -Werror ft_popen.c test.c -o test && ./test
```
