#ifndef ESPECIE_DAO_H
#define ESPECIE_DAO_H

#include <mysql/mysql.h>

typedef struct {
    char nome_cientifico[61];
    char nome_popular[61];
    char classe[61]; // 'mamifero', 'ave', 'reptil', 'anfibio', 'peixe', 'inseto'
    char tipo_alimentacao[15]; // 'herbivoro', 'carnivoro', 'onivoro'
} Especie;

int especie_inserir(MYSQL *conn, const Especie *e);
void especie_listar(MYSQL *conn);
int especie_atualizar(MYSQL *conn, const Especie *e);
int especie_deletar(MYSQL *conn, const char *nome_cientifico);

#endif