#include <stdio.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>

int open_segment( key_t keyval, int segsize );
char *attach_segment( int shmid );
int geneararIdMemoriaCompartida(int idshm, long tamanioArchivo);
void copiarContenidoASegmentoCompartido(char * segmetoCompartido, char * contenidoPorCopiar, long tamanioArchivo);	

int open_segment( key_t keyval, int segsize )
{
        int     shmid;
        
        if((shmid = shmget( keyval, segsize, IPC_CREAT | 0660 )) == -1)
        {
                return(-1);
        }
        
        return(shmid);
}

char *attach_segment( int shmid )
{
        return(shmat(shmid, 0, 0));
}



int geneararIdMemoriaCompartida(int idshm, long tamanioArchivo){
	int resultado;
	resultado = shmget(idshm, tamanioArchivo, (IPC_CREAT | 0644));
	return resultado;
}

/*char * obtenerSegmentoCompartido(int idshm){
	char * segmento;
	segmento = shmat(idshm, 0, 0);
	return segmento;
}*/

void copiarContenidoASegmentoCompartido(char * segmetoCompartido,
	char * contenidoPorCopiar, long tamanioArchivo){
	memcpy(segmetoCompartido, contenidoPorCopiar, tamanioArchivo);
}


