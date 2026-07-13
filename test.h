#ifndef VBC_H
# define VBC_H

#include <stdio.h>
#include <ctype.h>

int parse_error(const char c);
int factor(const char **str);
int multi(const char **str);
int add(const char **str);

#endif 