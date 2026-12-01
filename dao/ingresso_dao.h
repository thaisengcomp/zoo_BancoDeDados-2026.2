#ifndef INGRESSO_DAO_H
#define INGRESSO_DAO_H

#include <mysql/mysql.h>

typedef struct {
    char cod_ingresso[16];
    char tipo_ingresso[21];
    char data_hora[20];
    char forma_pagamento[21];
    char cpf_v[12];
    char cpf_f[12];
} Ingresso;

int ingresso_inserir(MYSQL *conn, const Ingresso *ing);
void ingresso_listar(MYSQL *conn);
int ingresso_atualizar(MYSQL *conn, const Ingresso *ing);
int ingresso_deletar(MYSQL *conn, const char *cod_ingresso);

#endif