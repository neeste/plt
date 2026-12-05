#include <stdio.h>

/* tek.h */

#define ON    1
int     penchange = {ON};
int     onepen = {'1'};
int     plotterstatus;
int     xhi,yhi,xlo,ylo;
void    tekcat(int, char **);
FILE   *tekfp;

