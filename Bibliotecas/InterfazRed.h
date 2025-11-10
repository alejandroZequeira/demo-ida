#include <stdio.h>
#include <stdlib.h>
//#include <string.h>
#include <sys/types.h> 
#include <sys/socket.h>
#include <netinet/in.h>  

//Servidor
int obtenerSocketFileDescriptor();
int realizarEnlace(int fileDescriptor, const struct sockaddr *addr,
				   socklen_t addrlen);
void empezarEscucha(int fileDescriptor, int numberOfThreads);

int aceptarConexion(int sockfd, struct sockaddr *cliaddr,
					socklen_t *addrlen);

void cerrarSocketFileDescriptor(int fileDescriptor);

//Cliente

int conectarConServidor(int sockfd, const struct sockaddr *addr,
                   socklen_t addrlen);

int obtenerSocketFileDescriptor(){
	int resultado;
	resultado = socket(AF_INET, SOCK_STREAM, 0);
	return resultado;
}

int realizarEnlace(int fileDescriptor, const struct sockaddr *addr,
				   socklen_t addrlen){
	int resultado;
	resultado = bind(fileDescriptor, addr, addrlen);
	return resultado;
}

void empezarEscucha(int fileDescriptor, int numberOfThreads){
	listen(fileDescriptor,numberOfThreads);
}

void cerrarSocketFileDescriptor(int fileDescriptor){
	close(fileDescriptor);
}



//Cliente

int conectarConServidor(int sockfd, const struct sockaddr *addr,
                   socklen_t addrlen){
	int resultado;	   
	resultado = connect(sockfd, addr, addrlen);
	return resultado;
				   
}
