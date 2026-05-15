#include "buffer.h"
#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <error.h>

struct buffer {
  int fd;
  char *buf;
  size_t bufsz;
  char *last_read_char;
  char *next_char;
  int eof;
};

buffer *buff_create(int fd, size_t buffsz){
  buffer *ret = malloc(sizeof(buffer));
  if(ret == NULL){
    perror("maloc :");
    exit(1);
  }
  ret->fd = fd;
  ret->buf = malloc(sizeof(char) * buffsz);
  if(ret->buf == NULL){
    perror("malloc buf : ");
    exit(2);
  }
  ret->bufsz = buffsz;
  ret->last_read_char = NULL;
  ret->next_char = ret->buf; 
  ret->eof = 0;
  return ret;
}

int buff_getc(buffer *b){
  int i, let;
  if((b->last_read_char < b->next_char) || (b->last_read_char == NULL)){
    i = read(b->fd, b->buf, b->bufsz);
    b->eof = 0;
    if(i == 0){
      b->eof = 1;
      return -1;
    }
    b->next_char = b->buf;
    b->last_read_char = b->buf + i - 1;
  }
  let = b->next_char[0];
  b->next_char += 1;
  if(i == -1){
  }
  return let;   
}

int buff_ungetc(buffer *b, int c){
  if(b->next_char == NULL || b->next_char == b->buf){
    return EOF;
  } 
  *(--(b->next_char)) = (unsigned char) c;
  return c;
}

void buff_free(buffer *b){
  free(b->buf);
  free(b);
}

int buff_eof(const buffer *buff){
  return buff->eof;
}

int buff_ready(const buffer *buff)
{
	/* pour éviter les warnings de variable non utilisée */
	return buff == NULL;
}


char *buff_fgets(buffer *b, char *dest, size_t size){
  int let, i;
  for(i=0; i < size-1; i++){
    let = buff_getc(b);
    if((buff_eof(b) && i==0) || let == -1){
      dest[i] = '\0';
      return NULL;
    }
    dest[i] = let;
    if(let == '\n' || buff_eof(b)){
      dest[++i] = '\0';
      return b->buf;
    }
  }
  return b->buf;
}

char *buff_fgets_crlf(buffer *b, char *dest, size_t size){
  int let, i;
  for(i=0; i < size-1; i++){
    let = buff_getc(b);
    if((buff_eof(b) && i==0) || let == -1){
      dest[i] = '\0';
      return NULL;
    }
    dest[i] = let;
    if((i > 0) &&((let == '\n' && dest[i -1] == '\r') || (buff_eof(b))) ){
      dest[++i] = '\0';
      return b->buf;
    }
  }
  return b->buf;
}
