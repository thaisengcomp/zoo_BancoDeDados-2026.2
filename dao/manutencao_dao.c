#include "manutencao_dao.h"
#include <stdio.h>
#include <string.h>

static const char *obter_tipo_manutencao(int cod) {
    if (cod == 1) return "limpeza";
    if (cod == 2) return "conserto";
    return NULL;
}

int manutencao_inserir(MYSQL *conn, Manutencao *m) {
    const char *tipo = obter_tipo_manutencao(m->cod_manutencao);
    if (!tipo) {
        fprintf(stderr, "Codigo de manutencao invalido (use 1 ou 2).\n");
        return 0;
    }

    strcpy(m->tipo_manutencao, tipo);

    const char *sql =
        "INSERT INTO manutencao (cod_manutencao, data_hora_manutencao, cod_viveiro, tipo_manutencao) "
        "VALUES (?, ?, ?, ?)";

    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        fprintf(stderr, "Erro prepare: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[4];
    memset(bind, 0, sizeof(bind));

    unsigned long len_data = strlen(m->data_hora_manutencao);
    unsigned long len_tipo = strlen(m->tipo_manutencao);

    bind[0].buffer_type = MYSQL_TYPE_LONG;
    bind[0].buffer = (char *)&m->cod_manutencao;

    bind[1].buffer_type = MYSQL_TYPE_STRING;
    bind[1].buffer = (char *)m->data_hora_manutencao;
    bind[1].length = &len_data;

    bind[2].buffer_type = MYSQL_TYPE_LONG;
    bind[2].buffer = (char *)&m->cod_viveiro;

    bind[3].buffer_type = MYSQL_TYPE_STRING;
    bind[3].buffer = (char *)m->tipo_manutencao;
    bind[3].length = &len_tipo;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao inserir manutencao: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    mysql_stmt_close(stmt);
    return 1;
}

void manutencao_listar(MYSQL *conn) {
    const char *sql =
        "SELECT m.data_hora_manutencao, m.cod_viveiro, v.tipo_viveiro, m.cod_manutencao, m.tipo_manutencao "
        "FROM manutencao m "
        "INNER JOIN viveiro v ON m.cod_viveiro = v.cod_viveiro "
        "ORDER BY m.data_hora_manutencao DESC";

    if (mysql_query(conn, sql) != 0) {
        fprintf(stderr, "Erro ao listar manutencoes: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_RES *res = mysql_store_result(conn);
    if (!res) return;

    printf("\n%-20s | %-18s | %-5s | %-10s\n", "Data e Hora", "Viveiro", "Cod", "Tipo");
    printf("----------------------------------------------------------------\n");

    MYSQL_ROW row;
    while ((row = mysql_fetch_row(res)) != NULL) {
        printf("%-20s | #%s (%-12s) | %-5s | %-10s\n",
               row[0] ? row[0] : "",
               row[1] ? row[1] : "",
               row[2] ? row[2] : "",
               row[3] ? row[3] : "",
               row[4] ? row[4] : "");
    }

    mysql_free_result(res);
}

int manutencao_atualizar(MYSQL *conn, const Manutencao *m, int novo_cod_manutencao) {
    const char *novo_tipo = obter_tipo_manutencao(novo_cod_manutencao);
    if (!novo_tipo) {
        fprintf(stderr, "Codigo de manutencao invalido (use 1 ou 2).\n");
        return 0;
    }

    const char *sql =
        "UPDATE manutencao SET cod_manutencao = ?, tipo_manutencao = ? "
        "WHERE data_hora_manutencao = ? AND cod_viveiro = ? AND cod_manutencao = ?";

    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        fprintf(stderr, "Erro prepare: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[5];
    memset(bind, 0, sizeof(bind));

    unsigned long len_tipo = strlen(novo_tipo);
    unsigned long len_data = strlen(m->data_hora_manutencao);

    bind[0].buffer_type = MYSQL_TYPE_LONG;
    bind[0].buffer = (char *)&novo_cod_manutencao;

    bind[1].buffer_type = MYSQL_TYPE_STRING;
    bind[1].buffer = (char *)novo_tipo;
    bind[1].length = &len_tipo;

    bind[2].buffer_type = MYSQL_TYPE_STRING;
    bind[2].buffer = (char *)m->data_hora_manutencao;
    bind[2].length = &len_data;

    bind[3].buffer_type = MYSQL_TYPE_LONG;
    bind[3].buffer = (char *)&m->cod_viveiro;

    bind[4].buffer_type = MYSQL_TYPE_LONG;
    bind[4].buffer = (char *)&m->cod_manutencao;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao atualizar manutencao: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    my_ulonglong afetadas = mysql_stmt_affected_rows(stmt);
    mysql_stmt_close(stmt);
    return afetadas > 0;
}

int manutencao_deletar(MYSQL *conn, const char *data_hora_manutencao, int cod_viveiro, int cod_manutencao) {
    const char *sql =
        "DELETE FROM manutencao "
        "WHERE data_hora_manutencao = ? AND cod_viveiro = ? AND cod_manutencao = ?";

    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[3];
    memset(bind, 0, sizeof(bind));

    unsigned long len_data = strlen(data_hora_manutencao);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)data_hora_manutencao;
    bind[0].length = &len_data;

    bind[1].buffer_type = MYSQL_TYPE_LONG;
    bind[1].buffer = (char *)&cod_viveiro;

    bind[2].buffer_type = MYSQL_TYPE_LONG;
    bind[2].buffer = (char *)&cod_manutencao;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao deletar manutencao: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    my_ulonglong afetadas = mysql_stmt_affected_rows(stmt);
    mysql_stmt_close(stmt);
    return afetadas > 0;
}