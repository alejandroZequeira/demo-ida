#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fstream>
#include <sys/types.h>
#include <sys/time.h> 
#include <sys/stat.h>
#include <iostream>

using namespace std;
extern "C"{
   unsigned int                   orden;
   unsigned int                exp[256];
   unsigned int                log[256];
   unsigned int a[5][3]={'1', '3', '2' ,
                         '1', '1', '1' ,
                         '2', '3', '1' ,
                         '2', '2', '3' ,
                         '2', '3', '3'};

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
      return(exp[(log[a]+log[b])%orden]);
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
      }

      exp[i]=rx;
   //   cout<<"i;" << i <<endl;
    //  cout<<"rx: " <<rx <<endl;

	log[rx]=i;  // cout << "log (" << rx << ")=  " << i << "\n";
      rx=rx<<1;
   }
}

//@ es una solucion muy elegante y compacta que usa arreglos de archivos
//------------------------------------------------------------------
//void dispersa(char *file)
//{  char c1, c2;
//   unsigned int t;
//   int i, j, size;
//
//   ifstream ins(file);
//   ofstream out0("s0"), out1("s1"), out2("s2"), out3("s3"), out4("s4");
//   ofstream *out[5]={&out0, &out1, &out2, &out3, &out4};
//
//   if (!ins)
//   {  cerr << "No pude abrir el archivo de entrada\n";
//      exit(1);
//   };
//
//   if ((!out0)||(!out1)||(!out2)||(!out3)||(!out4))
//   {  cerr << "No pude abrir un archivo de salida\n";
//      exit(1);
//   };
//
//   for (i=0; i<5; i++)
//      for (j=0; j<3; j++)
//         out[i]->put(a[i][j]);
//
//   for (size =0; !ins.eof(); size++)
//   {  for (j=0; j<3; j++)
//         b[j]=' ';
//
//      for (j=0; (j<3)&&(ins.get(c1)); j++)
//         cout << "leo " << (b[j]=c1) << " ";
//      cout << endl;
//
//      for (i=0; i<5; i++)
//      {  t=0;
//         for (j=0; j<3; j++)
//            t=suma(t, mult(a[i][j],b[j]));
//         c2=t;
//         out[i]->put(c2);
//         cout << "escribo "  << c2 << " ";
//      };
//      cout << endl;
//   };
//
//   ins.close();
//   for (i=0; i<5; i++)
//      out[i]->close();
//}


//@ produce los cinco archivos de dispersion
//------------------------------------------------------------------
extern "C" void dispersa(char** argv){
	
	struct timeval inicioEntrada, finEntrada;
	struct timeval inicioProceso, finProceso;
	struct timeval inicioSalida, finSalida;
	struct timeval inicioTr, finTr;
	
	
	gettimeofday(&inicioTr, NULL);
	int acumuladorEntrada, acumuladorSalida, acumuladorProceso, acumuladorTr;
	acumuladorEntrada = 0;
	acumuladorProceso = 0;
	acumuladorSalida = 0;
	acumuladorTr = 0;
	
	gettimeofday(&inicioEntrada, NULL);
	
	FILE *in, *out0, *out1, *out2, *out3, *out4;
	char c1, c2;
	int i, j, t, size;

   if ((in=fopen(argv[1], "rb"))==NULL){
	   printf("Error al abrir el archivo fuente.\n");
		exit(1);
   }

   if ((out0=fopen(argv[2], "wb"))==NULL){
	   printf("Error al crear el disperso.\n");
      exit(1);
   }
   if ((out1=fopen(argv[3], "wb"))==NULL){
		printf("Error al crear el disperso.\n");
		exit(1);
   }
   if ((out2=fopen(argv[4], "wb"))==NULL){
	   printf("Error al crear el disperso.\n");
      exit(1);
   }
   if ((out3=fopen(argv[5], "wb"))==NULL){
	   printf("Error al crear el disperso.\n");
      exit(1);
   }
   if ((out4=fopen(argv[6], "wb"))==NULL){
	   printf("Error al crear el disperso.\n");
      exit(1);
   }
   
   
	gettimeofday(&finEntrada, NULL);
	acumuladorEntrada += ( ( finEntrada.tv_usec - inicioEntrada.tv_usec ) + ( ( finEntrada.tv_sec - inicioEntrada.tv_sec ) * 1000000.0f) );

// Los n+1 primeros bytes del archivo son: |F|mod(n), el exceso del archivo
// fuente y los n bytes del renglon de la matriz que da origen al disperso
	
gettimeofday(&inicioSalida, NULL);
gettimeofday(&inicioProceso, NULL);
	generaGF();


   for (i=0; i<5; i++)
      switch (i){
		case 0:  putc(' ', out0);
			for (j=0; j<3; j++) putc(a[i][j], out0);
            break;
		case 1:  putc(' ', out1);
            for (j=0; j<3; j++) putc(a[i][j], out1);
            break;
        case 2:  putc(' ', out2);
            for (j=0; j<3; j++) putc(a[i][j], out2);
            break;
        case 3:  putc(' ', out3);
            for (j=0; j<3; j++) putc(a[i][j], out3);
            break;
        case 4:  putc(' ', out4);
            for (j=0; j<3; j++) putc(a[i][j], out4);
            break;
      };
gettimeofday(&finSalida, NULL);	
acumuladorSalida += ( ( finSalida.tv_usec - inicioSalida.tv_usec ) + ( ( finSalida.tv_sec - inicioSalida.tv_sec ) *  1000000.0f) );

   size=0;
   while (!feof(in))
   {
      for (j=0; j<3; j++)
         b[j]=0;

      j=0;
      do
      {  
		  gettimeofday(&inicioEntrada, NULL);	
		  b[j++]=getc(in);
		  gettimeofday(&finEntrada, NULL);
		  acumuladorEntrada += ( ( finEntrada.tv_usec - inicioEntrada.tv_usec ) + ( ( finEntrada.tv_sec - inicioEntrada.tv_sec ) * 1000000.0f) );

         if (!feof(in))
         {  // b[j++]=c1;
            size++;
    
         };
		
      }
      while ((!feof(in))&&(j<3));
	
      if (j>0)
      for (i=0; i<5; i++)
      {  t=0;
         for (j=0; j<3; j++){
       
         	if (b[j] > 255 ) break;
            t=suma(t, mult(a[i][j],b[j]));
         }
         c2=t;
         
         gettimeofday(&inicioSalida, NULL);
         switch (i)
         {  case 0:  
				putc(t, out0);
                break;
            case 1:  
				putc(t, out1);
                break;
            case 2:  
				putc(t, out2);
                break;
            case 3:  
				putc(t, out3);
                break;
            case 4:  
				putc(t, out4);
                break;
         }
		gettimeofday(&finSalida, NULL);	
		acumuladorSalida += ( ( finSalida.tv_usec - inicioSalida.tv_usec ) + ( ( finSalida.tv_sec - inicioSalida.tv_sec ) *  1000000.0f) );

      }

   }
	
	gettimeofday(&finProceso, NULL);	
	acumuladorProceso += ( ( finProceso.tv_usec - inicioProceso.tv_usec ) +  ( ( finProceso.tv_sec - inicioProceso.tv_sec ) *  1000000.0f) );
	fclose(in);
	gettimeofday(&inicioSalida, NULL);

	rewind(out0);    putc(size%3, out0);   fclose(out0);
	rewind(out1);    putc(size%3, out1);   fclose(out1);
	rewind(out2);    putc(size%3, out2);   fclose(out2);
	rewind(out3);    putc(size%3, out3);   fclose(out3);
	rewind(out4);    putc(size%3, out4);   fclose(out4);
	gettimeofday(&finSalida, NULL);	
	acumuladorSalida += ( ( finSalida.tv_usec - inicioSalida.tv_usec ) + ( ( finSalida.tv_sec - inicioSalida.tv_sec ) *  1000000.0f) );
	
	gettimeofday(&finTr, NULL);
	acumuladorTr += ( ( finTr.tv_usec - inicioTr.tv_usec ) + ( ( finTr.tv_sec - inicioTr.tv_sec ) *  1000000.0f) );
	printf("Entrada %i\t Proceso%i\t Salida %i\t Tiempo resutesta %i\n", acumuladorEntrada/1000, acumuladorProceso/1000, acumuladorSalida/1000, acumuladorTr/1000);


}


//@
//------------------------------------------------------------------
int main(int argc, char **argv)
{
    dispersa(argv);

    return 0;
}
}
