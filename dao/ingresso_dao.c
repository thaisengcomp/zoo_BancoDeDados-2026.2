#include "ingresso_dao.h"
#include <stdio.h>
#include <string.h>

int ingresso_inserir(MYSQL *conn, const Ingresso *ing) {
    const char *sql =
        "INSERT INTO ingresso (cod_ingresso, tipo_ingresso, data_hora, forma_pagamento, id_visitante, id_funcionario) "
        "VALUES (?, ?, ?, ?, ?, ?)";

    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        fprintf(stderr, "Erro prepare: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[6];
    memset(bind, 0, sizeof(bind));

    unsigned long len_cod = strlen(ing->cod_ingresso);
    unsigned long len_tipo = strlen(ing->tipo_ingresso);
    unsigned long len_data = strlen(ing->data_hora);
    unsigned long len_pag = strlen(ing->forma_pagamento);
    unsigned long len_cpfv = strlen(ing->cpf_v);
    unsigned long len_cpff = strlen(ing->cpf_f);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)ing->cod_ingresso;
    bind[0].length = &len_cod;

    bind[1].buffer_type = MYSQL_TYPE_STRING;
    bind[1].buffer = (char *)ing->tipo_ingresso;
    bind[1].length = &len_tipo;

    bind[2].buffer_type = MYSQL_TYPE_STRING;
    bind[2].buffer = (char *)ing->data_hora;
    bind[2].length = &len_data;

    bind[3].buffer_type = MYSQL_TYPE_STRING;
    bind[3].buffer = (char *)ing->forma_pagamento;
    bind[3].length = &len_pag;

    bind[4].buffer_type = MYSQL_TYPE_STRING;
    bind[4].buffer = (char *)ing->cpf_v;
    bind[4].length = &len_cpfv;

    bind[5].buffer_type = MYSQL_TYPE_STRING;
    bind[5].buffer = (char *)ing->cpf_f;
    bind[5].length = &len_cpff;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao inserir ingresso: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    mysql_stmt_close(stmt);
    return 1;
}

void ingresso_listar(MYSQL *conn) {
    const char *sql =
        "SELECT i.cod_ingresso, i.tipo_ingresso, i.data_hora, i.forma_pagamento, v.nome, f.nome "
        "FROM ingresso i "
        "INNER JOIN visitante v ON i.id_visitante = v.cpf_v "
        "INNER JOIN funcionario f ON i.id_funcionario = f.cpf_f "
        "ORDER BY i.data_hora DESC";

    if (mysql_query(conn, sql) != 0) {
        fprintf(stderr, "Erro ao listar ingressos: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_RES *res = mysql_store_result(conn);
    if (!res) return;

    printf("\n%-15s | %-10s | %-19s | %-12s | %-20s | %-20s\n",
           "Cod", "Tipo", "Data/Hora", "Pagamento", "Visitante", "Vendedor");
    printf("--------------------------------------------------------------------------------------------------------------\n");

    MYSQL_ROW row;
    while ((row = mysql_fetch_row(res)) != NULL) {
        printf("%-15s | %-10s | %-19s | %-12s | %-20s | %-20s\n",
               row[0] ? row[0] : "",
               row[1] ? row[1] : "",
               row[2] ? row[2] : "",
               row[3] ? row[3] : "",
               row[4] ? row[4] : "",
               row[5] ? row[5] : "");
    }

    mysql_free_result(res);
}

int ingresso_atualizar(MYSQL *conn, const Ingresso *ing) {
    const char *sql =
        "UPDATE ingresso SET tipo_ingresso = ?, data_hora = ?, forma_pagamento = ?, id_visitante = ?, id_funcionario = ? "
        "WHERE cod_ingresso = ?";

    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        fprintf(stderr, "Erro prepare: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[6];
    memset(bind, 0, sizeof(bind));

    unsigned long len_tipo = strlen(ing->tipo_ingresso);
    unsigned long len_data = strlen(ing->data_hora);
    unsigned long len_pag = strlen(ing->forma_pagamento);
    unsigned long len_cpfv = strlen(ing->cpf_v);
    unsigned long len_cpff = strlen(ing->cpf_f);
    unsigned long len_cod = strlen(ing->cod_ingresso);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)ing->tipo_ingresso;
    bind[0].length = &len_tipo;

    bind[1].buffer_type = MYSQL_TYPE_STRING;
    bind[1].buffer = (char *)ing->data_hora;
    bind[1].length = &len_data;

    bind[2].buffer_type = MYSQL_TYPE_STRING;
    bind[2].buffer = (char *)ing->forma_pagamento;
    bind[2].length = &len_pag;

    bind[3].buffer_type = MYSQL_TYPE_STRING;
    bind[3].buffer = (char *)ing->cpf_v;
    bind[3].length = &len_cpfv;

    bind[4].buffer_type = MYSQL_TYPE_STRING;
    bind[4].buffer = (char *)ing->cpf_f;
    bind[4].length = &len_cpff;

    bind[5].buffer_type = MYSQL_TYPE_STRING;
    bind[5].buffer = (char *)ing->cod_ingresso;
    bind[5].length = &len_cod;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao atualizar ingresso: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    my_ulonglong afetadas = mysql_stmt_affected_rows(stmt);
    mysql_stmt_close(stmt);
    return afetadas > 0;
}

int ingresso_deletar(MYSQL *conn, const char *cod_ingresso) {
    const char *sql = "DELETE FROM ingresso WHERE cod_ingresso = ?";
    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[1];
    memset(bind, 0, sizeof(bind));

    unsigned long len_cod = strlen(cod_ingresso);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)cod_ingresso;
    bind[0].length = &len_cod;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao deletar ingresso: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    my_ulonglong afetadas = mysql_stmt_affected_rows(stmt);
    mysql_stmt_close(stmt);
    return afetadas > 0;
}