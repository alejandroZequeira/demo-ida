/**
 * @Author: Hugo German Reyes Anastacio
 * @Date: 170229
 * @email: hreyes@tamps.cinvestav.mx 
 * */

#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h> 
#include <sys/stat.h>


	/** Declaracion de las funciones **/
	long obtenerTamanioArchivo (char * pathArchivo);
	char * leerArchivo(char * pathArchivo);
	void escribirArchivo(
		char * contenidoBuffer, long tamanioEntradaMain, 
		char * pathArchivo 
	);

   unsigned int                   orden;
   unsigned int                expFuncion[255];
   unsigned int                logFuncion[255];
   unsigned int                 a[3][3];
   unsigned int                 g[3][3];
   unsigned int                    d[3];
   const int PRIMITIVO             =369;
 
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
		fread(bufferArchivoEntrada,1,tamanioEntrada,
		punteroArchivoEntrada);
		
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

//@ division por medio de logaritmos
//  -----------------------------------------------------------------------
unsigned int division(unsigned int a, unsigned int b)
{  if (b==0)
      return(orden+1);
   else
   if (a==0)
      return(0);
   else
   return(expFuncion[(logFuncion[a]+orden-logFuncion[b])%orden]);
}


//@ invierte una matriz cuadrada de 3x3
//  -----------------------------------------------------------------------
void invierteM()
{
   int i,j;
   unsigned int d;

   d=0;
   for (j=0; j<3; j++)
      d=suma(d,mult(a[0][j],
                    suma(mult(a[1][(j+1)%3],a[2][(j+2)%3]),
                         mult(a[1][(j+2)%3],a[2][(j+1)%3]))));

//   cout << "d = " << d << endl;

   for (i=0; i<3; i++)
      for (j=0; j<3; j++)
         g[j][i]=division(suma(mult(a[(i+1)%3][(j+1)%3],a[(i+2)%3][(j+2)%3]),
                               mult(a[(i+1)%3][(j+2)%3],a[(i+2)%3][(j+1)%3])),
                          d);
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
   for (i=0; i<orden; i++)
   {  leng2 = grado(rx);
      dg    = 1;

      dg = (leng2-leng1>=0)?     dg<<(leng2-1): 0;
      ngx= (leng2-leng1>=0)? gx<<(leng2-leng1): 0;

      while (ngx >= gx)
      {  if (dg==(rx&dg))       // si "toca" a 1
            rx=rx^ngx;
         dg=(dg>>1);
         ngx=(ngx>>1);
      };

      expFuncion[i]=rx;
//      cout << "expFuncion[" <<i << "]=" << rx<< ",\n";
      logFuncion[rx]=i;
      rx=rx<<1;
   };
}

//@ reconstruye el archivo original a partir de sus pedazos
//------------------------------------------------------------------
void recupera(char *file0, char *file1, char *file2, char *file3)
{
	struct timeval inicioEntrada, finEntrada;
	struct timeval inicioProceso, finProceso;
	struct timeval inicioSalida, finSalida;
	
	gettimeofday(&inicioProceso, NULL);
	generaGF();
	int acumuladorEntrada, acumuladorSalida, acumuladorProceso, 
		acumuladorTr;
	acumuladorEntrada = 0;
	acumuladorProceso = 0;
	acumuladorSalida = 0;
	acumuladorTr = 0;
	
	
	
	char c, b[3], c3[12]={0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
	int i, j, r, primera;
	unsigned int t, *aux[3];

	
	int contadorArchivo1 = 0;
	int contadorArchivo2 = 0;
	int contadorArchivo3 = 0;
	int contadorSalida = 0;
	long sizeFiles = 0;
	long tamanioFinal = 0;
	int bytesAgregados = 15;
	int residuoDelOriginal = 0;
	int bytesSobrantes = 0;
	
	gettimeofday(&inicioEntrada, NULL);
	char *contenido1, *contenido2, *contenido3, *salidaFinal;
	sizeFiles = obtenerTamanioArchivo(file0);
	//Se reserva el espacio en memoria para los tres chunks
	contenido1 = (char*) malloc(sizeof(char)*sizeFiles);
	contenido2 = (char*) malloc(sizeof(char)*sizeFiles);
	contenido3 = (char*) malloc(sizeof(char)*sizeFiles);
	
	//Se lee el contenido de los tres chunks
	contenido1 = leerArchivo(file0);
	contenido2 = leerArchivo(file1);
	contenido3 = leerArchivo(file2);
	gettimeofday(&finEntrada, NULL);
	acumuladorEntrada += ( ( finEntrada.tv_usec - inicioEntrada.tv_usec ) + ( ( finEntrada.tv_sec - inicioEntrada.tv_sec ) * 1000000.0f) );
	
	
	//Se obtiene el residuo del archivo
	residuoDelOriginal = contenido1[0];
	bytesSobrantes = bytesAgregados - residuoDelOriginal;
	tamanioFinal = sizeFiles * 3 - bytesSobrantes;
	
	
	salidaFinal = (char*) malloc(sizeof(char)*(tamanioFinal));
	
	
	
	
   for (i=0; i<3; i++){
      switch (i)
      {  case 0:  
			r = contenido1[contadorArchivo1];
			contadorArchivo1++;
            for (j=0; j<3; j++) {
				a[i][j] = contenido1[contadorArchivo1];
				contadorArchivo1++;
			}
            break;
         case 1:  
			r = contenido2[contadorArchivo2];
			contadorArchivo2++;
            for (j=0; j<3; j++) {
				a[i][j] = contenido2[contadorArchivo2];
				contadorArchivo2++;
			}
            break;
         case 2:  
			r = contenido3[contadorArchivo3];
			contadorArchivo3++;
            for (j=0; j<3; j++) {
				a[i][j] = contenido3[contadorArchivo3];
				contadorArchivo3++;
			}
            break;
      };
	}

	invierteM();
	primera=1;
	for (j=0; j<3; j++) {
		aux[j] = (unsigned int *) &c3[4*j];
	}

	do {  
	   for (j=0; j<3; j++) {
			 switch (j) {  
				case 0:  
					c = contenido1[contadorArchivo1];
					contadorArchivo1++;
					if (contenido1 != '\0') {  
						c3[4*j]=c;
						d[j]=(*aux[j]);
					};
					break;
				case 1:  
					c = contenido2[contadorArchivo2];
					contadorArchivo2++;
					if (contenido2 != '\0') {  
						c3[4*j]=c;
						d[j]=(*aux[j]);
					};
					break;
				case 2:  
					c = contenido3[contadorArchivo3];
					contadorArchivo3++;
					if (contenido3 != '\0') {  
						c3[4*j]=c;
						d[j]=(*aux[j]);
					};
					break;
			 };
		}

		if ((contenido1 != '\0')&&(!primera)) {  
			for (i=r; i<3; i++) {
				salidaFinal[contadorSalida] = b[i];
				contadorSalida++;
			}
		}

		if (contenido1 != '\0')
		{  
			for (i=0; i<3; i++) {  
				t=0;
				for (j=0; j<3; j++)
					t=suma(t, mult(g[i][j], d[j]));
					b[i]=t;
			}

			for (i=0; i<r; i++) {
				salidaFinal[contadorSalida] = b[i];
				contadorSalida++;
			}
      }

		if ((contenido1 == '\0')&&(r==0)){
			for (i=r; i<3; i++){          
				salidaFinal[contadorSalida] = b[i];
				contadorSalida++;
			}
		}
		primera=0;
	}
	while (contadorArchivo1 < sizeFiles);
	
	gettimeofday(&inicioEntrada,NULL);
		free(contenido1);
		free(contenido2);
		free(contenido3);
	gettimeofday(&finEntrada,NULL);
	acumuladorEntrada += ( ( finEntrada.tv_usec - inicioEntrada.tv_usec ) + ( ( finEntrada.tv_sec - inicioEntrada.tv_sec ) * 1000000.0f) );
	
	gettimeofday(&inicioSalida,NULL);
		escribirArchivo(salidaFinal, tamanioFinal, file3);
		free(salidaFinal);
	gettimeofday(&finSalida,NULL);
	acumuladorSalida += ( ( finSalida.tv_usec - inicioSalida.tv_usec ) + ( ( finSalida.tv_sec - inicioSalida.tv_sec ) *  1000000.0f) );
	
	
	gettimeofday(&finProceso, NULL);
	acumuladorProceso += ( ( finProceso.tv_usec - inicioProceso.tv_usec ) + ( ( finProceso.tv_sec - inicioProceso.tv_sec ) *  1000000.0f) );
	//printf("%i\t%i\t%i\n",acumuladorEntrada, acumuladorProceso, acumuladorSalida);
}


//@
//------------------------------------------------------------------
int main(int argc, char **argv)
{
	struct timeval t, t2;
	int tiempo = 0;
	gettimeofday(&t, NULL);
	
	if (argc!=5)
	{  
		printf("Parámetros incompletos\n");
		printf("Ejemplo correcto:\n");
		printf("./recupera nombrechunk1 nombrechunk2 nombrechunk3 ");
		printf("nombreArchivo.extension\n");
	}

	//Se pasan los nombres de los archivos de entradas y el de salida
	recupera(argv[1], argv[2], argv[3], argv[4]);
	
	gettimeofday(&t2, NULL);
	//Se obtiene el tiempo de respuesta
	tiempo = ((t2.tv_usec - t.tv_usec)  + ((t2.tv_sec - t.tv_sec) * 1000000.0f));

	printf("Tiempo de respuesta: %i\n", tiempo/1000);
	return 0;
}

