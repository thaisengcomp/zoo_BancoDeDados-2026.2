#include "func_faz_manut_dao.h"
#include <stdio.h>
#include <string.h>

int faz_inserir(MYSQL *conn, const Faz *fz) {
    const char *sql =
        "INSERT INTO faz (id_func, data_hora_manutencao, cod_manutencao, id_viveiro) "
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

    unsigned long len_cpf = strlen(fz->cpf_f);
    unsigned long len_data = strlen(fz->data_hora_manutencao);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)fz->cpf_f;
    bind[0].length = &len_cpf;

    bind[1].buffer_type = MYSQL_TYPE_STRING;
    bind[1].buffer = (char *)fz->data_hora_manutencao;
    bind[1].length = &len_data;

    bind[2].buffer_type = MYSQL_TYPE_LONG;
    bind[2].buffer = (char *)&fz->cod_manutencao;

    bind[3].buffer_type = MYSQL_TYPE_LONG;
    bind[3].buffer = (char *)&fz->cod_viveiro;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao inserir relacionamento faz: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    mysql_stmt_close(stmt);
    return 1;
}

void faz_listar(MYSQL *conn) {
    const char *sql =
        "SELECT fz.id_func, f.nome, fz.data_hora_manutencao, fz.id_viveiro, fz.cod_manutencao, m.tipo_manutencao "
        "FROM faz fz "
        "INNER JOIN funcionario f ON fz.id_func = f.cpf_f "
        "INNER JOIN manutencao m "
        "  ON fz.data_hora_manutencao = m.data_hora_manutencao "
        " AND fz.cod_manutencao = m.cod_manutencao "
        " AND fz.id_viveiro = m.id_viveiro "
        "ORDER BY fz.data_hora_manutencao DESC";

    if (mysql_query(conn, sql) != 0) {
        fprintf(stderr, "Erro ao listar manutencoes feitas: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_RES *res = mysql_store_result(conn);
    if (!res) return;

    printf("\n%-11s | %-20s | %-19s | %-7s | %-12s\n",
           "CPF Func", "Funcionario", "Data/Hora", "Viveiro", "Tipo");
    printf("--------------------------------------------------------------------------------\n");

    MYSQL_ROW row;
    while ((row = mysql_fetch_row(res)) != NULL) {
        printf("%-11s | %-20s | %-19s | #%-6s | %s (%s)\n",
               row[0] ? row[0] : "",
               row[1] ? row[1] : "",
               row[2] ? row[2] : "",
               row[3] ? row[3] : "",
               row[4] ? row[4] : "",
               row[5] ? row[5] : "");
    }

    mysql_free_result(res);
}

int faz_atualizar(MYSQL *conn, const Faz *antigo, const char *novo_cpf_f) {
    const char *sql =
        "UPDATE faz SET id_func = ? "
        "WHERE id_func = ? AND data_hora_manutencao = ? AND cod_manutencao = ? AND id_viveiro = ?";

    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        fprintf(stderr, "Erro prepare: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[5];
    memset(bind, 0, sizeof(bind));

    unsigned long len_novo = strlen(novo_cpf_f);
    unsigned long len_antigo = strlen(antigo->cpf_f);
    unsigned long len_data = strlen(antigo->data_hora_manutencao);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)novo_cpf_f;
    bind[0].length = &len_novo;

    bind[1].buffer_type = MYSQL_TYPE_STRING;
    bind[1].buffer = (char *)antigo->cpf_f;
    bind[1].length = &len_antigo;

    bind[2].buffer_type = MYSQL_TYPE_STRING;
    bind[2].buffer = (char *)antigo->data_hora_manutencao;
    bind[2].length = &len_data;

    bind[3].buffer_type = MYSQL_TYPE_LONG;
    bind[3].buffer = (char *)&antigo->cod_manutencao;

    bind[4].buffer_type = MYSQL_TYPE_LONG;
    bind[4].buffer = (char *)&antigo->cod_viveiro;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao atualizar relacionamento faz: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    my_ulonglong afetadas = mysql_stmt_affected_rows(stmt);
    mysql_stmt_close(stmt);
    return afetadas > 0;
}

int faz_deletar(MYSQL *conn, const Faz *fz) {
    const char *sql =
        "DELETE FROM faz "
        "WHERE id_func = ? AND data_hora_manutencao = ? AND cod_manutencao = ? AND id_viveiro = ?";

    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[4];
    memset(bind, 0, sizeof(bind));

    unsigned long len_cpf = strlen(fz->cpf_f);
    unsigned long len_data = strlen(fz->data_hora_manutencao);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)fz->cpf_f;
    bind[0].length = &len_cpf;

    bind[1].buffer_type = MYSQL_TYPE_STRING;
    bind[1].buffer = (char *)fz->data_hora_manutencao;
    bind[1].length = &len_data;

    bind[2].buffer_type = MYSQL_TYPE_LONG;
    bind[2].buffer = (char *)&fz->cod_manutencao;

    bind[3].buffer_type = MYSQL_TYPE_LONG;
    bind[3].buffer = (char *)&fz->cod_viveiro;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao deletar relacionamento faz: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    my_ulonglong afetadas = mysql_stmt_affected_rows(stmt);
    mysql_stmt_close(stmt);
    return afetadas > 0;
}