<img src="docs/Animiguinhos.png"/>

# ZooTeca Animiguinhos
Projeto de Banco de Dados da disciplina de Banco de Dados em 2026.2 na Universidade de Brasília.

Desenvolvido por [Danilo Alves](https://github.com/alvesribeirodan) e [Thaís Rocha](https://github.com/thaisengcomp)

1. Introdução
2. [Modelo Entidade-Relacionamento](docs/mer.md)
3. [Modelo Relacional](docs/mod_rel.md)
4. Codigos SQL

   [Banco de dados](database/01_schema.sql)
   
   [Dados](database/dados_zoo.sql)
   
   [Views, procedures e triggers](database/views_procedures_triggers.sql)
   
# Para executar o programa (considerando que já exista o SGBD logado com zoo_user e 11223344)
gcc main.c config/db.c dao/*.c -o zoo_app -lmysqlclient

./zoo_app
