#ifndef VETERINARIO_DAO_H
#define VETERINARIO_DAO_H

#include <mysql/mysql.h>

typedef struct {
    char cpf_f[12];
    char rqe[8];
    char ano_formacao[5];
} Veterinario;

int veterinario_inserir(MYSQL *conn, const Veterinario *v);
void veterinario_listar(MYSQL *conn);
int veterinario_atualizar(MYSQL *conn, const Veterinario *v);
int veterinario_deletar(MYSQL *conn, const char *cpf_f);

#endif