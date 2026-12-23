/* closE: find the close number in the E series
 * Project Crew™ 12/21/2026
 */

#define PROGNAME    "closE"

#include "close.h"
#include <math.h>
#include <stdio.h>
#include <stddef.h>

#define EVAL    24
#define ESUPER  24
#define ESER    E24
#define INCSTEP ESUPER / EVAL

// Source - https://stackoverflow.com/a/46958350
// Posted by Andrew Cottrell, modified by community. See post 'Timeline' for change history
// Retrieved 2026-12-21, License - CC BY-SA 3.0
#define LEN(x) LEN2(x)
#define LEN2(x) len##x
#define MACRO_STRINGIFY(x) STRINGIFY(x)
#define STRINGIFY(x) #x

int
main(int argc, char *argv[])
{
    int    i;
    float  curr = 0,
           prev,
           exp,
           fig,
           tol;
    double goal;
    char  *end = NULL;

    if(argc > 1)
    {
        if(argc == 2)
        {
            goal = strtod(argv[1], &end);
            if(end == argv[1])
            {
                puts(PROGNAME": error: invalid input");
                exit(EXIT_FAILURE);
            }
        }else
        {
            puts(PROGNAME": error: too many arguments");
            exit(EXIT_FAILURE);
        }
    }else
    {
        puts(PROGNAME": error: no input");
        exit(EXIT_FAILURE);
    }

    exp  = floor(log10(goal));          // sci notation exponent
    goal = pow(10, exp * -1) * goal;    // 0 < goal < 10
    prev = ESER[INCSTEP * (EVAL - 1)] / 10; // start is highest val / 10
    for(i = 0; i < LEN(ESER); i += INCSTEP)
    {
        //printf("%g\n", ESER[i]);
        if(goal - ESER[i] <= 0) break;
        prev = ESER[i];
    }
    curr = pow(10, exp) * ESER[i];
    goal = pow(10, exp) * goal;
    prev = pow(10, exp) * prev;
    if(fabs((curr - goal) - (goal - prev)) < 1e-4)
        puts("In between case");
    fig = (curr - goal <= goal - prev) ? curr : prev;

    printf("%g < (%.12g) < %g --> %g ",
        prev, goal, curr, fig);

    tol = fabs(goal - fig) / goal * 100;
    if(tol < 0.0001)
    {
        printf("exact match\n");
    }else
    {
        printf("within %g%%\n", tol);
    }
    return(EXIT_SUCCESS);
}
