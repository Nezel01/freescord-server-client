#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include "buffer.h"

int main(){
  char * tab = malloc(sizeof(char) * 200);
  //int fd = open("test.txt", O_RDONLY);
  int fd = 0;
  buffer * b = buff_create(fd, 1);
  while(buff_fgets(b, tab, 200) != NULL){
    printf("%s",tab);
  }
  printf("%s",tab);
  buff_free(b);
  return 0;
}
