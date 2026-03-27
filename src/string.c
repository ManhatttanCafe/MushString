//string.c implementacion
#include "string.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* str_init: inicializa y devuelve un String con capacidad cap.
Si cap es menor que 1, se ajusta a 1.
Reserva memoria para data, establece len en 0
e inicializa la cadena vacía con el terminador nulo.*/

String str_init(int cap){
  if(cap < 1) cap = 1; 
  String s; 
  s.cap = cap; 
  s.len = 0; 
  s.data = malloc(cap); 
  if(!s.data){ 
        perror("malloc");
        exit(1);
  }
  s.data[0] = '\0';  
  return s; 
}
/* str_push: añade c al final del String apuntado por s.
Si len + 1 es mayor o igual que cap, se redimensiona el buffer
duplicando su capacidad para conservar espacio para el terminador nulo.
Después, guarda c en data[len], incrementa len y cierra la cadena con '\0'.
*/
void str_push(String *s,char c){
  if(s->len + 1 >= s->cap){   
     s->cap *= 2; 
     char *tmp = realloc(s->data, s->cap);
     if(!tmp){
         perror("realloc");
         exit(1);
     }
     s->data = tmp;
  }
  s->data[s->len] = c;
  s->len++;
  s->data[s->len] = '\0';
}

/* str_input: lee caracteres desde la entrada estándar hasta encontrar
un salto de línea o EOF, y los almacena en un String dinámico.
El String se inicializa con capacidad 16 y crece según sea necesario
mediante str_push.
*/

String str_input(){
  String s = str_init(16); 
  int c;
  while((c = getchar()) != '\n' && c != EOF){ 
      str_push(&s, c); 
  }
  return s; 
}

/* str_free: libera la memoria asociada a s->data.
Recibe un puntero a String y, después de liberar el buffer,
reinicia len y cap a 0 y asigna NULL a data.
*/

void str_free(String *s){
   free(s->data);
   s->len = 0;
   s->cap = 0;
   s->data = NULL;
}

/* str_clear: vacía el contenido del String apuntado por s sin liberar memoria.
Si data no es NULL, reinicia len a 0 y coloca '\0' en la primera posición
para representar una cadena vacía.
*/

void str_clear(String *s){
   if(s->data){
         s->len = 0;
         s->data[0] = '\0';
   }
}

/*
  str_clone: toma como entrada una cadena para copiar sus datos en
  otra cadena temporal que sera retornada.
*/
String str_clone(String s){
   String tmp;
   tmp.len = s.len;
   tmp.cap = s.len + 1;
   tmp.data = malloc(tmp.cap);
   if(!tmp.data){
      perror("malloc");
      exit(1);
   }
   memcpy(tmp.data, s.data, s.len + 1);
   return tmp;
}

/*
  str_from, toma una constante de cadena para copiar esos
  caracteres a char *data, despues retorna la cadena con
  los datos ya establecidos, esta funcion sirve para escribir
  strings de forma mas comoda.
*/
String str_from(const char *tstr){
      int len = strlen(tstr);
      String s = str_init(len + 1);
      memcpy(s.data, tstr, len + 1);
      s.len = len;
      return s;
}

/*str_compare: compara char* data de 2 String, si son iguales
  la funcion retornara 1 y si son diferentes retornara 0.
*/
int str_compare(String a, String b){
      if(a.len != b.len){
            return 0; 
      }else{
            return memcmp(a.data, b.data, a.len) == 0; 
      }
}

/*str_reserve: toma como entrada un puntero String y una nueva
capacidad para realocar memoria de manera comoda*/
void str_reserve(String *s, int new_superior_cap){
      if(s->cap >= new_superior_cap){
            return;
      }
      char *tmp = realloc(s->data, new_superior_cap);
      if(!tmp){
            perror("realloc");
            exit(1);
      }
      s->data = tmp;
      s->cap = new_superior_cap;
}
