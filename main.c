#include <stdio.h>
#include <string.h>
#include "config/db.h"
#include "dao/especie_dao.h"

void ler_texto(const char *prompt, char *dest, int tam) {
    printf("%s", prompt);
    if (fgets(dest, tam, stdin) != NULL) {
        dest[strcspn(dest, "\n")] = '\0'; // Remove o \n do final
    }
}

int main(void) {
    MYSQL *conn = db_conectar();
    if (!conn) return 1;

    int opcao = -1;
    char buf[16];

    while (opcao != 0) {
        printf("\n=== ZOO - GERENCIAR ESPECIES ===\n");
        printf("1. Cadastrar especie\n");
        printf("2. Listar especies\n");
        printf("3. Atualizar especie\n");
        printf("4. Remover especie\n");
        printf("0. Sair\n");
        ler_texto("Escolha: ", buf, sizeof(buf));
        sscanf(buf, "%d", &opcao);

        if (opcao == 1) {
            Especie e;
            ler_texto("Nome cientifico: ", e.nome_cientifico, sizeof(e.nome_cientifico));
            ler_texto("Nome popular: ", e.nome_popular, sizeof(e.nome_popular));
            ler_texto("Classe: ", e.classe, sizeof(e.classe));
            ler_texto("Alimentacao (herbivoro/carnivoro/onivoro): ", e.tipo_alimentacao, sizeof(e.tipo_alimentacao));

            if (especie_inserir(conn, &e)) {
                printf("Especie cadastrada com sucesso!\n");
            }
        } else if (opcao == 2) {
            especie_listar(conn);
        } else if (opcao == 3) {
            Especie e;
            ler_texto("Nome cientifico da especie a atualizar: ", e.nome_cientifico, sizeof(e.nome_cientifico));
            ler_texto("Novo nome popular: ", e.nome_popular, sizeof(e.nome_popular));
            ler_texto("Nova classe (ave/mamifero/reptil/peixe/inseto): ", e.classe, sizeof(e.classe));
            ler_texto("Nova alimentacao (herbivoro/carnivoro/onivoro): ", e.tipo_alimentacao, sizeof(e.tipo_alimentacao));

            if (especie_atualizar(conn, &e)) {
                printf("Especie atualizada com sucesso!\n");
            } else {
                printf("Nenhuma especie encontrada (ou dados identicos aos atuais).\n");
            }
        } else if (opcao == 4) {
            char chave[61];
            ler_texto("Nome cientifico para remover: ", chave, sizeof(chave));
            if (especie_deletar(conn, chave)) {
                printf("Especie removida!\n");
            } else {
                printf("Nenhuma especie encontrada com esse nome.\n");
            }
        }
    }

    db_desconectar(conn);
    return 0;
}