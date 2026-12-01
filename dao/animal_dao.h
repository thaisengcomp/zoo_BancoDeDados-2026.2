#ifndef ANIMAL_DAO_H
#define ANIMAL_DAO_H

#include <mysql/mysql.h>

typedef struct {
    char id_pet[7];
    char nome_animal[61];
    int altura_cm;
    float peso_kg;
    char data_nasc[11];
    char pais_origem[61];
    char status_vida[10];
    char sexo[2];
    char id_especie[61];
    int id_viveiro;
    char caminho_foto[256];
} Animal;

int animal_inserir(MYSQL *conn, const Animal *a);
void animal_listar(MYSQL *conn);
int animal_atualizar(MYSQL *conn, const Animal *a);
int animal_deletar(MYSQL *conn, const char *id_pet);
int animal_salvar_foto(MYSQL *conn, const char *id_pet, const char *caminho_arquivo);
int animal_exportar_foto(MYSQL *conn, const char *id_pet, const char *caminho_destino);

#endif