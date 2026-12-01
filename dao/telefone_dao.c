#include "telefone_dao.h"
#include <stdio.h>
#include <string.h>

int telefone_inserir(MYSQL *conn, const Telefone *tel) {
    const char *sql = "INSERT INTO telefone_func (num_telefone, id_func) VALUES (?, ?)";
    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        fprintf(stderr, "Erro prepare: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[2];
    memset(bind, 0, sizeof(bind));

    unsigned long len_num = strlen(tel->num_telefone);
    unsigned long len_cpf = strlen(tel->cpf_f);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)tel->num_telefone;
    bind[0].length = &len_num;

    bind[1].buffer_type = MYSQL_TYPE_STRING;
    bind[1].buffer = (char *)tel->cpf_f;
    bind[1].length = &len_cpf;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao inserir telefone: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    mysql_stmt_close(stmt);
    return 1;
}

void telefone_listar(MYSQL *conn) {
    const char *sql =
        "SELECT t.id_func, f.nome, t.num_telefone "
        "FROM telefone_func t "
        "INNER JOIN funcionario f ON t.id_func = f.cpf_f "
        "ORDER BY f.nome";

    if (mysql_query(conn, sql) != 0) {
        fprintf(stderr, "Erro ao listar telefones: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_RES *res = mysql_store_result(conn);
    if (!res) return;

    printf("\n%-11s | %-25s | %-15s\n", "CPF Func", "Funcionario", "Telefone");
    printf("-----------------------------------------------------------\n");

    MYSQL_ROW row;
    while ((row = mysql_fetch_row(res)) != NULL) {
        printf("%-11s | %-25s | %-15s\n",
               row[0] ? row[0] : "",
               row[1] ? row[1] : "",
               row[2] ? row[2] : "");
    }

    mysql_free_result(res);
}

int telefone_atualizar(MYSQL *conn, const Telefone *antigo, const char *novo_num) {
    const char *sql =
        "UPDATE telefone_func SET num_telefone = ? "
        "WHERE num_telefone = ? AND id_func = ?";

    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        fprintf(stderr, "Erro prepare: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[3];
    memset(bind, 0, sizeof(bind));

    unsigned long len_novo = strlen(novo_num);
    unsigned long len_antigo = strlen(antigo->num_telefone);
    unsigned long len_cpf = strlen(antigo->cpf_f);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)novo_num;
    bind[0].length = &len_novo;

    bind[1].buffer_type = MYSQL_TYPE_STRING;
    bind[1].buffer = (char *)antigo->num_telefone;
    bind[1].length = &len_antigo;

    bind[2].buffer_type = MYSQL_TYPE_STRING;
    bind[2].buffer = (char *)antigo->cpf_f;
    bind[2].length = &len_cpf;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao atualizar telefone: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    my_ulonglong afetadas = mysql_stmt_affected_rows(stmt);
    mysql_stmt_close(stmt);
    return afetadas > 0;
}

int telefone_deletar(MYSQL *conn, const char *num_telefone, const char *cpf_f) {
    const char *sql = "DELETE FROM telefone_func WHERE num_telefone = ? AND id_func = ?";
    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[2];
    memset(bind, 0, sizeof(bind));

    unsigned long len_num = strlen(num_telefone);
    unsigned long len_cpf = strlen(cpf_f);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)num_telefone;
    bind[0].length = &len_num;

    bind[1].buffer_type = MYSQL_TYPE_STRING;
    bind[1].buffer = (char *)cpf_f;
    bind[1].length = &len_cpf;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao deletar telefone: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    my_ulonglong afetadas = mysql_stmt_affected_rows(stmt);
    mysql_stmt_close(stmt);
    return afetadas > 0;
}