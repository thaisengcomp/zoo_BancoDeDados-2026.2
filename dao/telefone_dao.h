#ifndef TELEFONE_DAO_H
#define TELEFONE_DAO_H

#include <mysql/mysql.h>

typedef struct {
    char num_telefone[16];
    char cpf_f[12];
} Telefone;

int telefone_inserir(MYSQL *conn, const Telefone *tel);
void telefone_listar(MYSQL *conn);
int telefone_atualizar(MYSQL *conn, const Telefone *antigo, const char *novo_num);
int telefone_deletar(MYSQL *conn, const char *num_telefone, const char *cpf_f);

#endif