#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "interp.h"
#include "client.h"

int
main (int argc, char **argv)
{
  if (argc == 2)
    return interp (argv[1]);

  return client (argc, argv);
}
