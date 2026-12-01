#include "animal_come_alimento_dao.h"
#include <stdio.h>
#include <string.h>

int come_inserir(MYSQL *conn, const Come *cm) {
    const char *sql = "INSERT INTO come (id_alimentacao, id_pet) VALUES (?, ?)";
    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        fprintf(stderr, "Erro prepare: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[2];
    memset(bind, 0, sizeof(bind));

    unsigned long len_alimento = strlen(cm->nome_alimento);
    unsigned long len_pet = strlen(cm->id_pet);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)cm->nome_alimento;
    bind[0].length = &len_alimento;

    bind[1].buffer_type = MYSQL_TYPE_STRING;
    bind[1].buffer = (char *)cm->id_pet;
    bind[1].length = &len_pet;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao inserir relacionamento come: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    mysql_stmt_close(stmt);
    return 1;
}

void come_listar(MYSQL *conn) {
    const char *sql =
        "SELECT c.id_pet, a.nome_animal, c.id_alimentacao, al.tipo_alimento "
        "FROM come c "
        "INNER JOIN animal a ON c.id_pet = a.id_pet "
        "INNER JOIN alimentacao al ON c.id_alimentacao = al.nome_alimento "
        "ORDER BY a.nome_animal";

    if (mysql_query(conn, sql) != 0) {
        fprintf(stderr, "Erro ao listar dieta dos animais: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_RES *res = mysql_store_result(conn);
    if (!res) return;

    printf("\n%-7s | %-20s | %-25s | %-10s\n", "ID Pet", "Animal", "Alimento", "Tipo");
    printf("------------------------------------------------------------------------\n");

    MYSQL_ROW row;
    while ((row = mysql_fetch_row(res)) != NULL) {
        printf("%-7s | %-20s | %-25s | %-10s\n",
               row[0] ? row[0] : "",
               row[1] ? row[1] : "",
               row[2] ? row[2] : "",
               row[3] ? row[3] : "");
    }

    mysql_free_result(res);
}

int come_atualizar(MYSQL *conn, const Come *antigo, const char *novo_alimento) {
    const char *sql =
        "UPDATE come SET id_alimentacao = ? "
        "WHERE id_alimentacao = ? AND id_pet = ?";

    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        fprintf(stderr, "Erro prepare: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[3];
    memset(bind, 0, sizeof(bind));

    unsigned long len_novo = strlen(novo_alimento);
    unsigned long len_antigo = strlen(antigo->nome_alimento);
    unsigned long len_pet = strlen(antigo->id_pet);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)novo_alimento;
    bind[0].length = &len_novo;

    bind[1].buffer_type = MYSQL_TYPE_STRING;
    bind[1].buffer = (char *)antigo->nome_alimento;
    bind[1].length = &len_antigo;

    bind[2].buffer_type = MYSQL_TYPE_STRING;
    bind[2].buffer = (char *)antigo->id_pet;
    bind[2].length = &len_pet;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao atualizar relacionamento come: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    my_ulonglong afetadas = mysql_stmt_affected_rows(stmt);
    mysql_stmt_close(stmt);
    return afetadas > 0;
}

int come_deletar(MYSQL *conn, const char *nome_alimento, const char *id_pet) {
    const char *sql = "DELETE FROM come WHERE id_alimentacao = ? AND id_pet = ?";
    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[2];
    memset(bind, 0, sizeof(bind));

    unsigned long len_alimento = strlen(nome_alimento);
    unsigned long len_pet = strlen(id_pet);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)nome_alimento;
    bind[0].length = &len_alimento;

    bind[1].buffer_type = MYSQL_TYPE_STRING;
    bind[1].buffer = (char *)id_pet;
    bind[1].length = &len_pet;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao deletar relacionamento come: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    my_ulonglong afetadas = mysql_stmt_affected_rows(stmt);
    mysql_stmt_close(stmt);
    return afetadas > 0;
}