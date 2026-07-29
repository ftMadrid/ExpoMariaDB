#include <iostream>
#include <windows.h>
#include <sqlext.h>
#include <sqltypes.h>
#include <sql.h>

using namespace std;

int main() {
    SQLHENV env;
    SQLHDBC dbc;
    SQLHSTMT stmt;
    SQLRETURN ret;

    SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &env);
    SQLSetEnvAttr(env, SQL_ATTR_ODBC_VERSION, (void*)SQL_OV_ODBC3, 0);
    SQLAllocHandle(SQL_HANDLE_DBC, env, &dbc);

    cout << "Conectando al ODBC Manager" << endl;

    ret = SQLConnect(dbc, (SQLCHAR*)"Expo", SQL_NTS,
                          (SQLCHAR*)"root", SQL_NTS,
                          (SQLCHAR*)"12345", SQL_NTS);

    if (SQL_SUCCEEDED(ret)) {
        cout << "Conexion exitosa a MariaDB!\n" << endl;
        
        SQLAllocHandle(SQL_HANDLE_STMT, dbc, &stmt);
        
        SQLCHAR* query = (SQLCHAR*)"SELECT nombre FROM db_expo.alumnos;";
        ret = SQLExecDirect(stmt, query, SQL_NTS);
        
        if (SQL_SUCCEEDED(ret)) {
            SQLCHAR nombreDato[50];
            
            cout << "--- LISTA DE ALUMNOS ---" << endl;

            while (SQLFetch(stmt) == SQL_SUCCESS) {
                SQLGetData(stmt, 1, SQL_C_CHAR, nombreDato, sizeof(nombreDato), NULL);
                cout << "| Alumno: " << nombreDato << endl;
            }
        } else {
            cout << "| Error al ejecutar la consulta." << endl;
        }

        SQLFreeHandle(SQL_HANDLE_STMT, stmt);
        SQLDisconnect(dbc);
        cout << "\n| Conexion cerrada correctamente." << endl;
        
    } else {
        cout << "| Error: No se pudo conectar al DSN." << endl;
    }

    SQLFreeHandle(SQL_HANDLE_DBC, dbc);
    SQLFreeHandle(SQL_HANDLE_ENV, env);
    
    system("pause");

    return 0;
}
