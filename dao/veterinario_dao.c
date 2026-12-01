#include "veterinario_dao.h"
#include <stdio.h>
#include <string.h>

int veterinario_inserir(MYSQL *conn, const Veterinario *v) {
    const char *sql = "INSERT INTO veterinario (id_func, rqe, ano_formacao) VALUES (?, ?, ?)";
    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        fprintf(stderr, "Erro prepare: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[3];
    memset(bind, 0, sizeof(bind));

    unsigned long len_cpf = strlen(v->cpf_f);
    unsigned long len_rqe = strlen(v->rqe);
    unsigned long len_ano_formacao = strlen(v->ano_formacao);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)v->cpf_f;
    bind[0].length = &len_cpf;

    bind[1].buffer_type = MYSQL_TYPE_STRING;
    bind[1].buffer = (char *)v->rqe;
    bind[1].length = &len_rqe;

    bind[2].buffer_type = MYSQL_TYPE_STRING;
    bind[2].buffer = (char *)v->ano_formacao;
    bind[2].length = &len_ano_formacao;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao inserir veterinario: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    mysql_stmt_close(stmt);
    return 1;
}

void veterinario_listar(MYSQL *conn) {
    const char *sql =
        "SELECT v.id_func, f.nome, v.rqe, v.ano_formacao "
        "FROM veterinario v "
        "INNER JOIN funcionario f ON v.id_func = f.cpf_f "
        "ORDER BY f.nome";

    if (mysql_query(conn, sql) != 0) {
        fprintf(stderr, "Erro ao listar veterinarios: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_RES *res = mysql_store_result(conn);
    if (!res) return;

    printf("\n%-11s | %-25s | %-15s | %-12s\n", "CPF", "Nome", "RQE", "Ano Formacao");
    printf("------------------------------------------------------------------------\n");

    MYSQL_ROW row;
    while ((row = mysql_fetch_row(res)) != NULL) {
        printf("%-11s | %-25s | %-15s | %-12s\n",
               row[0] ? row[0] : "",
               row[1] ? row[1] : "",
               row[2] ? row[2] : "",
               row[3] ? row[3] : "");
    }

    mysql_free_result(res);
}

int veterinario_atualizar(MYSQL *conn, const Veterinario *v) {
    const char *sql = "UPDATE veterinario SET rqe = ?, ano_formacao = ? WHERE id_func = ?";
    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        fprintf(stderr, "Erro prepare: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[3];
    memset(bind, 0, sizeof(bind));

    unsigned long len_rqe = strlen(v->rqe);
    unsigned long len_ano_formacao = strlen(v->ano_formacao);
    unsigned long len_cpf = strlen(v->cpf_f);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)v->rqe;
    bind[0].length = &len_rqe;

    bind[1].buffer_type = MYSQL_TYPE_STRING;
    bind[1].buffer = (char *)v->ano_formacao;
    bind[1].length = &len_ano_formacao;

    bind[2].buffer_type = MYSQL_TYPE_STRING;
    bind[2].buffer = (char *)v->cpf_f;
    bind[2].length = &len_cpf;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao atualizar veterinario: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    my_ulonglong afetadas = mysql_stmt_affected_rows(stmt);
    mysql_stmt_close(stmt);
    return afetadas > 0;
}

int veterinario_deletar(MYSQL *conn, const char *cpf_f) {
    const char *sql = "DELETE FROM veterinario WHERE id_func = ?";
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
        fprintf(stderr, "Erro ao deletar veterinario: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    my_ulonglong afetadas = mysql_stmt_affected_rows(stmt);
    mysql_stmt_close(stmt);
    return afetadas > 0;
}