#include <unistd.h>
#include <sys/socket.h>
#include <fcntl.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list/list.h"
#include "user.h"

#define PORT_FREESCORD 4321
#define MAX_BUF 512

int tube[2];
struct list *list_user;


/** Gérer toutes les communications avec le client renseigné dans
 * user, qui doit être l'adresse d'une struct user */
void *handle_client(void *user);
/** Créer et configurer une socket d'écoute sur le port donné en argument
 * retourne le descripteur de cette socket, ou -1 en cas d'erreur */
int create_listening_sock(uint16_t port);


void gestion_acceuil(struct user *usr){
  char msg[] = "Bienvenus sur freescord\nUn modèle de communication simple pour tous\n\n";
  write(usr->sock, msg, strlen(msg));
  printf("valide %d\n",usr->sock);
}



ssize_t exact_read(int fd, void* buf, size_t nbytes){
  uint8_t *b = buf;
  size_t n = 0;
  ssize_t i;
  do{
    i = read(fd, b+n, nbytes - n);
    if(i<0){
      perror("read:");
      return -1;
    }
    if(i==0){return 0;}
    n+= i;
  }while(n < nbytes);
  return n;
}

void boucle_read(int sockfd){
  int i;
  char buf[MAX_BUF];
  while(1){
    i = exact_read(sockfd, buf, MAX_BUF);
    if(i == 0){
      return;
    }
    write(tube[1], buf, MAX_BUF);
  }
}

void * boucle_appel(void * clt){
  struct user *usr = (struct user *) clt;
  //gestion_acceuil(usr);
  boucle_read(usr->sock);   // est bloquant
  user_free(usr);
  return NULL;
}

void *gestion_repeteur(void * a){
  char buf[MAX_BUF];
  struct user * tmp;
  while(1){
    exact_read(tube[0], buf, MAX_BUF);
    for(struct node *h = list_user->first; h != NULL; h = h->next){
      tmp = (struct user *) h->elt;
      write(tmp->sock, buf, MAX_BUF);
    }
  }
  return NULL;
} 

void thread_repeteur(){
  pthread_t t;
  if(pthread_create(&t, NULL, gestion_repeteur, NULL) != 0){
    perror("thread :");
    exit(5);
  }
  return;
}



int main(int argc, char *argv[]){
  int sock = create_listening_sock(PORT_FREESCORD);
  struct user *usr;
  list_user = list_create();
  
  if(pipe(tube) < 0){
    perror("pipe :");
    exit(1);
  }
  thread_repeteur();
  while(1){
    usr = user_accept(sock);
    list_user = list_add(list_user, usr);
    if(usr->sock < 0){
      perror("accept :");
      exit(1);
    }
    handle_client(usr);
  }
  close(sock);
  

  return 0;
}

void *handle_client(void *clt){
  pthread_t th;
  if(pthread_create(&th, NULL, boucle_appel, clt) != 0){
    perror("pthread :");
    return NULL;
  }
  return NULL;
}

int create_listening_sock(uint16_t port){
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in sa = {
    .sin_family = AF_INET,
    .sin_port = htons(port),
    .sin_addr.s_addr = INADDR_ANY
  };
  int opt = 1;
  if(sock < 0){
    perror("socket :");
    return -1;
  }
   setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(int));
  if(bind(sock, (struct sockaddr *) &sa, sizeof(struct sockaddr_in) ) <0 ){
    perror("bind:");
    return -1;
  }
  if(listen(sock, 120) < 0){
    perror("listen :");
    return -1;
  }
  return sock;
}
