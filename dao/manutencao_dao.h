#ifndef MANUTENCAO_DAO_H
#define MANUTENCAO_DAO_H

#include <mysql/mysql.h>

typedef struct {
    int cod_manutencao;
    char data_hora_manutencao[20];
    int cod_viveiro;
    char tipo_manutencao[11];
} Manutencao;

int manutencao_inserir(MYSQL *conn, Manutencao *m);
void manutencao_listar(MYSQL *conn);
int manutencao_atualizar(MYSQL *conn, const Manutencao *m, int novo_cod_manutencao);
int manutencao_deletar(MYSQL *conn, const char *data_hora_manutencao, int cod_viveiro, int cod_manutencao);

#endif