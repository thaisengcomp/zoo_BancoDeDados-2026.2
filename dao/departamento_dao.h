#ifndef DEPARTAMENTO_DAO_H
#define DEPARTAMENTO_DAO_H

#include <mysql/mysql.h>

typedef struct {
    int cod_dep;
    char nome[21];
} Departamento;

int departamento_inserir(MYSQL *conn, Departamento *dep);
void departamento_listar(MYSQL *conn);
int departamento_atualizar(MYSQL *conn, const Departamento *antigo, const char *novo_nome);
int departamento_deletar(MYSQL *conn, int cod_dep);

#endif