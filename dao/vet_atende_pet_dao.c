#include "vet_atende_pet_dao.h"
#include <stdio.h>
#include <string.h>

int atende_inserir(MYSQL *conn, const Atende *at) {
    const char *sql = "INSERT INTO atende (id_pet, cpf_f) VALUES (?, ?)";
    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        fprintf(stderr, "Erro prepare: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[2];
    memset(bind, 0, sizeof(bind));

    unsigned long len_pet = strlen(at->id_pet);
    unsigned long len_cpf = strlen(at->cpf_f);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)at->id_pet;
    bind[0].length = &len_pet;

    bind[1].buffer_type = MYSQL_TYPE_STRING;
    bind[1].buffer = (char *)at->cpf_f;
    bind[1].length = &len_cpf;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao inserir atendimento: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    mysql_stmt_close(stmt);
    return 1;
}

//aqui o inner join funciona entre o relacionamento atende, animal e funcionario, pq a pk (fk) de veterinario eh o cpf_f da tabela funcionario
void atende_listar(MYSQL *conn) {
    const char *sql =
        "SELECT at.id_pet, a.nome_animal, at.cpf_f, f.nome "
        "FROM atende at "
        "INNER JOIN animal a ON at.id_pet = a.id_pet "
        "INNER JOIN funcionario f ON at.cpf_f = f.cpf_f "
        "ORDER BY a.nome_animal";

    if (mysql_query(conn, sql) != 0) {
        fprintf(stderr, "Erro ao listar atendimentos: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_RES *res = mysql_store_result(conn);
    if (!res) return;

    printf("\n%-7s | %-20s | %-11s | %-25s\n", "ID Pet", "Animal", "CPF Vet", "Veterinario");
    printf("-------------------------------------------------------------------------\n");

    MYSQL_ROW row;
    while ((row = mysql_fetch_row(res)) != NULL) {
        printf("%-7s | %-20s | %-11s | %-25s\n",
               row[0] ? row[0] : "",
               row[1] ? row[1] : "",
               row[2] ? row[2] : "",
               row[3] ? row[3] : "");
    }

    mysql_free_result(res);
}

int atende_atualizar(MYSQL *conn, const Atende *antigo, const char *novo_cpf_f) {
    const char *sql =
        "UPDATE atende SET cpf_f = ? "
        "WHERE id_pet = ? AND cpf_f = ?";

    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        fprintf(stderr, "Erro prepare: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[3];
    memset(bind, 0, sizeof(bind));

    unsigned long len_novo = strlen(novo_cpf_f);
    unsigned long len_pet = strlen(antigo->id_pet);
    unsigned long len_antigo = strlen(antigo->cpf_f);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)novo_cpf_f;
    bind[0].length = &len_novo;

    bind[1].buffer_type = MYSQL_TYPE_STRING;
    bind[1].buffer = (char *)antigo->id_pet;
    bind[1].length = &len_pet;

    bind[2].buffer_type = MYSQL_TYPE_STRING;
    bind[2].buffer = (char *)antigo->cpf_f;
    bind[2].length = &len_antigo;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao atualizar atendimento: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    my_ulonglong afetadas = mysql_stmt_affected_rows(stmt);
    mysql_stmt_close(stmt);
    return afetadas > 0;
}

int atende_deletar(MYSQL *conn, const char *id_pet, const char *cpf_f) {
    const char *sql = "DELETE FROM atende WHERE id_pet = ? AND cpf_f = ?";
    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[2];
    memset(bind, 0, sizeof(bind));

    unsigned long len_pet = strlen(id_pet);
    unsigned long len_cpf = strlen(cpf_f);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)id_pet;
    bind[0].length = &len_pet;

    bind[1].buffer_type = MYSQL_TYPE_STRING;
    bind[1].buffer = (char *)cpf_f;
    bind[1].length = &len_cpf;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao deletar atendimento: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    my_ulonglong afetadas = mysql_stmt_affected_rows(stmt);
    mysql_stmt_close(stmt);
    return afetadas > 0;
}