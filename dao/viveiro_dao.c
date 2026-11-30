#include "viveiro_dao.h"
#include <stdio.h>
#include <string.h>

int viveiro_inserir(MYSQL *conn, Viveiro *v) {
    const char *sql = "INSERT INTO viveiro (tipo_viveiro) VALUES (?)";
    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        fprintf(stderr, "Erro prepare: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[1];
    memset(bind, 0, sizeof(bind));

    unsigned long len_tipo = strlen(v->tipo_viveiro);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)v->tipo_viveiro;
    bind[0].length = &len_tipo;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao inserir viveiro: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    // Recupera o ID gerado automaticamente pelo AUTO_INCREMENT
    v->cod_viveiro = (int)mysql_stmt_insert_id(stmt);

    mysql_stmt_close(stmt);
    return 1;
}

void viveiro_listar(MYSQL *conn) {
    const char *sql = "SELECT cod_viveiro, tipo_viveiro FROM viveiro";
    if (mysql_query(conn, sql) != 0) {
        fprintf(stderr, "Erro ao listar viveiros: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_RES *res = mysql_store_result(conn);
    if (!res) return;

    printf("\n%-8s | %-15s\n", "Codigo", "Tipo de Viveiro");
    printf("--------------------------\n");

    MYSQL_ROW row;
    while ((row = mysql_fetch_row(res)) != NULL) {
        printf("%-8s | %-15s\n",
               row[0] ? row[0] : "",
               row[1] ? row[1] : "");
    }

    mysql_free_result(res);
}

int viveiro_atualizar(MYSQL *conn, const Viveiro *v) {
    const char *sql = "UPDATE viveiro SET tipo_viveiro = ? WHERE cod_viveiro = ?";
    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        fprintf(stderr, "Erro prepare: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[2];
    memset(bind, 0, sizeof(bind));

    unsigned long len_tipo = strlen(v->tipo_viveiro);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)v->tipo_viveiro;
    bind[0].length = &len_tipo;

    bind[1].buffer_type = MYSQL_TYPE_LONG;
    bind[1].buffer = (char *)&v->cod_viveiro;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao atualizar viveiro: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    my_ulonglong afetadas = mysql_stmt_affected_rows(stmt);
    mysql_stmt_close(stmt);
    return afetadas > 0;
}

int viveiro_deletar(MYSQL *conn, int cod_viveiro) {
    const char *sql = "DELETE FROM viveiro WHERE cod_viveiro = ?";
    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[1];
    memset(bind, 0, sizeof(bind));

    bind[0].buffer_type = MYSQL_TYPE_LONG;
    bind[0].buffer = (char *)&cod_viveiro;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao deletar viveiro: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    my_ulonglong afetadas = mysql_stmt_affected_rows(stmt);
    mysql_stmt_close(stmt);
    return afetadas > 0;
}