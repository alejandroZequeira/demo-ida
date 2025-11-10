/**
 * Archivo que contiene las funciones que permiten la lectura de datos
 * y pasarlos a memoria y viceversa,
 **/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "Estructuras/Archivo.h"


/** Declaracion de las funciones **/
long obtenerTamanioArchivo ( char * pathArchivo );
char *leerArchivo ( char *pathArchivo );
struct Archivo leerSegmentoArchivo ( char *pathArchivo, int numeroSegmento, 
							int segmentoDeseado );
void escribirArchivo( char *contenidoBuffer, long tamanioEntradaMain, 
					  char *pathArchivo );
int existeArchivo ( char *name );

/**
 * Obtiene el tamaño del archivo indicado en la ruta
 * @param string pathArchivo, contiene la ruta del archivo en el sisstema de 
 * archivos local
 * @return long st_size que contiene el tamaño en bytes del archivo si 
 * se leyo correctamente, 0 de lo contrario
 **/
long obtenerTamanioArchivo ( char *pathArchivo ) {
	struct stat buffer;   
	if (stat (pathArchivo, &buffer) == 0){
		return buffer.st_size;
	} else {
		return 0;
	}
}

/**
 * Devuelve el puntero a memoria del contenido del archivo leido a 
 * traves de la ruta ingresada
 * @param pathArchivo, contiene la ruta del archivo en el sistema de
 * archivos local
 * @return pointer bufferArchivoEntrada es el puntero a memoria del ar-
 * chivo leido.
 **/
char * leerArchivo(char * pathArchivo){
	FILE * punteroArchivoEntrada;
	char * bufferArchivoEntrada;
	long tamanioEntrada;
	
	//Abriendo el archivo en forma de bytes 
	if((punteroArchivoEntrada = fopen(pathArchivo, "rb")) !=0 ){
		
		//Se obtiene el tamanio del archivo
		tamanioEntrada = obtenerTamanioArchivo(pathArchivo);			
		//Se reserva el espacio en la memoria para almacenar el archivo
		bufferArchivoEntrada = (char*) malloc 
		(sizeof(char)*tamanioEntrada);
		
		if(bufferArchivoEntrada==NULL){
			printf("Error al reservar la memoria");
		}
		
		//Se copia el contenido del archivo al buffer
		fread(bufferArchivoEntrada,1,tamanioEntrada,
		punteroArchivoEntrada);
		
		fclose(punteroArchivoEntrada);
		
		return bufferArchivoEntrada;
	} else {
		return NULL;
	}
}


/**
 * Devuelve el puntero a memoria del contenido del segmento del 
 * archivo leido a traves de la ruta ingresada
 * @param pathArchivo, contiene la ruta del archivo en el sistema de
 * archivos local
 * @param numeroSegmentos cantidad de segmentos en las que se dividira
 * el archivo
 * @param segmentoDeseado es el segmento que se desea obtener de los
 * posibles segmentos por crear. segmentoDeseado > 1 y 
 * segmentoDeseado < numeroSegmentos
 * @return pointer bufferArchivoEntrada es el puntero a memoria del ar-
 * chivo leido.
 **/
struct Archivo leerSegmentoArchivo( char *pathArchivo, int numeroSegmentos, 
							int segmentoDeseado ) {
	struct Archivo resultado;
	FILE * punteroArchivoEntrada;
	char * bufferArchivoEntrada;
	long tamanioEntrada, posicionInicalLectura, chunk;
	
	//Abriendo el archivo en forma de bytes 
	if((punteroArchivoEntrada = fopen(pathArchivo, "rb")) !=0 ){
		//Se obtiene el tamanio del archivo
		tamanioEntrada = obtenerTamanioArchivo(pathArchivo);		
		chunk = tamanioEntrada/numeroSegmentos + tamanioEntrada%numeroSegmentos;
				
		//Se reserva el espacio en la memoria para almacenar el archivo
		bufferArchivoEntrada = (char*) malloc(sizeof(char)*chunk);
		
		if(bufferArchivoEntrada==NULL){
			printf("Error al reservar la memoria");
		}
		
		/** 
		 * Moviendo el indice del contenido a la posicion de inicio 
		 * deseada
		*/	
		if(segmentoDeseado > 1){
			posicionInicalLectura = chunk * (segmentoDeseado - 1);
		} else {
			posicionInicalLectura = 0;
		}	
		
		fseek( punteroArchivoEntrada, posicionInicalLectura, SEEK_SET );
			
		//Se copia el contenido del archivo al buffer
		long r = fread ( bufferArchivoEntrada, 1, chunk, punteroArchivoEntrada );
		
		//
		resultado.contenido = bufferArchivoEntrada;
		resultado.tamanioBytes = r;
		
		fclose(punteroArchivoEntrada);
		
		return resultado;
	} else {
		resultado.contenido = "N/A";
		resultado.tamanioBytes = 0;
		return resultado;
	}
}

/**
 * Devuelve el puntero a memoria del contenido del segmento del 
 * archivo leido a traves de la ruta ingresada
 * @param pathArchivo, contiene la ruta del archivo en el sistema de
 * archivos local
 * @param numeroSegmentos cantidad de segmentos en las que se dividira
 * el archivo
 * @param segmentoDeseado es el segmento que se desea obtener de los
 * posibles segmentos por crear. segmentoDeseado > 1 y 
 * segmentoDeseado < numeroSegmentos
 * @return pointer bufferArchivoEntrada es el puntero a memoria del ar-
 * chivo leido.
 **/
struct Archivo segmentarContenidoArchivo( char *bufferArchivoEntrada, 
										  long tamanioEntrada,
										  int numeroSegmentos, 
										  int segmentoDeseado ) {
	struct Archivo resultado;
	long posicionInicalLectura, chunk;
	char *contenidoSegmento;
			
	chunk = tamanioEntrada/numeroSegmentos + tamanioEntrada%numeroSegmentos;
	
	/** 
	 * Moviendo el indice del contenido a la posicion de inicio 
	 * deseada
	*/	
	
	if(segmentoDeseado > 1){
		posicionInicalLectura = chunk * (segmentoDeseado - 1);
	} else {
		posicionInicalLectura = 0;
	}
			
	//Se reserva el espacio en la memoria para almacenar el archivo
	contenidoSegmento = (char*) malloc(sizeof(char)*chunk);
	
	if(contenidoSegmento==NULL){
		printf("Error al reservar la memoria");
	}
		
	//Se copia el contenido del archivo al buffer
	if(segmentoDeseado < numeroSegmentos){
		memcpy(contenidoSegmento, bufferArchivoEntrada+posicionInicalLectura, chunk);//Asignando los valoress a nuestra estructura de salida
		resultado.contenido = contenidoSegmento;
		resultado.tamanioBytes = chunk;
	} else {		
		long residuo = tamanioEntrada - chunk * (numeroSegmentos -1);
		memcpy(contenidoSegmento, bufferArchivoEntrada+posicionInicalLectura, residuo);
		resultado.contenido = contenidoSegmento;
		resultado.tamanioBytes = residuo;
	}
	
	return resultado;
	
}

/**
 * Escribe el contenido de un puntero a memoria dentro de un archivo en
 * el sistema de archivos.
 * @param char pointer contenidoBuffer, puntero a memoria de los datos 
 * que se desean escribir
 * @param long tamanioEntradaMain, es el tamanio del archivo en bytes 
 **/
void escribirArchivo(char * contenidoBuffer, long tamanioEntradaMain, 
					 char * pathArchivo ){	
	FILE * punteroArchivoSalida;	
	/**Guardando el archivo**/
	//Se abre el archivo en el que se guardaran los datos
	punteroArchivoSalida = fopen(pathArchivo, "wb");
	//Se escribe el contenido del buffer al archivo
	fwrite(contenidoBuffer,1,tamanioEntradaMain,punteroArchivoSalida);
	//Se cierra el archivo
	fclose(punteroArchivoSalida);	
	//Se libera el contenido del buffer
	//free(contenidoBuffer);
}

/**
 * Comprueba si la ruta de un archivo existe
 * @param string name: es la ruta del archivo en el sistema de archivos
 * local
 * @return boolean respuesta: true si existe, false de loc contrario
 **/
int existeArchivo (char * name) {
  struct stat buffer;   
  return (stat (name, &buffer) == 0); 
}
