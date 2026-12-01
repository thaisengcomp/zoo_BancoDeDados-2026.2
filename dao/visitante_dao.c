#include "visitante_dao.h"
#include <stdio.h>
#include <string.h>

int visitante_inserir(MYSQL *conn, const Visitante *vis) {
    const char *sql =
        "INSERT INTO visitante (cpf_v, nome, data_nasc, condicao_estudante) "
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

    unsigned long len_cpf = strlen(vis->cpf_v);
    unsigned long len_nome = strlen(vis->nome);
    unsigned long len_nasc = strlen(vis->data_nasc);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)vis->cpf_v;
    bind[0].length = &len_cpf;

    bind[1].buffer_type = MYSQL_TYPE_STRING;
    bind[1].buffer = (char *)vis->nome;
    bind[1].length = &len_nome;

    bind[2].buffer_type = MYSQL_TYPE_STRING;
    bind[2].buffer = (char *)vis->data_nasc;
    bind[2].length = &len_nasc;

    bind[3].buffer_type = MYSQL_TYPE_LONG;
    bind[3].buffer = (char *)&vis->condicao_estudante;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao inserir visitante: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    mysql_stmt_close(stmt);
    return 1;
}

void visitante_listar(MYSQL *conn) {
    const char *sql = "SELECT cpf_v, nome, data_nasc, condicao_estudante FROM visitante ORDER BY nome";
    if (mysql_query(conn, sql) != 0) {
        fprintf(stderr, "Erro ao listar visitantes: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_RES *res = mysql_store_result(conn);
    if (!res) return;

    printf("\n%-11s | %-25s | %-12s | %-10s\n", "CPF", "Nome", "Nascimento", "Estudante");
    printf("--------------------------------------------------------------------\n");

    MYSQL_ROW row;
    while ((row = mysql_fetch_row(res)) != NULL) {
        const char *est = (row[3] && row[3][0] == '1') ? "Sim" : "Nao";
        printf("%-11s | %-25s | %-12s | %-10s\n",
               row[0] ? row[0] : "",
               row[1] ? row[1] : "",
               row[2] ? row[2] : "",
               est);
    }

    mysql_free_result(res);
}

int visitante_atualizar(MYSQL *conn, const Visitante *vis) {
    const char *sql =
        "UPDATE visitante SET nome = ?, data_nasc = ?, condicao_estudante = ? "
        "WHERE cpf_v = ?";

    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        fprintf(stderr, "Erro prepare: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[4];
    memset(bind, 0, sizeof(bind));

    unsigned long len_nome = strlen(vis->nome);
    unsigned long len_nasc = strlen(vis->data_nasc);
    unsigned long len_cpf = strlen(vis->cpf_v);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)vis->nome;
    bind[0].length = &len_nome;

    bind[1].buffer_type = MYSQL_TYPE_STRING;
    bind[1].buffer = (char *)vis->data_nasc;
    bind[1].length = &len_nasc;

    bind[2].buffer_type = MYSQL_TYPE_LONG;
    bind[2].buffer = (char *)&vis->condicao_estudante;

    bind[3].buffer_type = MYSQL_TYPE_STRING;
    bind[3].buffer = (char *)vis->cpf_v;
    bind[3].length = &len_cpf;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao atualizar visitante: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    my_ulonglong afetadas = mysql_stmt_affected_rows(stmt);
    mysql_stmt_close(stmt);
    return afetadas > 0;
}

int visitante_deletar(MYSQL *conn, const char *cpf_v) {
    const char *sql = "DELETE FROM visitante WHERE cpf_v = ?";
    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[1];
    memset(bind, 0, sizeof(bind));

    unsigned long len_cpf = strlen(cpf_v);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)cpf_v;
    bind[0].length = &len_cpf;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao deletar visitante: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    my_ulonglong afetadas = mysql_stmt_affected_rows(stmt);
    mysql_stmt_close(stmt);
    return afetadas > 0;
}