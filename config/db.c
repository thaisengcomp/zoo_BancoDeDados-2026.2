#include "db.h"
#include <stdio.h>
#include <stdlib.h>

#define DB_HOST "localhost"
// cria esse user no seu pc antes com esse comando:
//CREATE USER 'zoo_user'@'localhost' IDENTIFIED BY '1234';
//GRANT ALL PRIVILEGES ON zoo.* TO 'zoo_user'@'localhost';
//FLUSH PRIVILEGES;
//EXIT;
#define DB_USER "zoo_user"
#define DB_PASS "11223344"  
#define DB_NAME "zoo"
#define DB_PORT 3306

MYSQL* db_conectar(void) {
    MYSQL *conn = mysql_init(NULL);
    if (conn == NULL) {
        fprintf(stderr, "Erro ao inicializar MySQL.\n");
        return NULL;
    }

    if (mysql_real_connect(conn, DB_HOST, DB_USER, DB_PASS, DB_NAME, DB_PORT, NULL, 0) == NULL) {
        fprintf(stderr, "Erro de conexao: %s\n", mysql_error(conn));
        mysql_close(conn);
        return NULL;
    }

    return conn;
}

void db_desconectar(MYSQL *conn) {
    if (conn != NULL) {
        mysql_close(conn);
    }
}