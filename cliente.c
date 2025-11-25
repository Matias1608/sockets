#include "sock-lib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>


/*cantidad maxima de bytes que puede almacenar buf*/

int main ()
{
    int cl_socket;
    char buf[BUF_SIZE];
    int bytesnum;

    //conectar

    cl_socket = ConectarAlServidor("localhost", 1608);
    
   while (1) {
    //enviar mensaje al servidor
    memset(buf, 0, BUF_SIZE); // Limpiar el buffer antes de usar
    printf("Ingrese el mensaje para el servidor: \n");
    fgets(buf, BUF_SIZE, stdin);
    buf[strcspn(buf, "\n")] = 0; // Eliminar el salto de línea
    if(strcmp(buf, "exit") == 0) {
        printf("Conexion terminada.\n");
        break;
    }
    send(cl_socket, buf, strlen(buf), 0);   
    //recibir respuesta del servidor
    memset(buf, 0, BUF_SIZE); // Limpiar el buffer antes de recibir
    bytesnum = recv(cl_socket, buf, BUF_SIZE - 1, 0);
    if (bytesnum <= 0) {
        printf("Conexion cerrada por el servidor.\n");
        break;
    }
    buf[bytesnum] = 0; // Asegurar que el buffer esté terminado en nulo
    printf("Mensaje del servidor: %s\n", buf);
    
   }


    close(cl_socket);

}