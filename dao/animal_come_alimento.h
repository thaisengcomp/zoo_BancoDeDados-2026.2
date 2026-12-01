#ifndef ANIMAL_COME_ALIMENTO_DAO_H
#define ANIMAL_COME_ALIMENTO_DAO_H

#include <mysql/mysql.h>

typedef struct {
    char nome_alimento[51];
    char id_pet[7];
} Come;

int come_inserir(MYSQL *conn, const Come *cm);
void come_listar(MYSQL *conn);
int come_atualizar(MYSQL *conn, const Come *antigo, const char *novo_alimento);
int come_deletar(MYSQL *conn, const char *nome_alimento, const char *id_pet);

#endif