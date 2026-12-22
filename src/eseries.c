/* E series of preferred numbers (component values)
 * they are the resistor standard, capacitor, etc. values
 * https://en.wikipedia.org/wiki/E_series_of_preferred_numbers
 * Project Crew™ 12/20/2026
 */

#define PROGNAME    "eseries"

#include <stdio.h>
#include <math.h>

/* I can do E3, E6, E12, and E24 series */
#define E_SERIES    24
#define INCSTEP     24 / E_SERIES

int
main()
{
    #define M           24.0
    #define M_MINUS_1   M - 1
    double  n, fig;

    for(n = 0.0; n <= M_MINUS_1; n += INCSTEP)
    {
        fig = round(pow(10.0, n / M) * 10.0) / 10.0;

        /* second-nearest figure "corrections" */
        if(n >= 10.0 && n <= 16.0) fig += 0.1;
            else if(n == 22)       fig -= 0.1;

        /* put the numbers */
        printf("%0.1f\n", fig);
    }
}
