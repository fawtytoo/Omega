#include "doomdef.h"

void I_Error(char *error, ...)
{
}

void main (int argc, char **argv)
{
    myargc = argc;
    myargv = argv;

    D_DoomMain ();
}
