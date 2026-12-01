#include "alimentacao_dao.h"
#include <stdio.h>
#include <string.h>

int alimento_inserir(MYSQL *conn, const Alimento *al) {
    const char *sql = "INSERT INTO alimentacao (nome_alimento, fornecedor, tipo_alimento) VALUES (?, ?, ?)";
    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        fprintf(stderr, "Erro prepare: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[3];
    memset(bind, 0, sizeof(bind));

    unsigned long len_alimento = strlen(al->nome_alimento);
    unsigned long len_fornecedor = strlen(al->fornecedor);
    unsigned long len_tipo = strlen(al->tipo_alimento);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)al->nome_alimento;
    bind[0].length = &len_alimento;

    bind[1].buffer_type = MYSQL_TYPE_STRING;
    bind[1].buffer = (char *)al->fornecedor;
    bind[1].length = &len_fornecedor;

    bind[2].buffer_type = MYSQL_TYPE_STRING;
    bind[2].buffer = (char *)al->tipo_alimento;
    bind[2].length = &len_tipo;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao inserir alimento: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    mysql_stmt_close(stmt);
    return 1;
}

void alimento_listar(MYSQL *conn) {
    const char *sql = "SELECT nome_alimento, fornecedor, tipo_alimento FROM alimentacao";
    if (mysql_query(conn, sql) != 0) {
        fprintf(stderr, "Erro ao listar: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_RES *res = mysql_store_result(conn);
    if (!res) return;

    printf("\n%-25s | %-20s | %-12s\n", "Nome do Alimento", "Fornecedor", "Tipo");
    printf("---------------------------------------------------------------\n");

    MYSQL_ROW row;
    while ((row = mysql_fetch_row(res)) != NULL) {
        printf("%-25s | %-20s | %-12s\n",
               row[0] ? row[0] : "",
               row[1] ? row[1] : "",
               row[2] ? row[2] : "NULL");
    }

    mysql_free_result(res);
}

int alimento_atualizar(MYSQL *conn, const Alimento *al) {
    const char *sql = "UPDATE alimentacao SET fornecedor = ?, tipo_alimento = ? WHERE nome_alimento = ?";
    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        fprintf(stderr, "Erro prepare: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[3];
    memset(bind, 0, sizeof(bind));

    unsigned long len_fornecedor = strlen(al->fornecedor);
    unsigned long len_tipo = strlen(al->tipo_alimento);
    unsigned long len_alimento = strlen(al->nome_alimento);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)al->fornecedor;
    bind[0].length = &len_fornecedor;

    bind[1].buffer_type = MYSQL_TYPE_STRING;
    bind[1].buffer = (char *)al->tipo_alimento;
    bind[1].length = &len_tipo;

    bind[2].buffer_type = MYSQL_TYPE_STRING;
    bind[2].buffer = (char *)al->nome_alimento;
    bind[2].length = &len_alimento;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao atualizar alimento: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    my_ulonglong afetadas = mysql_stmt_affected_rows(stmt);
    mysql_stmt_close(stmt);
    return afetadas > 0;
}

int alimento_deletar(MYSQL *conn, const char *nome_alimento) {
    const char *sql = "DELETE FROM alimentacao WHERE nome_alimento = ?";
    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[1];
    memset(bind, 0, sizeof(bind));
    unsigned long len = strlen(nome_alimento);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)nome_alimento;
    bind[0].length = &len;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao deletar: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    my_ulonglong afetadas = mysql_stmt_affected_rows(stmt);
    mysql_stmt_close(stmt);
    return afetadas > 0;
}