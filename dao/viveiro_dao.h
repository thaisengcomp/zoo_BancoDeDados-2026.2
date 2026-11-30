#ifndef VIVEIRO_DAO_H
#define VIVEIRO_DAO_H

#include <mysql/mysql.h>

typedef struct {
    int cod_viveiro;
    char tipo_viveiro[15]; // 'naturalista', 'fechado', 'aquatico'
} Viveiro;

int viveiro_inserir(MYSQL *conn, Viveiro *v);
void viveiro_listar(MYSQL *conn);
int viveiro_atualizar(MYSQL *conn, const Viveiro *v);
int viveiro_deletar(MYSQL *conn, int cod_viveiro);

#endif