#include "user.h"
#include <stdlib.h>
#include <error.h>
#include <string.h>
#include <stdio.h>
#include <sys/socket.h>

/** accepter une connection TCP depuis la socket d'écoute sl et retourner un
 * pointeur vers un struct user, dynamiquement alloué et convenablement
 * initialisé */
struct user *user_accept(int sl){
  struct user *usr = malloc(sizeof(struct user *));
  usr->address = NULL;
  int i;
  i = accept(sl, usr->address, &(usr->addr_len));
  usr->sock = i;
  return usr;
}

/** libérer toute la mémoire associée à user */
void user_free(struct user *user){
  free(user->address);
  free(user);
	/* pour éviter les warnings de variable non utilisée */
	//user = NULL;
}
