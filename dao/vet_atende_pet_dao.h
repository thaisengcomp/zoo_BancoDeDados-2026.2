#ifndef VET_ATENDE_PET_DAO_H
#define VET_ATENDE_PET_DAO_H

#include <mysql/mysql.h>

typedef struct {
    char id_pet[7];
    char cpf_f[12];
} Atende;

int atende_inserir(MYSQL *conn, const Atende *at);
void atende_listar(MYSQL *conn);
int atende_atualizar(MYSQL *conn, const Atende *antigo, const char *novo_cpf_f);
int atende_deletar(MYSQL *conn, const char *id_pet, const char *cpf_f);

#endif