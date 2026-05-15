#include <unistd.h>
#include <sys/socket.h>
#include <fcntl.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <poll.h>
#include "buffer/buffer.h"
#include "utils.h"


#define PORT_FREESCORD 4321
# define LINE_LENGTH 512

/** se connecter au serveur TCP d'adresse donnée en argument sous forme de
 * chaîne de caractère et au port donné en argument
 * retourne le descripteur de fichier de la socket obtenue ou -1 en cas
 * d'erreur. */
int detect_EOF(char * buff){
  for(int i=0; buff[i] != '\0'; i++){
    if(buff[i] == EOF){return 0;}
  }
  return 1;
}
int connect_serveur_tcp(char *adresse, uint16_t port);


void test_buf(int sock){
  size_t taille = 4000;
  buffer * tmp = buff_create(sock,taille);
  while(buff_eof(tmp)){
    printf("%c",buff_getc(tmp));
  }
  return;
}


void lecture_boucle(int sockfd){
  struct pollfd fds[2];
  char buff[LINE_LENGTH];
  int fin = 1;
  fds[0].fd = 0;
  fds[0].events = POLLIN;
  fds[1].fd = sockfd;
  fds[1].events = POLLIN;
  while(fin){
    if(poll(fds,2,-1) == -1){
      perror("poll() :");
      exit(4);
    }
    if(fds[0].revents & POLLIN){
      fgets(buff, LINE_LENGTH, stdin);
      fin = detect_EOF(buff);
      write(sockfd, buff, LINE_LENGTH);
    }
    if(fds[1].revents & POLLIN){
      buffer * b = buff_create(sockfd, 4000);
      while(buff_fgets(b, buff, 200) != NULL){
          printf("%s",buff);
      }
      if(buff_eof(b)){
        printf("le serveur c'est déconecté\n");
        buff_free(b);
        return;
      }
      //buff_free(b);
    }
    
  }
}


int main(int argc, char *argv[]){
  int sock;
  if(argc < 2){
    fprintf(stderr, "Nombre invalide d'arguments\n");
    return 1;
  }
  sock = connect_serveur_tcp(argv[1], PORT_FREESCORD);
  lecture_boucle(sock);
  close(sock);
  return 0;
}

int connect_serveur_tcp(char *adresse, uint16_t port){
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in sa = {
    .sin_family = AF_INET,
    .sin_port = htons(port),
  };
  if(socket < 0){
    perror("socket ");
    exit(1);
  }
  if(inet_pton(AF_INET, adresse, &sa.sin_addr) < 0){
    perror("pton :");
    exit(2);
  }
  if(connect(sock, (struct sockaddr *) &sa, sizeof(struct sockaddr_in)) < 0){
    perror("connect :");
    exit(3);
  }
  return sock;
}
