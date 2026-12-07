#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct{

	int id;
	char nome[100];
	char artista[100];
	int tempo;
	
}Musica;

int menu(){

	int opc;
	
	printf("1- Cadastrar Música\n");
	printf("2- Excluir Música\n");
	printf("3- Tocar Playlist em ordem de inserção\n");
	printf("4- Tocar Playlist por artista\n");
	printf("5- Tocar playlist aleatorio\n");
	scanf(" %d",&opc);
	
	return opc;
}

void exibirTempo(int segundos){
    int min = segundos / 60;
    int seg = segundos % 60;

    printf("%02d:%02d", min, seg);
}

Musica cadastrarMusica(int* proxId,int *tempoTotal){
	
	Musica novo;
	
	printf("Informe o nome da música:\n");
	scanf(" %[^\n]",novo.nome);
	
	printf("Informe o artista da música:\n");
	scanf(" %[^\n]",novo.artista);
	
	printf("Informe o tempo de duração da musica:\n");
	scanf(" %d",&novo.tempo);
	
	novo.id = (*proxId)++;
	*tempoTotal += novo.tempo;
	
	return novo;
}

void excluirMusica(Musica playlist[],int *cont,int *tempoTotal){
	
	int cod;
	int pos = -1;
	
	if(*cont <=0){
		printf("Não existe música cadastrada!\n");
		return;
	}
	
	printf("Informe o id da musica que deseja excluir:\n");
	scanf(" %d",&cod);
	
	for(int i=0;i<*cont;i++){
		if(cod == playlist[i].id){
			pos = i;
			break;
		}
	}
	
	int tempoRemovido = playlist[pos].tempo;
	
	for(int i=pos;i<*cont-1;i++){
		playlist[i] = playlist[i+1];
	}
	(*cont)--;
	*tempoTotal -= tempoRemovido;
}

void tocarInsercao(Musica playlist[],int cont,int* tempoTotal){
	
	if(cont <=0){
		printf("Não existe música cadastrada!\n");
		return;
	}
	
	for(int i=0;i<cont-1;i++){
		for(int j=0;j<cont-i-1;j++){
			if(playlist[j].id > playlist[j+1].id){
				Musica temp = playlist[j];
				playlist[j] = playlist[j+1];
				playlist[j+1] = temp;
			}
		}
	}
	
	printf("%-5s %-25s %-20s %-10s\n",
       "Id", "Titulo", "Artista", "Tempo");
	for(int i=0;i<cont;i++){
		printf("%-5d %-25s %-20s ",
               playlist[i].id,
               playlist[i].nome,
               playlist[i].artista);

        exibirTempo(playlist[i].tempo);

        printf("\n");
    }

    printf("\nTempo total: ");
    exibirTempo(*tempoTotal);
    printf("\n");
}

void tocarArtista(Musica playlist[],int cont,int *tempoTotal){
	
	if(cont <=0){
		printf("Não existe música cadastrada!\n");
		return;
	}
	
	for(int i=0;i<cont-1;i++){
		for(int j=0;j<cont-i-1;j++){
			if(strcmp(playlist[j].artista,playlist[j+1].artista) > 0){
				Musica temp = playlist[j];
				playlist[j] = playlist[j+1];
				playlist[j+1] = temp;
			}
		}
	}
	
	printf("%-5s %-25s %-20s %-10s\n",
       "Id", "Titulo", "Artista", "Tempo");
	for(int i=0;i<cont;i++){
		printf("%-5d %-25s %-20s ",
               playlist[i].id,
               playlist[i].nome,
               playlist[i].artista);

        exibirTempo(playlist[i].tempo);

        printf("\n");
    }

    printf("\nTempo total: ");
    exibirTempo(*tempoTotal);
    printf("\n");
}

void tocarAleatorio(Musica playlist[],int cont,int *tempoTotal){

	Musica copia[100];
	
	for(int i=0;i<cont;i++){
		copia[i] = playlist[i];
	}
	
	for(int i=cont-1;i>0;i--){
		int pos = rand() % (i + 1);
		
		Musica temp = copia[i];
		copia[i] = copia[pos];
		copia[pos] = temp;	
	}
	
	printf("%-5s %-25s %-20s %-10s\n",
       "Id", "Titulo", "Artista", "Tempo");
	for(int i=0;i<cont;i++){
        printf("%-5d %-25s %-20s ",
               copia[i].id,
               copia[i].nome,
               copia[i].artista);

        exibirTempo(copia[i].tempo);

        printf("\n");
    }

    printf("\nTempo total: ");
    exibirTempo(*tempoTotal);
    printf("\n");
}

int main(){
	
	srand(time(NULL));
	Musica playlist[100];
	int cont = 0;
	int proxId = 1;
	int tempoTotal = 0;
	
	
	do{
		
		switch(menu()){
			
			case 1:playlist[cont] = cadastrarMusica(&proxId,&tempoTotal);
					cont++;
					break;
					
			case 2:excluirMusica(playlist,&cont,&tempoTotal);
					break;
					
			case 3:tocarInsercao(playlist,cont,&tempoTotal);
					break;
					
			case 4:tocarArtista(playlist,cont,&tempoTotal);
					break;
					
			case 5:tocarAleatorio(playlist,cont,&tempoTotal);
					break;
		}
	}while(1);
return 0;
}

