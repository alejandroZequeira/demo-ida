/**
 * @Author: Hugo German Reyes Anastacio
 * @Date: 170229
 * @email: hreyes@tamps.cinvestav.mx 
 * */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h> 
#include <sys/stat.h>

	/** Declaracion de las funciones **/
	long obtenerTamanioArchivo (char * pathArchivo);
	char * leerArchivo(char * pathArchivo);
	void escribirArchivo(
		char * contenidoBuffer, long tamanioEntradaMain, 
		char * pathArchivo 
	);
	
/** Implementacion de las funciones **/

/**
 * Obtiene el tamaño del archivo indicado en la ruta
 * @param string pathArchivo, contiene la ruta del archivo en el sisstema de 
 * archivos local
 * @return long st_size que contiene el tamaño en bytes del archivo si 
 * se leyo correctamente, 0 de lo contrario
 **/
long obtenerTamanioArchivo (char * pathArchivo) {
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
		fread(
			bufferArchivoEntrada,1,tamanioEntrada, punteroArchivoEntrada
		);
		
		//Cerrando el archivo
		fclose(punteroArchivoEntrada);
		
		return bufferArchivoEntrada;
	} else {
		return NULL;
	}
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
	//Archivo de salida	
	FILE * punteroArchivoSalida;	
	/**Guardando el archivo**/
	//Se abre el archivo en el que se guardaran los datos
	punteroArchivoSalida = fopen(pathArchivo, "wb");
	//Se escribe el contenido del buffer al archivo
	
	//Se escribe el contenido en el directorio utilizado
	fwrite(contenidoBuffer,1,tamanioEntradaMain,punteroArchivoSalida);
	
	//Se cierra el archivo
	fclose(punteroArchivoSalida);	
}

   unsigned int                   orden;
   unsigned int                expFuncion[256];
   unsigned int                logFuncion[256];
   unsigned int a[5][3]={
	   {'1', '3', '2'} ,
       {'1', '1', '1'} ,
       {'2', '3', '1'} ,
       {'2', '2', '3'} ,
       {'2', '3', '3'}
  };

   unsigned int                    b[3];
   const int PRIMITIVO             =369;


//@ recorre 'v' a la derecha y determina la ultima vez que el LSb es 1 o 0.
//  -----------------------------------------------------------------------
int grado(int v)
{  int i, j;
   unsigned int l, w;

   l = 0;
   w = 1;
   j = 8*sizeof(i);
   for (i=1; i<j; i++)
   {  l=(v&w)? i: l;
      v=(v>>1);
   };
   return l;
}

//@ suma en modulo 2 bit por bit
//  -----------------------------------------------------------------------
unsigned int suma(unsigned int a, unsigned int b)
{
//   cout << " suma " << a << "+" <<  b;
   return(a^b);
}

//@ multiplicacion por medio de logaritmos
//  -----------------------------------------------------------------------
unsigned int mult(unsigned int a, unsigned int b)
{
//   cout << " mult " << a << "x" << b;
   if ((a!=0)&&(b!=0))
      return(expFuncion[(logFuncion[a]+logFuncion[b])%orden]);
   else
      return(0);
}

//@ genera el campo finito a partir de su polinomio primitivo.
//  -----------------------------------------------------------------------
void generaGF()
{  unsigned int      dg;        // cociente parcial ("toca a 0 o 1?")
   unsigned int      rx;        // residuo
   unsigned int      gx;        // polinomio primitivo
   unsigned int     ngx;        // g(x), desplazamiento a la izq.

   int leng1        = 0;        // grado de g(x)
   int leng2        = 0;        // grado de r(x)
   int                i;

   gx=PRIMITIVO;
   leng1 = grado(gx);
   orden = 1<<(leng1-1);
   orden = orden-1;

   rx    = 1;
   for (i=0; i < orden; i++)
   {  leng2 = grado(rx);
      dg    = 1;

      dg = (leng2-leng1>=0)?     dg<<(leng2-1): 0;
      ngx= (leng2-leng1>=0)? gx<<(leng2-leng1): 0;

      while (ngx >= gx)
      {  if (dg==(rx&dg))       // si "toca" a 1
            rx=rx^ngx;
         dg=(dg>>1);
         ngx=(ngx>>1);
      }

      expFuncion[i]=rx;
   //   cout<<"i;" << i <<endl;
    //  cout<<"rx: " <<rx <<endl;

	logFuncion[rx]=i;  // cout << "logFuncion (" << rx << ")=  " << i << "\n";
      rx=rx<<1;
   }
}

//@ produce los cinco archivos de dispersion
//------------------------------------------------------------------
void dispersa(char** argv){
	
	
	struct timeval inicioEntrada, finEntrada;
	struct timeval inicioProceso, finProceso;
	struct timeval inicioSalida, finSalida;
	int milisegundos = 0;
	
	char * entrada;
	char *salida1, *salida2, *salida3, *salida4, *salida5;
	long fileSize;
	int i, j, t, residue ,chunkSize, posicionArchivo1,posicionArchivo2;
	int posicionArchivo3, posicionArchivo4, posicionArchivo5;
	int posicionEntrada;
	posicionEntrada = 0;
	posicionArchivo1 = 0;
	posicionArchivo2 = 0;
	posicionArchivo3 = 0;
	posicionArchivo4 = 0;
	posicionArchivo5 = 0;
	char original[100];
	char nombre1[100];
	char nombre2[100];
	char nombre3[100];
	char nombre4[100];
	char nombre5[100];
	
	strcpy(original,argv[1]);
	strcpy(nombre1, argv[2]);
	strcpy(nombre2, argv[3]);
	strcpy(nombre3, argv[4]);
	strcpy(nombre4, argv[5]);
	strcpy(nombre5, argv[6]);
	
	gettimeofday(&inicioEntrada, NULL);	
	fileSize = obtenerTamanioArchivo(original);
	
	chunkSize = fileSize/3 + 5;
	//printf("Tamaño: %ld bytes\n", fileSize);
	residue = fileSize%3;   
	entrada = (char*) malloc(sizeof(char)*fileSize);	
	entrada = leerArchivo(original);	
	gettimeofday(&finEntrada, NULL);	
	
	milisegundos = (
		( finEntrada.tv_usec - inicioEntrada.tv_usec ) + 
		( ( finEntrada.tv_sec - inicioEntrada.tv_sec ) * 
		1000000.0f)
	);
	
	printf("%i\t", milisegundos);
	
	gettimeofday(&inicioProceso, NULL);
	//Reservando el espacio en memoria para los 5 segmentos
	salida1 = (char*) malloc(sizeof(char)*chunkSize);
	salida2 = (char*) malloc(sizeof(char)*chunkSize);
	salida3 = (char*) malloc(sizeof(char)*chunkSize);
	salida4 = (char*) malloc(sizeof(char)*chunkSize);
	salida5 = (char*) malloc(sizeof(char)*chunkSize);


// Los n+1 primeros bytes del archivo son: |F|mod(n), el exceso del archivo
// fuente y los n bytes del renglon de la matriz que da origen al disperso
   for (i=0; i<5; i++){
      switch (i){
		case 0:  
			salida1[posicionArchivo1] = residue;
			posicionArchivo1++;		
			for (j=0; j<3; j++) {
				salida1[posicionArchivo1] = a[i][j];
				posicionArchivo1++;
			}
            break;
		case 1:  			
			salida2[posicionArchivo2] = residue;
			posicionArchivo2++;
            for (j=0; j<3; j++) {
				salida2[posicionArchivo2] = a[i][j];
				posicionArchivo2++;
			}
            break;
        case 2:  
			salida3[posicionArchivo3] = residue;
			posicionArchivo3++;
            for (j=0; j<3; j++) {
				salida3[posicionArchivo3] = a[i][j];
				posicionArchivo3++;
			}
            break;
        case 3:  
			salida4[posicionArchivo4] = residue;
			posicionArchivo4++;
            for (j=0; j<3; j++) {
				salida4[posicionArchivo4] = a[i][j];
				posicionArchivo4++;
			}
            break;
        case 4:  
			salida5[posicionArchivo5] = residue;
			posicionArchivo5++;
            for (j=0; j<3; j++) {
				salida5[posicionArchivo5] = a[i][j];
				posicionArchivo5++;
			}
            break;
      };
    }
	
	int nuevoContador = 0;
	posicionEntrada = posicionArchivo1;
	int contador = 4;
	while (contador < chunkSize)
	{
		for (j=0; j<3; j++)
			b[j]=0;
		
		j=0;
		
		do{  
			unsigned int valor = entrada[nuevoContador];
			if(valor > 255){
				b[j++] = valor - 4294967040;
			} else {				
				b[j++] = valor;
			}
			posicionEntrada++;
			nuevoContador++;

		} while ((entrada != '\0')&&(j<3) &&(posicionEntrada < (fileSize + 4)));
	
		if (j>0){
			
			for (i=0; i<5; i++){  
				t=0;
				for (j=0; j<3; j++){       
					if (b[j] > 255 ) break;
						t=suma(t, mult(a[i][j],b[j]));
				}
			
			
				switch (i) {  
					case 0:  
						salida1[posicionArchivo1] = t;
						posicionArchivo1++;
						break;
					case 1:  
						salida2[posicionArchivo2] = t;
						posicionArchivo2++;
						break;
					case 2:
						salida3[posicionArchivo3] = t;
						posicionArchivo3++;
						break;
					case 3:  
						salida4[posicionArchivo4] = t;
						posicionArchivo4++;
						break;
					case 4:  
						salida5[posicionArchivo5] = t;
						posicionArchivo5++;
					break;
				}
			}
		}
    
		contador++;
	}
    //Liberando la memoria del contenido original
	free(entrada);
	
	
	gettimeofday(&finProceso, NULL);
	milisegundos = (
		( finProceso.tv_usec - inicioProceso.tv_usec ) + 
		( ( finProceso.tv_sec - inicioProceso.tv_sec ) * 
		1000000.0f)
	);
	
	printf("%i\t", milisegundos);
	
	gettimeofday(&inicioSalida, NULL);	
	escribirArchivo(salida1, chunkSize, nombre1);
    //Liberando la memoria del chunk1
	free(salida1);
	escribirArchivo(salida2, chunkSize, nombre2);
    //Liberando la memoria del chunk2
	free(salida2);
	escribirArchivo(salida3, chunkSize, nombre3);
    //Liberando la memoria del chunk3
	free(salida3);
	escribirArchivo(salida4, chunkSize, nombre4);
    //Liberando la memoria del chunk4
	free(salida4);
	escribirArchivo(salida5, chunkSize, nombre5);
    //Liberando la memoria del chunk5
	free(salida5);
   
	gettimeofday(&finSalida, NULL);
	
	milisegundos = (
		( finSalida.tv_usec - inicioSalida.tv_usec ) + 
		( ( finSalida.tv_sec - inicioSalida.tv_sec ) * 
		1000000.0f)
	);
	
	//printf("%i\t", milisegundos);
}


//@
//------------------------------------------------------------------
int main(int argc, char **argv)
{
	
	struct timeval t, t2;
	int tiempo = 0;
	gettimeofday(&t, NULL);
    generaGF();
    if(argc < 7) {
		printf("Parámetros incompletos\n");
		printf("Ejemplo correcto:\n");
		printf("./dispersa nombreArchivo.extension nombrechunk1 ");
		printf("nombrechunk2 nombrechunk3 nombrechunk4 nombrechunk5\n");
	} else {
		dispersa(argv);
	}
	
	gettimeofday(&t2, NULL);
	
	tiempo = ((t2.tv_usec - t.tv_usec)  + ((t2.tv_sec - t.tv_sec) * 1000000.0f));
	

	//printf("%i\n", tiempo);
	
	printf("Tiempo de respuesta: %i\n", tiempo/1000);

    return 0;
}


