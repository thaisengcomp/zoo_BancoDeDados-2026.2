#ifndef ALIMENTACAO_DAO_H
#define ALIMENTACAO_DAO_H

#include <mysql/mysql.h>

typedef struct {
    char nome_alimento[51];
    char fornecedor[61];
    char tipo_alimento[8]; // 'planta', 'grao', 'carne', 'viva'
} Alimento;

int alimento_inserir(MYSQL *conn, const Alimento *al);
void alimento_listar(MYSQL *conn);
int alimento_atualizar(MYSQL *conn, const Alimento *al);
int alimento_deletar(MYSQL *conn, const char *nome_alimento);

#endif