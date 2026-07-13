#include "test.h"

int error = 0;

int parse_error(const char c)
{
    if(c)
        printf("unex %c\n", c);
    else
        printf("lelelelle\n");
    error = 1;
    return 0;
}

int factor(const char **str)
{
    if(isdigit(**str))
    {
        int tmp = **str - '0';
        (*str)++;
        return tmp;
    }
    if(**str == '(')
    {
        (*str)++;
        int val = add(str);
        if(error == 1)
            return 0;
        if(**str != ')')
            parse_error(**str);
        (*str)++;
        return val;
    }
    return(parse_error(**str));
}

int multi(const char **str)
{
    int val = factor(str);
    if(error == 1)
        return 1;
    while(**str == '*')
    {
        (*str)++;
        val *= factor(str);
        if(error == 1)
            return 1;
    }
    return val;
}

int add(const char **str)
{
    int val = multi(str);
    if(error == 1)
        return 1;
    while(**str == '+')
    {
        (*str)++;
        val += multi(str);
        if(error == 1)
            return 1;
    }
    return val;
}

int main(int ac, const char **av)
{
    if(ac != 2)
        return 1;
    int val = add(&av[1]);
    if(error == 0 && *av[1] != '\0')
        parse_error(*av[1]);
    if(error == 1)
        return 1;
    printf("%d\n", val);
    return 0;
}

