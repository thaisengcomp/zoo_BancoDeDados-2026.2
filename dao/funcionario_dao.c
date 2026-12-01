#include "funcionario_dao.h"
#include <stdio.h>
#include <string.h>

int funcionario_inserir(MYSQL *conn, const Funcionario *f) {
    const char *sql =
        "INSERT INTO funcionario "
        "(cpf_f, cargo, nome, data_nasc, cidade, bairro, estado, numero_casa, email, data_contratacao, salario_atual, sexo, id_dep) "
        "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)";

    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        fprintf(stderr, "Erro prepare: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[13];
    memset(bind, 0, sizeof(bind));

    unsigned long len_cpf = strlen(f->cpf_f);
    unsigned long len_cargo = strlen(f->cargo);
    unsigned long len_nome = strlen(f->nome);
    unsigned long len_nasc = strlen(f->data_nasc);
    unsigned long len_cidade = strlen(f->cidade);
    unsigned long len_bairro = strlen(f->bairro);
    unsigned long len_estado = strlen(f->estado);
    unsigned long len_num = strlen(f->numero_casa);
    unsigned long len_email = strlen(f->email);
    unsigned long len_contr = strlen(f->data_contratacao);
    unsigned long len_sexo = strlen(f->sexo);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)f->cpf_f;
    bind[0].length = &len_cpf;

    bind[1].buffer_type = MYSQL_TYPE_STRING;
    bind[1].buffer = (char *)f->cargo;
    bind[1].length = &len_cargo;

    bind[2].buffer_type = MYSQL_TYPE_STRING;
    bind[2].buffer = (char *)f->nome;
    bind[2].length = &len_nome;

    bind[3].buffer_type = MYSQL_TYPE_STRING;
    bind[3].buffer = (char *)f->data_nasc;
    bind[3].length = &len_nasc;

    bind[4].buffer_type = MYSQL_TYPE_STRING;
    bind[4].buffer = (char *)f->cidade;
    bind[4].length = &len_cidade;

    bind[5].buffer_type = MYSQL_TYPE_STRING;
    bind[5].buffer = (char *)f->bairro;
    bind[5].length = &len_bairro;

    bind[6].buffer_type = MYSQL_TYPE_STRING;
    bind[6].buffer = (char *)f->estado;
    bind[6].length = &len_estado;

    bind[7].buffer_type = MYSQL_TYPE_STRING;
    bind[7].buffer = (char *)f->numero_casa;
    bind[7].length = &len_num;

    bind[8].buffer_type = MYSQL_TYPE_STRING;
    bind[8].buffer = (char *)f->email;
    bind[8].length = &len_email;

    bind[9].buffer_type = MYSQL_TYPE_STRING;
    bind[9].buffer = (char *)f->data_contratacao;
    bind[9].length = &len_contr;

    bind[10].buffer_type = MYSQL_TYPE_FLOAT;
    bind[10].buffer = (char *)&f->salario_atual;

    bind[11].buffer_type = MYSQL_TYPE_STRING;
    bind[11].buffer = (char *)f->sexo;
    bind[11].length = &len_sexo;

    bind[12].buffer_type = MYSQL_TYPE_LONG;
    bind[12].buffer = (char *)&f->id_dep;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao inserir funcionario: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    mysql_stmt_close(stmt);
    return 1;
}

void funcionario_listar(MYSQL *conn) {
    const char *sql =
        "SELECT f.cpf_f, f.nome, f.cargo, f.salario_atual, f.id_dep, d.nome "
        "FROM funcionario f "
        "INNER JOIN departamento d ON f.id_dep = d.cod_dep "
        "ORDER BY f.nome";

    if (mysql_query(conn, sql) != 0) {
        fprintf(stderr, "Erro ao listar funcionarios: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_RES *res = mysql_store_result(conn);
    if (!res) return;

    printf("\n%-11s | %-25s | %-20s | %-10s | %-20s\n",
           "CPF", "Nome", "Cargo", "Salario", "Departamento");
    printf("---------------------------------------------------------------------------------------------------\n");

    MYSQL_ROW row;
    while ((row = mysql_fetch_row(res)) != NULL) {
        printf("%-11s | %-25s | %-20s | %-10s | #%s (%s)\n",
               row[0] ? row[0] : "",
               row[1] ? row[1] : "",
               row[2] ? row[2] : "",
               row[3] ? row[3] : "NULL",
               row[4] ? row[4] : "",
               row[5] ? row[5] : "");
    }

    mysql_free_result(res);
}

int funcionario_atualizar(MYSQL *conn, const Funcionario *f) {
    const char *sql =
        "UPDATE funcionario SET "
        "cargo = ?, nome = ?, data_nasc = ?, cidade = ?, bairro = ?, estado = ?, "
        "numero_casa = ?, email = ?, data_contratacao = ?, salario_atual = ?, sexo = ?, id_dep = ? "
        "WHERE cpf_f = ?";

    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        fprintf(stderr, "Erro prepare: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[13];
    memset(bind, 0, sizeof(bind));

    unsigned long len_cargo = strlen(f->cargo);
    unsigned long len_nome = strlen(f->nome);
    unsigned long len_nasc = strlen(f->data_nasc);
    unsigned long len_cidade = strlen(f->cidade);
    unsigned long len_bairro = strlen(f->bairro);
    unsigned long len_estado = strlen(f->estado);
    unsigned long len_num = strlen(f->numero_casa);
    unsigned long len_email = strlen(f->email);
    unsigned long len_contr = strlen(f->data_contratacao);
    unsigned long len_sexo = strlen(f->sexo);
    unsigned long len_cpf = strlen(f->cpf_f);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)f->cargo;
    bind[0].length = &len_cargo;

    bind[1].buffer_type = MYSQL_TYPE_STRING;
    bind[1].buffer = (char *)f->nome;
    bind[1].length = &len_nome;

    bind[2].buffer_type = MYSQL_TYPE_STRING;
    bind[2].buffer = (char *)f->data_nasc;
    bind[2].length = &len_nasc;

    bind[3].buffer_type = MYSQL_TYPE_STRING;
    bind[3].buffer = (char *)f->cidade;
    bind[3].length = &len_cidade;

    bind[4].buffer_type = MYSQL_TYPE_STRING;
    bind[4].buffer = (char *)f->bairro;
    bind[4].length = &len_bairro;

    bind[5].buffer_type = MYSQL_TYPE_STRING;
    bind[5].buffer = (char *)f->estado;
    bind[5].length = &len_estado;

    bind[6].buffer_type = MYSQL_TYPE_STRING;
    bind[6].buffer = (char *)f->numero_casa;
    bind[6].length = &len_num;

    bind[7].buffer_type = MYSQL_TYPE_STRING;
    bind[7].buffer = (char *)f->email;
    bind[7].length = &len_email;

    bind[8].buffer_type = MYSQL_TYPE_STRING;
    bind[8].buffer = (char *)f->data_contratacao;
    bind[8].length = &len_contr;

    bind[9].buffer_type = MYSQL_TYPE_FLOAT;
    bind[9].buffer = (char *)&f->salario_atual;

    bind[10].buffer_type = MYSQL_TYPE_STRING;
    bind[10].buffer = (char *)f->sexo;
    bind[10].length = &len_sexo;

    bind[11].buffer_type = MYSQL_TYPE_LONG;
    bind[11].buffer = (char *)&f->id_dep;

    bind[12].buffer_type = MYSQL_TYPE_STRING;
    bind[12].buffer = (char *)f->cpf_f;
    bind[12].length = &len_cpf;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao atualizar funcionario: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    my_ulonglong afetadas = mysql_stmt_affected_rows(stmt);
    mysql_stmt_close(stmt);
    return afetadas > 0;
}

int funcionario_deletar(MYSQL *conn, const char *cpf_f) {
    const char *sql = "DELETE FROM funcionario WHERE cpf_f = ?";
    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[1];
    memset(bind, 0, sizeof(bind));

    unsigned long len_cpf = strlen(cpf_f);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)cpf_f;
    bind[0].length = &len_cpf;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao deletar funcionario: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    my_ulonglong afetadas = mysql_stmt_affected_rows(stmt);
    mysql_stmt_close(stmt);
    return afetadas > 0;
}