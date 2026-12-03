#include <stdio.h>
#include <string.h>
#include "config/db.h"
#include "dao/especie_dao.h"
#include "dao/viveiro_dao.h"
#include "dao/animal_dao.h"
#include "dao/manutencao_dao.h"
#include "dao/alimentacao_dao.h"
#include "dao/animal_come_alimento_dao.h"
#include "dao/departamento_dao.h"
#include "dao/funcionario_dao.h"
#include "dao/veterinario_dao.h"
#include "dao/vet_atende_pet_dao.h"
#include "dao/func_faz_manut_dao.h"
#include "dao/visitante_dao.h"
#include "dao/ingresso_dao.h"
#include "dao/telefone_dao.h"

void ler_texto(const char *prompt, char *dest, int tam) {
    printf("%s", prompt);
    if (fgets(dest, tam, stdin) != NULL) {
        if (strchr(dest, '\n') == NULL) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
        } else {
            dest[strcspn(dest, "\n")] = '\0';
        }
    }
}

void escolher_opcao(const char *titulo, const char *opcoes[], int total, char *dest) {
    char buf[16];
    int escolha = 0;

    while (escolha < 1 || escolha > total) {
        printf("%s\n", titulo);
        for (int i = 0; i < total; i++) {
            printf("  %d. %s\n", i + 1, opcoes[i]);
        }
        ler_texto("Escolha: ", buf, sizeof(buf));
        sscanf(buf, "%d", &escolha);
    }

    strcpy(dest, opcoes[escolha - 1]);
}

const char *classes[] = {"Mamifero", "Ave", "Reptil", "Anfibio", "Peixe"};
const char *alimentacoes[] = {"herbivoro", "carnivoro", "onivoro"};
const char *viveiros[] = {"naturalista", "fechado", "aquatico"};
const char *status_opcoes[] = {"vivo", "morto"};
const char *sexos[] = {"M", "F"};
const char *tipos_manutencao[] = {"limpeza", "conserto"};
const char *tipos_alimento[] = {"planta", "grao", "carne", "viva"};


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
            escolher_opcao("Classe:", classes, 5, e.classe);
            escolher_opcao("Alimentacao:", alimentacoes, 3, e.tipo_alimentacao);

            if (especie_inserir(conn, &e)) printf("Especie cadastrada!\n");
        } else if (opcao == 2) {
            especie_listar(conn);
        } else if (opcao == 3) {
            Especie e;
            ler_texto("Nome cientifico da especie a atualizar: ", e.nome_cientifico, sizeof(e.nome_cientifico));
            ler_texto("Novo nome popular: ", e.nome_popular, sizeof(e.nome_popular));
            escolher_opcao("Classe:", classes, 5, e.classe);
            escolher_opcao("Alimentacao:", alimentacoes, 3, e.tipo_alimentacao);

            if (especie_atualizar(conn, &e)) printf("Especie atualizada!\n");
            else printf("Nenhuma especie encontrada (ou dados identicos).\n");
        } else if (opcao == 4) {
            char nome[61];
            especie_listar(conn);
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
            escolher_opcao("Tipo:", viveiros, 3, v.tipo_viveiro);
            if (viveiro_inserir(conn, &v)) printf("Viveiro #%d cadastrado!\n", v.cod_viveiro);
        } else if (opcao == 2) {
            viveiro_listar(conn);
        } else if (opcao == 3) {
            Viveiro v;
            ler_texto("Codigo do viveiro a atualizar: ", buf, sizeof(buf));
            sscanf(buf, "%d", &v.cod_viveiro);
            escolher_opcao("Tipo:", viveiros, 3, v.tipo_viveiro);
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

void menu_animais(MYSQL *conn) {
    int opcao = -1;
    char buf[32];
    const char *status_opcoes[] = {"vivo", "morto"};
    const char *sexos[] = {"M", "F"};

    while (opcao != 0) {
        printf("\n=== GERENCIAR ANIMAIS ===\n");
        printf("1. Cadastrar animal\n");
        printf("2. Listar animais\n");
        printf("3. Atualizar animal\n");
        printf("4. Remover animal\n");
        printf("5. Salvar foto do animal\n");
        printf("6. Exportar foto do animal\n");
        printf("0. Voltar\n");
        ler_texto("Escolha: ", buf, sizeof(buf));
        sscanf(buf, "%d", &opcao);

        if (opcao == 1) {
            Animal a;
            ler_texto("ID do pet (6 caracteres): ", a.id_pet, sizeof(a.id_pet));
            ler_texto("Nome do animal: ", a.nome_animal, sizeof(a.nome_animal));
            ler_texto("Altura (cm): ", buf, sizeof(buf));
            sscanf(buf, "%d", &a.altura_cm);
            ler_texto("Peso (kg): ", buf, sizeof(buf));
            sscanf(buf, "%f", &a.peso_kg);
            ler_texto("Data de nascimento (AAAA-MM-DD): ", a.data_nasc, sizeof(a.data_nasc));
            ler_texto("Pais de origem: ", a.pais_origem, sizeof(a.pais_origem));
            escolher_opcao("Status de vida:", status_opcoes, 2, a.status_vida);
            escolher_opcao("Sexo:", sexos, 2, a.sexo);

            printf("\n--- Especies disponiveis ---\n");
            especie_listar(conn);
            ler_texto("Nome cientifico da especie: ", a.id_especie, sizeof(a.id_especie));

            printf("\n--- Viveiros disponiveis ---\n");
            viveiro_listar(conn);
            ler_texto("Codigo do viveiro: ", buf, sizeof(buf));
            sscanf(buf, "%d", &a.id_viveiro);
            ler_texto("Caminho da foto (Enter para pular): ", a.caminho_foto, sizeof(a.caminho_foto));

            if (animal_inserir(conn, &a)) printf("Animal cadastrado!\n");
        } else if (opcao == 2) {
            animal_listar(conn);
        } else if (opcao == 3) {
            Animal a;
            ler_texto("ID do pet a atualizar: ", a.id_pet, sizeof(a.id_pet));
            ler_texto("Novo nome do animal: ", a.nome_animal, sizeof(a.nome_animal));
            ler_texto("Nova altura (cm): ", buf, sizeof(buf));
            sscanf(buf, "%d", &a.altura_cm);
            ler_texto("Novo peso (kg): ", buf, sizeof(buf));
            sscanf(buf, "%f", &a.peso_kg);
            ler_texto("Nova data de nascimento (AAAA-MM-DD): ", a.data_nasc, sizeof(a.data_nasc));
            ler_texto("Novo pais de origem: ", a.pais_origem, sizeof(a.pais_origem));
            escolher_opcao("Novo status de vida:", status_opcoes, 2, a.status_vida);
            escolher_opcao("Novo sexo:", sexos, 2, a.sexo);

            printf("\n--- Especies disponiveis ---\n");
            especie_listar(conn);
            ler_texto("Novo nome cientifico da especie: ", a.id_especie, sizeof(a.id_especie));

            printf("\n--- Viveiros disponiveis ---\n");
            viveiro_listar(conn);
            ler_texto("Novo codigo do viveiro: ", buf, sizeof(buf));
            sscanf(buf, "%d", &a.id_viveiro);
            ler_texto("Novo caminho da foto (Enter para manter a atual): ", a.caminho_foto, sizeof(a.caminho_foto));

            if (animal_atualizar(conn, &a)) printf("Animal atualizado!\n");
            else printf("Nenhum animal encontrado (ou dados identicos).\n");
        } else if (opcao == 4) {
            char id[7];
            printf("\n--- Especies disponiveis ---\n");
            especie_listar(conn);
            ler_texto("ID do pet a remover: ", id, sizeof(id));
            if (animal_deletar(conn, id)) printf("Animal removido!\n");
            else printf("Animal nao encontrado.\n");
        } else if (opcao == 5) {
            char id[7], caminho[256];
            animal_listar(conn);
            ler_texto("ID do pet: ", id, sizeof(id));
            ler_texto("Caminho da foto (ex: leao.jpg): ", caminho, sizeof(caminho));
            if (animal_salvar_foto(conn, id, caminho)) printf("Foto salva no banco!\n");
            else printf("Erro ao salvar foto (verifique o ID e o arquivo).\n");
        } else if (opcao == 6) {
            char id[7], destino[256];
            animal_listar(conn);
            ler_texto("ID do pet: ", id, sizeof(id));
            ler_texto("Salvar como (ex: copia_leao.jpg): ", destino, sizeof(destino));
            if (animal_exportar_foto(conn, id, destino)) printf("Foto exportada com sucesso!\n");
            else printf("Foto nao encontrada para este animal.\n");
        }
    }
}

void menu_manutencoes(MYSQL *conn) {
    int opcao = -1;
    char buf[32];

    while (opcao != 0) {
        printf("\n=== GERENCIAR MANUTENCOES ===\n");
        printf("1. Cadastrar manutencao\n");
        printf("2. Listar manutencoes\n");
        printf("3. Atualizar manutencao\n");
        printf("4. Remover manutencao\n");
        printf("0. Voltar\n");
        ler_texto("Escolha: ", buf, sizeof(buf));
        sscanf(buf, "%d", &opcao);

        if (opcao == 1) {
            Manutencao m;
            ler_texto("Data e hora (AAAA-MM-DD HH:MM:SS): ", m.data_hora_manutencao, sizeof(m.data_hora_manutencao));

            printf("\n--- Viveiros disponiveis ---\n");
            viveiro_listar(conn);
            ler_texto("Codigo do viveiro: ", buf, sizeof(buf));
            sscanf(buf, "%d", &m.cod_viveiro);

            ler_texto("Codigo da manutencao (1 - limpeza | 2 - conserto): ", buf, sizeof(buf));
            sscanf(buf, "%d", &m.cod_manutencao);

            if (manutencao_inserir(conn, &m)) printf("Manutencao cadastrada!\n");
        } else if (opcao == 2) {
            manutencao_listar(conn);
        } else if (opcao == 3) {
            Manutencao m;
            int novo_cod;

            manutencao_listar(conn);
            ler_texto("Data e hora da manutencao (AAAA-MM-DD HH:MM:SS): ", m.data_hora_manutencao, sizeof(m.data_hora_manutencao));
            ler_texto("Codigo do viveiro: ", buf, sizeof(buf));
            sscanf(buf, "%d", &m.cod_viveiro);
            ler_texto("Codigo atual da manutencao (1 - limpeza | 2 - conserto): ", buf, sizeof(buf));
            sscanf(buf, "%d", &m.cod_manutencao);

            ler_texto("Novo codigo da manutencao (1 - limpeza | 2 - conserto): ", buf, sizeof(buf));
            sscanf(buf, "%d", &novo_cod);

            if (manutencao_atualizar(conn, &m, novo_cod)) printf("Manutencao atualizada!\n");
            else printf("Nenhuma manutencao encontrada (ou dados identicos).\n");
        } else if (opcao == 4) {
            char data_hora[20];
            int cod_viveiro, cod_manutencao;

            manutencao_listar(conn);
            ler_texto("Data e hora a remover (AAAA-MM-DD HH:MM:SS): ", data_hora, sizeof(data_hora));
            ler_texto("Codigo do viveiro: ", buf, sizeof(buf));
            sscanf(buf, "%d", &cod_viveiro);
            ler_texto("Codigo da manutencao (1 - limpeza | 2 - conserto): ", buf, sizeof(buf));
            sscanf(buf, "%d", &cod_manutencao);

            if (manutencao_deletar(conn, data_hora, cod_viveiro, cod_manutencao)) printf("Manutencao removida!\n");
            else printf("Manutencao nao encontrada.\n");
        }
    }
}

void menu_alimentacao(MYSQL *conn) {
    int opcao = -1;
    char buf[32];

    while (opcao != 0) {
        printf("\n=== GERENCIAR ALIMENTACAO ===\n");
        printf("1. Cadastrar alimento\n");
        printf("2. Listar alimentos\n");
        printf("3. Atualizar alimento\n");
        printf("4. Remover alimento\n");
        printf("0. Voltar\n");
        ler_texto("Escolha: ", buf, sizeof(buf));
        sscanf(buf, "%d", &opcao);

        if (opcao == 1) {
            Alimento al;
            ler_texto("Nome do alimento: ", al.nome_alimento, sizeof(al.nome_alimento));
            ler_texto("Fornecedor: ", al.fornecedor, sizeof(al.fornecedor));
            escolher_opcao("Tipo de alimento:", tipos_alimento, 4, al.tipo_alimento);

            if (alimento_inserir(conn, &al)) printf("Alimento cadastrado!\n");
        } else if (opcao == 2) {
            alimento_listar(conn);
        } else if (opcao == 3) {
            Alimento al;
            ler_texto("Nome do alimento a atualizar: ", al.nome_alimento, sizeof(al.nome_alimento));
            ler_texto("Novo fornecedor: ", al.fornecedor, sizeof(al.fornecedor));
            escolher_opcao("Novo tipo de alimento:", tipos_alimento, 4, al.tipo_alimento);

            if (alimento_atualizar(conn, &al)) printf("Alimento atualizado!\n");
            else printf("Nenhum alimento encontrado (ou dados identicos).\n");
        } else if (opcao == 4) {
            char nome[51];
            ler_texto("Nome do alimento a remover: ", nome, sizeof(nome));
            if (alimento_deletar(conn, nome)) printf("Alimento removido!\n");
            else printf("Alimento nao encontrado.\n");
        }
    }
}


void menu_come(MYSQL *conn) {
    int opcao = -1;
    char buf[32];

    while (opcao != 0) {
        printf("\n=== GERENCIAR DIETA (COME) ===\n");
        printf("1. Cadastrar alimento na dieta\n");
        printf("2. Listar dietas\n");
        printf("3. Atualizar alimento na dieta\n");
        printf("4. Remover alimento da dieta\n");
        printf("0. Voltar\n");
        ler_texto("Escolha: ", buf, sizeof(buf));
        sscanf(buf, "%d", &opcao);

        if (opcao == 1) {
            Come cm;
            printf("\n--- Animais disponiveis ---\n");
            animal_listar(conn);
            ler_texto("ID do pet: ", cm.id_pet, sizeof(cm.id_pet));

            printf("\n--- Alimentos disponiveis ---\n");
            alimento_listar(conn);
            ler_texto("Nome do alimento: ", cm.nome_alimento, sizeof(cm.nome_alimento));

            if (come_inserir(conn, &cm)) printf("Relacionamento cadastrado!\n");
        } else if (opcao == 2) {
            come_listar(conn);
        } else if (opcao == 3) {
            Come antigo;
            char novo_alimento[51];

            come_listar(conn);
            ler_texto("ID do pet: ", antigo.id_pet, sizeof(antigo.id_pet));
            ler_texto("Nome do alimento atual: ", antigo.nome_alimento, sizeof(antigo.nome_alimento));

            printf("\n--- Alimentos disponiveis ---\n");
            alimento_listar(conn);
            ler_texto("Novo nome do alimento: ", novo_alimento, sizeof(novo_alimento));

            if (come_atualizar(conn, &antigo, novo_alimento)) printf("Dieta atualizada!\n");
            else printf("Nenhum registro encontrado (ou dados identicos).\n");
        } else if (opcao == 4) {
            char id_pet[7];
            char nome_alimento[51];

            come_listar(conn);
            ler_texto("ID do pet: ", id_pet, sizeof(id_pet));
            ler_texto("Nome do alimento a remover: ", nome_alimento, sizeof(nome_alimento));

            if (come_deletar(conn, nome_alimento, id_pet)) printf("Registro removido!\n");
            else printf("Registro nao encontrado.\n");
        }
    }
}

void menu_departamentos(MYSQL *conn) {
    int opcao = -1;
    char buf[16];

    while (opcao != 0) {
        printf("\n=== GERENCIAR DEPARTAMENTOS ===\n");
        printf("1. Cadastrar departamento\n");
        printf("2. Listar departamentos\n");
        printf("3. Atualizar departamento\n");
        printf("4. Remover departamento\n");
        printf("0. Voltar\n");
        ler_texto("Escolha: ", buf, sizeof(buf));
        sscanf(buf, "%d", &opcao);

        if (opcao == 1) {
            Departamento dep;
            ler_texto("Nome do departamento: ", dep.nome, sizeof(dep.nome));
            if (departamento_inserir(conn, &dep)) printf("Departamento #%d cadastrado!\n", dep.cod_dep);
        } else if (opcao == 2) {
            departamento_listar(conn);
        } else if (opcao == 3) {
            Departamento dep;
            ler_texto("Codigo do departamento a atualizar: ", buf, sizeof(buf));
            sscanf(buf, "%d", &dep.cod_dep);
            ler_texto("Novo nome do departamento: ", dep.nome, sizeof(dep.nome));
            if (departamento_atualizar(conn, &dep, dep.nome)) printf("Departamento atualizado!\n");
            else printf("Nenhum departamento encontrado (ou dados identicos).\n");
        } else if (opcao == 4) {
            int cod;
            ler_texto("Codigo do departamento a remover: ", buf, sizeof(buf));
            sscanf(buf, "%d", &cod);
            if (departamento_deletar(conn, cod)) printf("Departamento removido!\n");
            else printf("Departamento nao encontrado.\n");
        }
    }
}

void menu_funcionarios(MYSQL *conn) {
    int opcao = -1;
    char buf[32];

    while (opcao != 0) {
        printf("\n=== GERENCIAR FUNCIONARIOS ===\n");
        printf("1. Cadastrar funcionario\n");
        printf("2. Listar funcionarios\n");
        printf("3. Atualizar funcionario\n");
        printf("4. Remover funcionario\n");
        printf("0. Voltar\n");
        ler_texto("Escolha: ", buf, sizeof(buf));
        sscanf(buf, "%d", &opcao);

        if (opcao == 1) {
            Funcionario f;
            ler_texto("CPF (11 digitos): ", f.cpf_f, sizeof(f.cpf_f));
            ler_texto("Nome: ", f.nome, sizeof(f.nome));
            ler_texto("Cargo: ", f.cargo, sizeof(f.cargo));
            ler_texto("Data de nascimento (AAAA-MM-DD): ", f.data_nasc, sizeof(f.data_nasc));
            ler_texto("Cidade: ", f.cidade, sizeof(f.cidade));
            ler_texto("Bairro: ", f.bairro, sizeof(f.bairro));
            ler_texto("Estado (UF): ", f.estado, sizeof(f.estado));
            ler_texto("Numero/Endereco: ", f.numero_casa, sizeof(f.numero_casa));
            ler_texto("Email: ", f.email, sizeof(f.email));
            ler_texto("Data de contratacao (AAAA-MM-DD): ", f.data_contratacao, sizeof(f.data_contratacao));
            ler_texto("Salario atual: ", buf, sizeof(buf));
            sscanf(buf, "%f", &f.salario_atual);
            escolher_opcao("Sexo:", sexos, 2, f.sexo);

            printf("\n--- Departamentos disponiveis ---\n");
            departamento_listar(conn);
            ler_texto("Codigo do departamento: ", buf, sizeof(buf));
            sscanf(buf, "%d", &f.id_dep);

            if (funcionario_inserir(conn, &f)) printf("Funcionario cadastrado!\n");
        } else if (opcao == 2) {
            funcionario_listar(conn);
        } else if (opcao == 3) {
            Funcionario f;
            funcionario_listar(conn);
            ler_texto("CPF do funcionario a atualizar: ", f.cpf_f, sizeof(f.cpf_f));
            ler_texto("Novo nome: ", f.nome, sizeof(f.nome));
            ler_texto("Novo cargo: ", f.cargo, sizeof(f.cargo));
            ler_texto("Nova data de nascimento (AAAA-MM-DD): ", f.data_nasc, sizeof(f.data_nasc));
            ler_texto("Nova cidade: ", f.cidade, sizeof(f.cidade));
            ler_texto("Novo bairro: ", f.bairro, sizeof(f.bairro));
            ler_texto("Novo estado (UF): ", f.estado, sizeof(f.estado));
            ler_texto("Novo numero/endereco: ", f.numero_casa, sizeof(f.numero_casa));
            ler_texto("Novo email: ", f.email, sizeof(f.email));
            ler_texto("Nova data de contratacao (AAAA-MM-DD): ", f.data_contratacao, sizeof(f.data_contratacao));
            ler_texto("Novo salario atual: ", buf, sizeof(buf));
            sscanf(buf, "%f", &f.salario_atual);
            escolher_opcao("Novo sexo:", sexos, 2, f.sexo);

            printf("\n--- Departamentos disponiveis ---\n");
            departamento_listar(conn);
            ler_texto("Novo codigo do departamento: ", buf, sizeof(buf));
            sscanf(buf, "%d", &f.id_dep);

            if (funcionario_atualizar(conn, &f)) printf("Funcionario atualizado!\n");
            else printf("Nenhum funcionario encontrado (ou dados identicos).\n");
        } else if (opcao == 4) {
            char cpf[12];
            funcionario_listar(conn);
            ler_texto("CPF do funcionario a remover: ", cpf, sizeof(cpf));
            if (funcionario_deletar(conn, cpf)) printf("Funcionario removido!\n");
            else printf("Funcionario nao encontrado.\n");
        }
    }
}

void menu_veterinarios(MYSQL *conn) {
    int opcao = -1;
    char buf[32];

    while (opcao != 0) {
        printf("\n=== GERENCIAR VETERINARIOS ===\n");
        printf("1. Cadastrar veterinario\n");
        printf("2. Listar veterinarios\n");
        printf("3. Atualizar veterinario\n");
        printf("4. Remover veterinario\n");
        printf("0. Voltar\n");
        ler_texto("Escolha: ", buf, sizeof(buf));
        sscanf(buf, "%d", &opcao);

        if (opcao == 1) {
            Veterinario v;
            printf("\n--- Funcionarios disponiveis ---\n");
            funcionario_listar(conn);
            ler_texto("CPF do funcionario: ", v.cpf_f, sizeof(v.cpf_f));
            ler_texto("RQE: ", v.rqe, sizeof(v.rqe));
            ler_texto("Ano de formacao: ", v.ano_formacao, sizeof(v.ano_formacao));

            if (veterinario_inserir(conn, &v)) printf("Veterinario cadastrado!\n");
        } else if (opcao == 2) {
            veterinario_listar(conn);
        } else if (opcao == 3) {
            Veterinario v;
            veterinario_listar(conn);
            ler_texto("CPF do veterinario a atualizar: ", v.cpf_f, sizeof(v.cpf_f));
            ler_texto("Novo RQE: ", v.rqe, sizeof(v.rqe));
            ler_texto("Novo ano de formacao: ", buf, sizeof(buf));
            ler_texto("Ano de formacao: ", v.ano_formacao, sizeof(v.ano_formacao));

            if (veterinario_atualizar(conn, &v)) printf("Veterinario atualizado!\n");
            else printf("Nenhum veterinario encontrado (ou dados identicos).\n");
        } else if (opcao == 4) {
            char cpf[12];
            veterinario_listar(conn);
            ler_texto("CPF do veterinario a remover: ", cpf, sizeof(cpf));
            if (veterinario_deletar(conn, cpf)) printf("Veterinario removido!\n");
            else printf("Veterinario nao encontrado.\n");
        }
    }
}

void menu_atende(MYSQL *conn) {
    int opcao = -1;
    char buf[32];

    while (opcao != 0) {
        printf("\n=== GERENCIAR ATENDIMENTOS (ATENDE) ===\n");
        printf("1. Cadastrar atendimento\n");
        printf("2. Listar atendimentos\n");
        printf("3. Atualizar veterinario do atendimento\n");
        printf("4. Remover atendimento\n");
        printf("0. Voltar\n");
        ler_texto("Escolha: ", buf, sizeof(buf));
        sscanf(buf, "%d", &opcao);

        if (opcao == 1) {
            Atende at;
            printf("\n--- Animais disponiveis ---\n");
            animal_listar(conn);
            ler_texto("ID do pet: ", at.id_pet, sizeof(at.id_pet));

            printf("\n--- Veterinarios disponiveis ---\n");
            veterinario_listar(conn);
            ler_texto("CPF do veterinario: ", at.cpf_f, sizeof(at.cpf_f));

            if (atende_inserir(conn, &at)) printf("Atendimento cadastrado!\n");
        } else if (opcao == 2) {
            atende_listar(conn);
        } else if (opcao == 3) {
            Atende antigo;
            char novo_cpf[12];

            atende_listar(conn);
            ler_texto("ID do pet: ", antigo.id_pet, sizeof(antigo.id_pet));
            ler_texto("CPF do veterinario atual: ", antigo.cpf_f, sizeof(antigo.cpf_f));

            printf("\n--- Veterinarios disponiveis ---\n");
            veterinario_listar(conn);
            ler_texto("Novo CPF do veterinario: ", novo_cpf, sizeof(novo_cpf));

            if (atende_atualizar(conn, &antigo, novo_cpf)) printf("Atendimento atualizado!\n");
            else printf("Nenhum atendimento encontrado (ou dados identicos).\n");
        } else if (opcao == 4) {
            char id_pet[7];
            char cpf_f[12];

            atende_listar(conn);
            ler_texto("ID do pet: ", id_pet, sizeof(id_pet));
            ler_texto("CPF do veterinario: ", cpf_f, sizeof(cpf_f));

            if (atende_deletar(conn, id_pet, cpf_f)) printf("Atendimento removido!\n");
            else printf("Atendimento nao encontrado.\n");
        }
    }
}

void menu_faz(MYSQL *conn) {
    int opcao = -1;
    char buf[32];

    while (opcao != 0) {
        printf("\n=== GERENCIAR MANUTENCOES REALIZADAS (FAZ) ===\n");
        printf("1. Cadastrar funcionario em manutencao\n");
        printf("2. Listar manutencoes realizadas\n");
        printf("3. Atualizar funcionario da manutencao\n");
        printf("4. Remover registro\n");
        printf("0. Voltar\n");
        ler_texto("Escolha: ", buf, sizeof(buf));
        sscanf(buf, "%d", &opcao);

        if (opcao == 1) {
            Faz fz;
            printf("\n--- Funcionarios disponiveis ---\n");
            funcionario_listar(conn);
            ler_texto("CPF do funcionario: ", fz.cpf_f, sizeof(fz.cpf_f));

            printf("\n--- Manutencoes disponiveis ---\n");
            manutencao_listar(conn);
            ler_texto("Data e hora (AAAA-MM-DD HH:MM:SS): ", fz.data_hora_manutencao, sizeof(fz.data_hora_manutencao));
            ler_texto("Codigo do viveiro: ", buf, sizeof(buf));
            sscanf(buf, "%d", &fz.cod_viveiro);
            ler_texto("Codigo da manutencao (1 - limpeza | 2 - conserto): ", buf, sizeof(buf));
            sscanf(buf, "%d", &fz.cod_manutencao);

            if (faz_inserir(conn, &fz)) printf("Registro cadastrado!\n");
        } else if (opcao == 2) {
            faz_listar(conn);
        } else if (opcao == 3) {
            Faz antigo;
            char novo_cpf[12];

            faz_listar(conn);
            ler_texto("CPF do funcionario atual: ", antigo.cpf_f, sizeof(antigo.cpf_f));
            ler_texto("Data e hora (AAAA-MM-DD HH:MM:SS): ", antigo.data_hora_manutencao, sizeof(antigo.data_hora_manutencao));
            ler_texto("Codigo do viveiro: ", buf, sizeof(buf));
            sscanf(buf, "%d", &antigo.cod_viveiro);
            ler_texto("Codigo da manutencao (1 - limpeza | 2 - conserto): ", buf, sizeof(buf));
            sscanf(buf, "%d", &antigo.cod_manutencao);

            printf("\n--- Funcionarios disponiveis ---\n");
            funcionario_listar(conn);
            ler_texto("Novo CPF do funcionario: ", novo_cpf, sizeof(novo_cpf));

            if (faz_atualizar(conn, &antigo, novo_cpf)) printf("Registro atualizado!\n");
            else printf("Nenhum registro encontrado (ou dados identicos).\n");
        } else if (opcao == 4) {
            Faz fz;

            faz_listar(conn);
            ler_texto("CPF do funcionario: ", fz.cpf_f, sizeof(fz.cpf_f));
            ler_texto("Data e hora (AAAA-MM-DD HH:MM:SS): ", fz.data_hora_manutencao, sizeof(fz.data_hora_manutencao));
            ler_texto("Codigo do viveiro: ", buf, sizeof(buf));
            sscanf(buf, "%d", &fz.cod_viveiro);
            ler_texto("Codigo da manutencao (1 - limpeza | 2 - conserto): ", buf, sizeof(buf));
            sscanf(buf, "%d", &fz.cod_manutencao);

            if (faz_deletar(conn, &fz)) printf("Registro removido!\n");
            else printf("Registro nao encontrado.\n");
        }
    }
}

void menu_visitantes(MYSQL *conn) {
    int opcao = -1;
    char buf[32];

    while (opcao != 0) {
        printf("\n=== GERENCIAR VISITANTES ===\n");
        printf("1. Cadastrar visitante\n");
        printf("2. Listar visitantes\n");
        printf("3. Atualizar visitante\n");
        printf("4. Remover visitante\n");
        printf("0. Voltar\n");
        ler_texto("Escolha: ", buf, sizeof(buf));
        sscanf(buf, "%d", &opcao);

        if (opcao == 1) {
            Visitante vis;
            ler_texto("CPF (11 digitos): ", vis.cpf_v, sizeof(vis.cpf_v));
            ler_texto("Nome: ", vis.nome, sizeof(vis.nome));
            ler_texto("Data de nascimento (AAAA-MM-DD): ", vis.data_nasc, sizeof(vis.data_nasc));
            ler_texto("Estudante (1 - Sim | 0 - Nao): ", buf, sizeof(buf));
            sscanf(buf, "%d", &vis.condicao_estudante);

            if (visitante_inserir(conn, &vis)) printf("Visitante cadastrado!\n");
        } else if (opcao == 2) {
            visitante_listar(conn);
        } else if (opcao == 3) {
            Visitante vis;
            visitante_listar(conn);
            ler_texto("CPF do visitante a atualizar: ", vis.cpf_v, sizeof(vis.cpf_v));
            ler_texto("Novo nome: ", vis.nome, sizeof(vis.nome));
            ler_texto("Nova data de nascimento (AAAA-MM-DD): ", vis.data_nasc, sizeof(vis.data_nasc));
            ler_texto("Estudante (1 - Sim | 0 - Nao): ", buf, sizeof(buf));
            sscanf(buf, "%d", &vis.condicao_estudante);

            if (visitante_atualizar(conn, &vis)) printf("Visitante atualizado!\n");
            else printf("Nenhum visitante encontrado (ou dados identicos).\n");
        } else if (opcao == 4) {
            char cpf[12];
            visitante_listar(conn);
            ler_texto("CPF do visitante a remover: ", cpf, sizeof(cpf));
            if (visitante_deletar(conn, cpf)) printf("Visitante removido!\n");
            else printf("Visitante nao encontrado.\n");
        }
    }
}

void menu_ingressos(MYSQL *conn) {
    int opcao = -1;
    char buf[32];
    const char *tipos_ingresso[] = {"inteira", "meia", "gratuita"};
    const char *formas_pagamento[] = {"pix", "dinheiro", "credito", "debito"};

    while (opcao != 0) {
        printf("\n=== GERENCIAR INGRESSOS ===\n");
        printf("1. Cadastrar ingresso\n");
        printf("2. Listar ingressos\n");
        printf("3. Atualizar ingresso\n");
        printf("4. Remover ingresso\n");
        printf("0. Voltar\n");
        ler_texto("Escolha: ", buf, sizeof(buf));
        sscanf(buf, "%d", &opcao);

        if (opcao == 1) {
            Ingresso ing;
            ler_texto("Codigo do ingresso (15 caracteres, ex: ING000000000016): ", ing.cod_ingresso, sizeof(ing.cod_ingresso));
            escolher_opcao("Tipo do ingresso:", tipos_ingresso, 3, ing.tipo_ingresso);
            ler_texto("Data e hora (AAAA-MM-DD HH:MM:SS): ", ing.data_hora, sizeof(ing.data_hora));
            escolher_opcao("Forma de pagamento:", formas_pagamento, 4, ing.forma_pagamento);

            printf("\n--- Visitantes disponiveis ---\n");
            visitante_listar(conn);
            ler_texto("CPF do visitante: ", ing.cpf_v, sizeof(ing.cpf_v));

            printf("\n--- Funcionarios disponiveis ---\n");
            funcionario_listar(conn);
            ler_texto("CPF do funcionario vendedor: ", ing.cpf_f, sizeof(ing.cpf_f));

            if (ingresso_inserir(conn, &ing)) printf("Ingresso %s cadastrado!\n", ing.cod_ingresso);
        } else if (opcao == 2) {
            ingresso_listar(conn);
        } else if (opcao == 3) {
            Ingresso ing;
            ingresso_listar(conn);
            ler_texto("Codigo do ingresso a atualizar: ", ing.cod_ingresso, sizeof(ing.cod_ingresso));
            escolher_opcao("Novo tipo do ingresso:", tipos_ingresso, 3, ing.tipo_ingresso);
            ler_texto("Nova data e hora (AAAA-MM-DD HH:MM:SS): ", ing.data_hora, sizeof(ing.data_hora));
            escolher_opcao("Nova forma de pagamento:", formas_pagamento, 4, ing.forma_pagamento);

            printf("\n--- Visitantes disponiveis ---\n");
            visitante_listar(conn);
            ler_texto("Novo CPF do visitante: ", ing.cpf_v, sizeof(ing.cpf_v));

            printf("\n--- Funcionarios disponiveis ---\n");
            funcionario_listar(conn);
            ler_texto("Novo CPF do funcionario vendedor: ", ing.cpf_f, sizeof(ing.cpf_f));

            if (ingresso_atualizar(conn, &ing)) printf("Ingresso atualizado!\n");
            else printf("Nenhum ingresso encontrado (ou dados identicos).\n");
        } else if (opcao == 4) {
            char cod[16];
            ingresso_listar(conn);
            ler_texto("Codigo do ingresso a remover: ", cod, sizeof(cod));
            if (ingresso_deletar(conn, cod)) printf("Ingresso removido!\n");
            else printf("Ingresso nao encontrado.\n");
        }
    }
}

void menu_telefones(MYSQL *conn) {
    int opcao = -1;
    char buf[32];

    while (opcao != 0) {
        printf("\n=== GERENCIAR TELEFONES ===\n");
        printf("1. Cadastrar telefone\n");
        printf("2. Listar telefones\n");
        printf("3. Atualizar telefone\n");
        printf("4. Remover telefone\n");
        printf("0. Voltar\n");
        ler_texto("Escolha: ", buf, sizeof(buf));
        sscanf(buf, "%d", &opcao);

        if (opcao == 1) {
            Telefone tel;
            printf("\n--- Funcionarios disponiveis ---\n");
            funcionario_listar(conn);
            ler_texto("CPF do funcionario: ", tel.cpf_f, sizeof(tel.cpf_f));
            ler_texto("Numero do telefone: ", tel.num_telefone, sizeof(tel.num_telefone));

            if (telefone_inserir(conn, &tel)) printf("Telefone cadastrado!\n");
        } else if (opcao == 2) {
            telefone_listar(conn);
        } else if (opcao == 3) {
            Telefone antigo;
            char novo_num[16];

            telefone_listar(conn);
            ler_texto("CPF do funcionario: ", antigo.cpf_f, sizeof(antigo.cpf_f));
            ler_texto("Numero atual do telefone: ", antigo.num_telefone, sizeof(antigo.num_telefone));
            ler_texto("Novo numero do telefone: ", novo_num, sizeof(novo_num));

            if (telefone_atualizar(conn, &antigo, novo_num)) printf("Telefone atualizado!\n");
            else printf("Nenhum telefone encontrado (ou dados identicos).\n");
        } else if (opcao == 4) {
            char cpf[12], num[16];
            telefone_listar(conn);
            ler_texto("CPF do funcionario: ", cpf, sizeof(cpf));
            ler_texto("Numero do telefone a remover: ", num, sizeof(num));

            if (telefone_deletar(conn, num, cpf)) printf("Telefone removido!\n");
            else printf("Telefone nao encontrado.\n");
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
        printf("3. Gerenciar Animais\n");
        printf("4. Gerenciar Manutencoes\n");
        printf("5. Gerenciar Alimentacao\n");
        printf("6. Gerenciar Dieta (Animal COME Alimento)\n");
        printf("7. Gerenciar Departamentos\n");
        printf("8. Gerenciar Funcionarios\n");
        printf("9. Gerenciar Veterinarios\n");
        printf("10. Gerenciar Atendimento a Animais\n");
        printf("11. Gerenciar Manutencoes Realizadas\n");
        printf("12. Gerenciar Visitantes\n");
        printf("13. Gerenciar Ingressos\n");
        printf("14. Gerenciar Telefones de Funcionarios\n");
        printf("0. Sair\n");
        ler_texto("Escolha: ", buf, sizeof(buf));
        sscanf(buf, "%d", &opcao);

        if (opcao == 1) menu_especies(conn);
        else if (opcao == 2) menu_viveiros(conn);
        else if (opcao == 3) menu_animais(conn);
        else if (opcao == 4) menu_manutencoes(conn);
        else if (opcao == 5) menu_alimentacao(conn);
        else if (opcao == 6) menu_come(conn);
        else if (opcao == 7) menu_departamentos(conn);
        else if (opcao == 8) menu_funcionarios(conn);
        else if (opcao == 9) menu_veterinarios(conn);
        else if (opcao == 10) menu_atende(conn);
        else if (opcao == 11) menu_faz(conn);
        else if (opcao == 12) menu_visitantes(conn);
        else if (opcao == 13) menu_ingressos(conn);
        else if (opcao == 14) menu_telefones(conn);
    }

    db_desconectar(conn);
    return 0;
}