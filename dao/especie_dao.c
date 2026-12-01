#include "especie_dao.h"
#include <stdio.h>
#include <string.h>

int especie_inserir(MYSQL *conn, const Especie *e) {
    const char *sql = "INSERT INTO especie (nome_cientifico, nome_popular, classe, tipo_alimentacao) VALUES (?, ?, ?, ?)";
    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        fprintf(stderr, "Erro prepare: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[4];
    memset(bind, 0, sizeof(bind));

    unsigned long len_cient = strlen(e->nome_cientifico);
    unsigned long len_pop   = strlen(e->nome_popular);
    unsigned long len_classe = strlen(e->classe);
    unsigned long len_alim  = strlen(e->tipo_alimentacao);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)e->nome_cientifico;
    bind[0].length = &len_cient;

    bind[1].buffer_type = MYSQL_TYPE_STRING;
    bind[1].buffer = (char *)e->nome_popular;
    bind[1].length = &len_pop;

    bind[2].buffer_type = MYSQL_TYPE_STRING;
    bind[2].buffer = (char *)e->classe;
    bind[2].length = &len_classe;

    bind[3].buffer_type = MYSQL_TYPE_STRING;
    bind[3].buffer = (char *)e->tipo_alimentacao;
    bind[3].length = &len_alim;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao inserir especie: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    mysql_stmt_close(stmt);
    return 1;
}

void especie_listar(MYSQL *conn) {
    const char *sql = "SELECT nome_cientifico, nome_popular, classe, tipo_alimentacao FROM especie";
    if (mysql_query(conn, sql) != 0) {
        fprintf(stderr, "Erro ao listar: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_RES *res = mysql_store_result(conn);
    if (!res) return;

    printf("\n%-30s | %-32s | %-12s | %-12s\n", "Nome Cientifico", "Nome Popular", "Classe", "Alimentacao");
    printf("----------------------------------------------------------------------------\n");

    MYSQL_ROW row;
    while ((row = mysql_fetch_row(res)) != NULL) {
        printf("%-30s | %-32s | %-12s | %-12s\n",
               row[0] ? row[0] : "",
               row[1] ? row[1] : "",
               row[2] ? row[2] : "NULL",
               row[3] ? row[3] : "");
    }

    mysql_free_result(res);
}

int especie_atualizar(MYSQL *conn, const Especie *e) {
    const char *sql = "UPDATE especie SET nome_popular = ?, classe = ?, tipo_alimentacao = ? WHERE nome_cientifico = ?";
    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        fprintf(stderr, "Erro prepare: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[4];
    memset(bind, 0, sizeof(bind));

    unsigned long len_pop   = strlen(e->nome_popular);
    unsigned long len_classe = strlen(e->classe);
    unsigned long len_alim  = strlen(e->tipo_alimentacao);
    unsigned long len_cient = strlen(e->nome_cientifico);

    // Ordem dos binds segue exatamente a ordem dos '?' na query
    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)e->nome_popular;
    bind[0].length = &len_pop;

    bind[1].buffer_type = MYSQL_TYPE_STRING;
    bind[1].buffer = (char *)e->classe;
    bind[1].length = &len_classe;

    bind[2].buffer_type = MYSQL_TYPE_STRING;
    bind[2].buffer = (char *)e->tipo_alimentacao;
    bind[2].length = &len_alim;

    bind[3].buffer_type = MYSQL_TYPE_STRING;
    bind[3].buffer = (char *)e->nome_cientifico;
    bind[3].length = &len_cient;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao atualizar especie: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    my_ulonglong afetadas = mysql_stmt_affected_rows(stmt);
    mysql_stmt_close(stmt);
    return afetadas > 0;
}

int especie_deletar(MYSQL *conn, const char *nome_cientifico) {
    const char *sql = "DELETE FROM especie WHERE nome_cientifico = ?";
    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[1];
    memset(bind, 0, sizeof(bind));
    unsigned long len = strlen(nome_cientifico);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)nome_cientifico;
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