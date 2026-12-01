#ifndef FUNCIONARIO_DAO_H
#define FUNCIONARIO_DAO_H

#include <mysql/mysql.h>

typedef struct {
    char cpf_f[12];
    char cargo[51];
    char nome[61];
    char data_nasc[11];
    char cidade[26];
    char bairro[26];
    char estado[3];
    char numero_casa[41];
    char email[71];
    char data_contratacao[11];
    float salario_atual;
    char sexo[2];
    int id_dep;
} Funcionario;

int funcionario_inserir(MYSQL *conn, const Funcionario *f);
void funcionario_listar(MYSQL *conn);
int funcionario_atualizar(MYSQL *conn, const Funcionario *f);
int funcionario_deletar(MYSQL *conn, const char *cpf_f);

#endif