#include <limits.h>

#include "doomdef.h"

char    curWorkDir[PATH_MAX];

void I_Error(char *error, ...)
{
}

void main (int argc, char **argv)
{
    myargc = argc;
    myargv = argv;

    getcwd(curWorkDir, PATH_MAX);
    sprintf(basedefault, "%s/omega.cfg", curWorkDir);

    D_DoomMain ();
}
