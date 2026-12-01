#include "departamento_dao.h"
#include <stdio.h>
#include <string.h>

int departamento_inserir(MYSQL *conn, Departamento *dep) {
    const char *sql = "INSERT INTO departamento (nome) VALUES (?)";
    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        fprintf(stderr, "Erro prepare: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[1];
    memset(bind, 0, sizeof(bind));

    unsigned long len_nome = strlen(dep->nome);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)dep->nome;
    bind[0].length = &len_nome;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao inserir departamento: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    // Recupera o ID gerado automaticamente pelo AUTO_INCREMENT
    dep->cod_dep = (int)mysql_stmt_insert_id(stmt);

    mysql_stmt_close(stmt);
    return 1;
}

void departamento_listar(MYSQL *conn) {
    const char *sql = "SELECT cod_dep, nome FROM departamento";
    if (mysql_query(conn, sql) != 0) {
        fprintf(stderr, "Erro ao listar departamentos: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_RES *res = mysql_store_result(conn);
    if (!res) return;

    printf("\n%-8s | %-20s\n", "Codigo", "Nome");
    printf("--------------------------\n");

    MYSQL_ROW row;
    while ((row = mysql_fetch_row(res)) != NULL) {
        printf("%-8s | %-20s\n",
               row[0] ? row[0] : "",
               row[1] ? row[1] : "");
    }

    mysql_free_result(res);
}

int departamento_atualizar(MYSQL *conn, const Departamento *antigo, const char *novo_nome) {
    const char *sql = "UPDATE departamento SET nome = ? WHERE cod_dep = ?";
    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        fprintf(stderr, "Erro prepare: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[2];
    memset(bind, 0, sizeof(bind));

    unsigned long len_nome = strlen(novo_nome);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)novo_nome;
    bind[0].length = &len_nome;

    bind[1].buffer_type = MYSQL_TYPE_LONG;
    bind[1].buffer = (char *)&antigo->cod_dep;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao atualizar departamento: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    my_ulonglong afetadas = mysql_stmt_affected_rows(stmt);
    mysql_stmt_close(stmt);
    return afetadas > 0;
}

int departamento_deletar(MYSQL *conn, int cod_dep) {
    const char *sql = "DELETE FROM departamento WHERE cod_dep = ?";
    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[1];
    memset(bind, 0, sizeof(bind));

    bind[0].buffer_type = MYSQL_TYPE_LONG;
    bind[0].buffer = (char *)&cod_dep;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao deletar departamento: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    my_ulonglong afetadas = mysql_stmt_affected_rows(stmt);
    mysql_stmt_close(stmt);
    return afetadas > 0;
}