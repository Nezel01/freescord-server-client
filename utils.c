#include <string.h>
#include <stdio.h>
#include <stdlib.h>
char *crlf_to_lf(char *line_with_crlf){
  char * tab = malloc(strlen(line_with_crlf) + 1);
  int i;
  for(i = 0; line_with_crlf[i] != '\0'; i++){
    if((line_with_crlf[i] == '\r') && (line_with_crlf[i+1] == '\n')){
      tab[i] = '\n';
      tab[i+1] = '\0';
      printf("tab = %s",tab);
      return tab;
    }
    tab[i] = line_with_crlf[i];
  }
  return NULL;
}

char *lf_to_crlf(char *line_with_lf){
  char * tab = malloc(strlen(line_with_lf) + 2);
  int i;
  for(i = 0; line_with_lf[i] != '\0'; i++){
    if(line_with_lf[i] == '\n'){
      tab[i] = '\r';
      tab[i+1] = '\n';
      tab[i+2] = '\0';
      printf("tab = %s",tab);
      return tab;
    }
    tab[i] = line_with_lf[i];
  }
  return NULL;
}

