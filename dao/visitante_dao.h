#ifndef VISITANTE_DAO_H
#define VISITANTE_DAO_H

#include <mysql/mysql.h>

typedef struct {
    char cpf_v[12];
    char nome[61];
    char data_nasc[11];
    int condicao_estudante;
} Visitante;

int visitante_inserir(MYSQL *conn, const Visitante *vis);
void visitante_listar(MYSQL *conn);
int visitante_atualizar(MYSQL *conn, const Visitante *vis);
int visitante_deletar(MYSQL *conn, const char *cpf_v);

#endif