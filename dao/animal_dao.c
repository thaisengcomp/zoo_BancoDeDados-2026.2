#include "animal_dao.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int carregar_arquivo(const char *caminho, char **dados, unsigned long *tamanho) {
    *dados = NULL;
    *tamanho = 0;

    if (!caminho || caminho[0] == '\0') return 1;

    FILE *fp = fopen(caminho, "rb");
    if (!fp) {
        fprintf(stderr, "Nao foi possivel abrir o arquivo: %s\n", caminho);
        return 0;
    }

    fseek(fp, 0, SEEK_END);
    long tam = ftell(fp);
    rewind(fp);

    if (tam <= 0) {
        fclose(fp);
        return 1;
    }

    *dados = malloc((size_t)tam);
    if (!*dados) {
        fclose(fp);
        return 0;
    }

    fread(*dados, 1, (size_t)tam, fp);
    fclose(fp);
    *tamanho = (unsigned long)tam;
    return 1;
}

int animal_inserir(MYSQL *conn, const Animal *a) {
    char *dados_foto = NULL;
    unsigned long len_foto = 0;

    if (!carregar_arquivo(a->caminho_foto, &dados_foto, &len_foto)) {
        return 0;
    }

    const char *sql =
        "INSERT INTO animal (id_pet, nome_animal, altura_cm, peso_kg, data_nasc, "
        "pais_origem, status_vida, sexo, id_especie, id_viveiro, foto_animal) "
        "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)";

    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) {
        free(dados_foto);
        return 0;
    }

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        fprintf(stderr, "Erro prepare: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        free(dados_foto);
        return 0;
    }

    MYSQL_BIND bind[11];
    memset(bind, 0, sizeof(bind));

    unsigned long len_id = strlen(a->id_pet);
    unsigned long len_nome = strlen(a->nome_animal);
    unsigned long len_nasc = strlen(a->data_nasc);
    unsigned long len_pais = strlen(a->pais_origem);
    unsigned long len_status = strlen(a->status_vida);
    unsigned long len_sexo = strlen(a->sexo);
    unsigned long len_esp = strlen(a->id_especie);
    bool foto_nula = (dados_foto == NULL);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)a->id_pet;
    bind[0].length = &len_id;

    bind[1].buffer_type = MYSQL_TYPE_STRING;
    bind[1].buffer = (char *)a->nome_animal;
    bind[1].length = &len_nome;

    bind[2].buffer_type = MYSQL_TYPE_LONG;
    bind[2].buffer = (char *)&a->altura_cm;

    bind[3].buffer_type = MYSQL_TYPE_FLOAT;
    bind[3].buffer = (char *)&a->peso_kg;

    bind[4].buffer_type = MYSQL_TYPE_STRING;
    bind[4].buffer = (char *)a->data_nasc;
    bind[4].length = &len_nasc;

    bind[5].buffer_type = MYSQL_TYPE_STRING;
    bind[5].buffer = (char *)a->pais_origem;
    bind[5].length = &len_pais;

    bind[6].buffer_type = MYSQL_TYPE_STRING;
    bind[6].buffer = (char *)a->status_vida;
    bind[6].length = &len_status;

    bind[7].buffer_type = MYSQL_TYPE_STRING;
    bind[7].buffer = (char *)a->sexo;
    bind[7].length = &len_sexo;

    bind[8].buffer_type = MYSQL_TYPE_STRING;
    bind[8].buffer = (char *)a->id_especie;
    bind[8].length = &len_esp;

    bind[9].buffer_type = MYSQL_TYPE_LONG;
    bind[9].buffer = (char *)&a->id_viveiro;

    bind[10].buffer_type = MYSQL_TYPE_LONG_BLOB;
    bind[10].buffer = dados_foto;
    bind[10].buffer_length = len_foto;
    bind[10].length = &len_foto;
    bind[10].is_null = &foto_nula;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao inserir animal: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        free(dados_foto);
        return 0;
    }

    mysql_stmt_close(stmt);
    free(dados_foto);
    return 1;
}

void animal_listar(MYSQL *conn) {
    const char *sql =
        "SELECT a.id_pet, a.nome_animal, e.nome_popular, v.cod_viveiro, "
        "v.tipo_viveiro, a.sexo, a.status_vida "
        "FROM animal a "
        "INNER JOIN especie e ON a.id_especie = e.nome_cientifico "
        "INNER JOIN viveiro v ON a.id_viveiro = v.cod_viveiro";

    if (mysql_query(conn, sql) != 0) {
        fprintf(stderr, "Erro ao listar animais: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_RES *res = mysql_store_result(conn);
    if (!res) return;

    printf("\n%-7s | %-18s | %-18s | %-16s | %-4s | %-6s\n",
           "ID", "Animal", "Especie", "Viveiro", "Sexo", "Status");
    printf("------------------------------------------------------------------------------------\n");

    MYSQL_ROW row;
    while ((row = mysql_fetch_row(res)) != NULL) {
        printf("%-7s | %-18s | %-18s | #%s (%-11s) | %-4s | %-6s\n",
               row[0] ? row[0] : "",
               row[1] ? row[1] : "",
               row[2] ? row[2] : "",
               row[3] ? row[3] : "",
               row[4] ? row[4] : "",
               row[5] ? row[5] : "",
               row[6] ? row[6] : "");
    }

    mysql_free_result(res);
}

int animal_atualizar(MYSQL *conn, const Animal *a) {
    char *dados_foto = NULL;
    unsigned long len_foto = 0;

    if (!carregar_arquivo(a->caminho_foto, &dados_foto, &len_foto)) {
        return 0;
    }

    const char *sql =
        "UPDATE animal SET nome_animal = ?, altura_cm = ?, peso_kg = ?, data_nasc = ?, "
        "pais_origem = ?, status_vida = ?, sexo = ?, id_especie = ?, id_viveiro = ?, "
        "foto_animal = COALESCE(?, foto_animal) "
        "WHERE id_pet = ?";

    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) {
        free(dados_foto);
        return 0;
    }

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        fprintf(stderr, "Erro prepare: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        free(dados_foto);
        return 0;
    }

    MYSQL_BIND bind[11];
    memset(bind, 0, sizeof(bind));

    unsigned long len_nome = strlen(a->nome_animal);
    unsigned long len_nasc = strlen(a->data_nasc);
    unsigned long len_pais = strlen(a->pais_origem);
    unsigned long len_status = strlen(a->status_vida);
    unsigned long len_sexo = strlen(a->sexo);
    unsigned long len_esp = strlen(a->id_especie);
    unsigned long len_id = strlen(a->id_pet);
    bool foto_nula = (dados_foto == NULL);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)a->nome_animal;
    bind[0].length = &len_nome;

    bind[1].buffer_type = MYSQL_TYPE_LONG;
    bind[1].buffer = (char *)&a->altura_cm;

    bind[2].buffer_type = MYSQL_TYPE_FLOAT;
    bind[2].buffer = (char *)&a->peso_kg;

    bind[3].buffer_type = MYSQL_TYPE_STRING;
    bind[3].buffer = (char *)a->data_nasc;
    bind[3].length = &len_nasc;

    bind[4].buffer_type = MYSQL_TYPE_STRING;
    bind[4].buffer = (char *)a->pais_origem;
    bind[4].length = &len_pais;

    bind[5].buffer_type = MYSQL_TYPE_STRING;
    bind[5].buffer = (char *)a->status_vida;
    bind[5].length = &len_status;

    bind[6].buffer_type = MYSQL_TYPE_STRING;
    bind[6].buffer = (char *)a->sexo;
    bind[6].length = &len_sexo;

    bind[7].buffer_type = MYSQL_TYPE_STRING;
    bind[7].buffer = (char *)a->id_especie;
    bind[7].length = &len_esp;

    bind[8].buffer_type = MYSQL_TYPE_LONG;
    bind[8].buffer = (char *)&a->id_viveiro;

    bind[9].buffer_type = MYSQL_TYPE_LONG_BLOB;
    bind[9].buffer = dados_foto;
    bind[9].buffer_length = len_foto;
    bind[9].length = &len_foto;
    bind[9].is_null = &foto_nula;

    bind[10].buffer_type = MYSQL_TYPE_STRING;
    bind[10].buffer = (char *)a->id_pet;
    bind[10].length = &len_id;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao atualizar animal: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        free(dados_foto);
        return 0;
    }

    my_ulonglong afetadas = mysql_stmt_affected_rows(stmt);
    mysql_stmt_close(stmt);
    free(dados_foto);
    return afetadas > 0;
}

int animal_deletar(MYSQL *conn, const char *id_pet) {
    const char *sql = "DELETE FROM animal WHERE id_pet = ?";
    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) return 0;

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        mysql_stmt_close(stmt);
        return 0;
    }

    MYSQL_BIND bind[1];
    memset(bind, 0, sizeof(bind));

    unsigned long len_id = strlen(id_pet);

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (char *)id_pet;
    bind[0].length = &len_id;

    if (mysql_stmt_bind_param(stmt, bind) != 0 || mysql_stmt_execute(stmt) != 0) {
        fprintf(stderr, "Erro ao deletar animal: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        return 0;
    }

    my_ulonglong afetadas = mysql_stmt_affected_rows(stmt);
    mysql_stmt_close(stmt);
    return afetadas > 0;
}

int animal_salvar_foto(MYSQL *conn, const char *id_pet, const char *caminho_arquivo) {
    char *dados = NULL;
    unsigned long len_foto = 0;

    if (!carregar_arquivo(caminho_arquivo, &dados, &len_foto) || !dados) {
        return 0;
    }

    const char *sql = "UPDATE animal SET foto_animal = ? WHERE id_pet = ?";
    MYSQL_STMT *stmt = mysql_stmt_init(conn);
    if (!stmt) {
        free(dados);
        return 0;
    }

    if (mysql_stmt_prepare(stmt, sql, strlen(sql)) != 0) {
        fprintf(stderr, "Erro prepare: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        free(dados);
        return 0;
    }

    MYSQL_BIND bind[2];
    memset(bind, 0, sizeof(bind));

    unsigned long len_pet = strlen(id_pet);

    bind[0].buffer_type = MYSQL_TYPE_LONG_BLOB;
    bind[0].buffer = dados;
    bind[0].buffer_length = len_foto;
    bind[0].length = &len_foto;

    bind[1].buffer_type = MYSQL_TYPE_STRING;
    bind[1].buffer = (char *)id_pet;
    bind[1].length = &len_pet;

    int ok = (mysql_stmt_bind_param(stmt, bind) == 0 && mysql_stmt_execute(stmt) == 0);
    if (!ok) fprintf(stderr, "Erro ao salvar foto: %s\n", mysql_stmt_error(stmt));

    my_ulonglong afetadas = ok ? mysql_stmt_affected_rows(stmt) : 0;
    mysql_stmt_close(stmt);
    free(dados);
    return afetadas > 0;
}

int animal_exportar_foto(MYSQL *conn, const char *id_pet, const char *caminho_destino) {
    char sql[128];
    snprintf(sql, sizeof(sql), "SELECT foto_animal FROM animal WHERE id_pet = '%s'", id_pet);

    if (mysql_query(conn, sql) != 0) {
        fprintf(stderr, "Erro ao buscar foto: %s\n", mysql_error(conn));
        return 0;
    }

    MYSQL_RES *res = mysql_store_result(conn);
    if (!res) return 0;

    MYSQL_ROW row = mysql_fetch_row(res);
    unsigned long *lengths = mysql_fetch_lengths(res);

    if (!row || !row[0] || lengths[0] == 0) {
        mysql_free_result(res);
        return 0;
    }

    FILE *fp = fopen(caminho_destino, "wb");
    if (!fp) {
        fprintf(stderr, "Nao foi possivel criar o arquivo: %s\n", caminho_destino);
        mysql_free_result(res);
        return 0;
    }

    fwrite(row[0], 1, lengths[0], fp);
    fclose(fp);
    mysql_free_result(res);
    return 1;
}