#include <stdio.h>
#include <string.h>
#include "config/db.h"
#include "dao/especie_dao.h"
#include "dao/viveiro_dao.h"

void ler_texto(const char *prompt, char *dest, int tam) {
    printf("%s", prompt);
    if (fgets(dest, tam, stdin) != NULL) {
        dest[strcspn(dest, "\n")] = '\0';
    }
}

void menu_especies(MYSQL *conn) {
    int opcao = -1;
    char buf[16];

    while (opcao != 0) {
        printf("\n=== GERENCIAR ESPECIES ===\n");
        printf("1. Cadastrar especie\n");
        printf("2. Listar especies\n");
        printf("3. Atualizar especie\n");
        printf("4. Remover especie\n");
        printf("0. Voltar\n");
        ler_texto("Escolha: ", buf, sizeof(buf));
        sscanf(buf, "%d", &opcao);

        if (opcao == 1) {
            Especie e;
            ler_texto("Nome cientifico: ", e.nome_cientifico, sizeof(e.nome_cientifico));
            ler_texto("Nome popular: ", e.nome_popular, sizeof(e.nome_popular));
            ler_texto("Classe: ", e.classe, sizeof(e.classe));
            ler_texto("Alimentacao (herbivoro/carnivoro/onivoro): ", e.tipo_alimentacao, sizeof(e.tipo_alimentacao));

            if (especie_inserir(conn, &e)) printf("Especie cadastrada!\n");
        } else if (opcao == 2) {
            especie_listar(conn);
        } else if (opcao == 3) {
            Especie e;
            ler_texto("Nome cientifico da especie a atualizar: ", e.nome_cientifico, sizeof(e.nome_cientifico));
            ler_texto("Novo nome popular: ", e.nome_popular, sizeof(e.nome_popular));
            ler_texto("Nova classe: ", e.classe, sizeof(e.classe));
            ler_texto("Nova alimentacao (herbivoro/carnivoro/onivoro): ", e.tipo_alimentacao, sizeof(e.tipo_alimentacao));

            if (especie_atualizar(conn, &e)) printf("Especie atualizada!\n");
            else printf("Nenhuma especie encontrada (ou dados identicos).\n");
        } else if (opcao == 4) {
            char nome[61];
            ler_texto("Nome cientifico a remover: ", nome, sizeof(nome));
            if (especie_deletar(conn, nome)) printf("Especie removida!\n");
            else printf("Especie nao encontrada.\n");
        }
    }
}

void menu_viveiros(MYSQL *conn) {
    int opcao = -1;
    char buf[16];

    while (opcao != 0) {
        printf("\n=== GERENCIAR VIVEIROS ===\n");
        printf("1. Cadastrar viveiro\n");
        printf("2. Listar viveiros\n");
        printf("3. Atualizar viveiro\n");
        printf("4. Remover viveiro\n");
        printf("0. Voltar\n");
        ler_texto("Escolha: ", buf, sizeof(buf));
        sscanf(buf, "%d", &opcao);

        if (opcao == 1) {
            Viveiro v;
            ler_texto("Tipo do viveiro (naturalista/fechado/aquatico): ", v.tipo_viveiro, sizeof(v.tipo_viveiro));
            if (viveiro_inserir(conn, &v)) printf("Viveiro #%d cadastrado!\n", v.cod_viveiro);
        } else if (opcao == 2) {
            viveiro_listar(conn);
        } else if (opcao == 3) {
            Viveiro v;
            ler_texto("Codigo do viveiro a atualizar: ", buf, sizeof(buf));
            sscanf(buf, "%d", &v.cod_viveiro);
            ler_texto("Novo tipo (naturalista/fechado/aquatico): ", v.tipo_viveiro, sizeof(v.tipo_viveiro));

            if (viveiro_atualizar(conn, &v)) printf("Viveiro atualizado!\n");
            else printf("Nenhum viveiro encontrado (ou dados identicos).\n");
        } else if (opcao == 4) {
            int cod;
            ler_texto("Codigo do viveiro a remover: ", buf, sizeof(buf));
            sscanf(buf, "%d", &cod);
            if (viveiro_deletar(conn, cod)) printf("Viveiro removido!\n");
            else printf("Viveiro nao encontrado.\n");
        }
    }
}

int main(void) {
    MYSQL *conn = db_conectar();
    if (!conn) return 1;

    int opcao = -1;
    char buf[16];

    while (opcao != 0) {
        printf("\n=== SISTEMA ZOO ===\n");
        printf("1. Gerenciar Especies\n");
        printf("2. Gerenciar Viveiros\n");
        printf("0. Sair\n");
        ler_texto("Escolha: ", buf, sizeof(buf));
        sscanf(buf, "%d", &opcao);

        if (opcao == 1) menu_especies(conn);
        else if (opcao == 2) menu_viveiros(conn);
    }

    db_desconectar(conn);
    return 0;
}