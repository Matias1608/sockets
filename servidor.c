#include "sock-lib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h> 
#include <unistd.h>

int main ()
{
    int socket , resu;
    char buffer[BUF_SIZE];
    struct DatosDelCliente datos;
    {
        /* data */
    };
    
    
    socket = AperturaDelSocket(1608);

    resu = AceptarConexion (socket, &datos);

    if ( resu == -1)
    {
        fprintf(stderr, "Error al aceptar la conexion\n");
        exit(1);
    }

    printf("Conexion aceptada desde la direccion: %s \n", datos.direccion );

    /*tarea....*/

    while(1)
    {
        memset(buffer, 0, BUF_SIZE); /* Limpiar el buffer antes de recibir */
        /*recibir mensaje del cliente*/
        resu = recv( datos.nu_socket , buffer , BUF_SIZE -1 , 0 );
        if ( resu <= 0 )
        {
            printf("Conexion cerrada por el cliente\n");
            break;
        }
        buffer[ resu ] = 0; /*el cliente no agrega el caracter nulo al final del string, hay que agregarlo*/
        printf("Mensaje del cliente: %s\n", buffer  ); 

        /*responder al cliente*/
        memset(buffer, 0, BUF_SIZE); /* Limpiar el buffer antes de usar */
        printf("Ingrese el mensaje para el cliente: \n");
        fgets(buffer, BUF_SIZE, stdin);
        buffer[strcspn(buffer, "\n")] = 0; /* Eliminar el salto de línea */ 

        send( datos.nu_socket , buffer , strlen(buffer) , 0 );  
        if(strcmp(buffer, "exit") == 0) {
            printf("Se termino la conexion con el cliente.\n");
            break;
        }   
    }


    return 0;
}