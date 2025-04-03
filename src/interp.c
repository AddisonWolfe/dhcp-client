#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <stdio.h>
#include "dhcp.h"
#include "format.h"

int
interp (char *file)
{

  //ensure file is not null
  assert(file);

  //open file
  FILE *f = fopen(file, "rb");
  if(!file){
    return EXIT_FAILURE;
  }
  
  fseek(f, 0, SEEK_END);
  size_t fileSize = ftell(f);
  fseek(f,0, SEEK_SET);
  if(fileSize > sizeof(msg_t)){
      char *buffer = malloc(fileSize);
      if(!buffer){
        printf("Malloc error");
        return EXIT_FAILURE;
      }
      size_t dhcpBytes = fread(buffer, 1, fileSize, f);
      dump_msg((msg_t *) buffer, dhcpBytes);
      free(buffer);
      return EXIT_SUCCESS;
  }
  

  //declare stuct, zero the chunk of memory
  msg_t messageType; 
  memset(&messageType, 0, sizeof(msg_t));
 
  //read data into struct
  //dump msg info
  size_t bytes = fread(&messageType, 1, sizeof(msg_t), f);
  


  dump_msg(&messageType, bytes);
  fclose(f);
  return EXIT_SUCCESS;
}
