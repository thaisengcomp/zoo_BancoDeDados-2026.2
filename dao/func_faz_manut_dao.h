#ifndef FUNC_FAZ_MANUTENCAO_DAO_H
#define FUNC_FAZ_MANUTENCAO_DAO_H

#include <mysql/mysql.h>

typedef struct {
    char cpf_f[12];
    char data_hora_manutencao[20];
    int cod_manutencao;
    int cod_viveiro;
} Faz;

int faz_inserir(MYSQL *conn, const Faz *fz);
void faz_listar(MYSQL *conn);
int faz_atualizar(MYSQL *conn, const Faz *antigo, const char *novo_cpf_f);
int faz_deletar(MYSQL *conn, const Faz *fz);

#endif