#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GRUPOS 10
#define TIMES_GRUPO 4

typedef struct{
    char nome[50];
    int pontos;
    int saldo;
}Selecao;

typedef struct{
    char grupo;
    Selecao times[TIMES_GRUPO];
}Grupo;

int existeSelecao(Grupo grupos[], int qtdGrupos, char nome[]){
    for(int i=0; i<qtdGrupos; i++){
        for(int j=0; j<TIMES_GRUPO; j++){
            if(strcmp(grupos[i].times[j].nome, nome) == 0){
                return 1;
            }
        }
    }
    return 0;
}

void criarGrupo(Grupo grupos[], int *qtdGrupos){

    if(*qtdGrupos >= MAX_GRUPOS){
        printf("Limite de grupos atingido!\n");
        return;
    }

    Grupo g;

    printf("Nome do grupo: ");
    scanf(" %c", &g.grupo);

    for(int i=0; i<TIMES_GRUPO; i++){

        do{
            printf("Selecao %d: ", i+1);
            scanf(" %[^\n]", g.times[i].nome);

            if(existeSelecao(grupos,*qtdGrupos,g.times[i].nome)){
                printf("Selecao ja cadastrada!\n");
            }

        }while(existeSelecao(grupos,*qtdGrupos,g.times[i].nome));

        g.times[i].pontos = 0;
        g.times[i].saldo = 0;
    }

    grupos[*qtdGrupos] = g;
    (*qtdGrupos)++;

    printf("Grupo criado com sucesso!\n");
}

void informarResultados(Grupo grupos[], int qtdGrupos){

    char letra;
    int indice = -1;

    printf("Informe o grupo: ");
    scanf(" %c", &letra);

    for(int i=0; i<qtdGrupos; i++){
        if(grupos[i].grupo == letra){
            indice = i;
            break;
        }
    }

    if(indice == -1){
        printf("Grupo nao encontrado!\n");
        return;
    }

    Grupo *g = &grupos[indice];

    for(int i=0; i<3; i++){
        for(int j=i+1; j<4; j++){

            int gol1, gol2;

            printf("\n%s x %s\n",
                   g->times[i].nome,
                   g->times[j].nome);

            do{
                printf("Gols %s: ", g->times[i].nome);
                scanf("%d",&gol1);
            }while(gol1 < 0);

            do{
                printf("Gols %s: ", g->times[j].nome);
                scanf("%d",&gol2);
            }while(gol2 < 0);

            g->times[i].saldo += (gol1-gol2);
            g->times[j].saldo += (gol2-gol1);

            if(gol1 > gol2){
                g->times[i].pontos += 3;
            }
            else if(gol2 > gol1){
                g->times[j].pontos += 3;
            }
            else{
                g->times[i].pontos++;
                g->times[j].pontos++;
            }
        }
    }

    printf("\nResultados registrados!\n");
}

void ordenarGrupos(Grupo grupos[], int qtdGrupos){

    for(int i=0; i<qtdGrupos-1; i++){
        for(int j=i+1; j<qtdGrupos; j++){

            if(grupos[i].grupo > grupos[j].grupo){

                Grupo aux = grupos[i];
                grupos[i] = grupos[j];
                grupos[j] = aux;
            }
        }
    }
}

void ordenarPontos(Selecao times[]){

    for(int i=0; i<3; i++){
        for(int j=i+1; j<4; j++){

            if(times[j].pontos > times[i].pontos){

                Selecao aux = times[i];
                times[i] = times[j];
                times[j] = aux;
            }
        }
    }
}

void ordenarSaldo(Selecao times[]){


    for(int i=0; i<3; i++){
        for(int j=i+1; j<4; j++){

            if(times[j].pontos == times[i].pontos &&
               times[j].saldo > times[i].saldo){

                Selecao aux = times[i];
                times[i] = times[j];
                times[j] = aux;
            }
        }
    }
}

void imprimirClassificacao(Grupo grupos[], int qtdGrupos){

    ordenarGrupos(grupos,qtdGrupos);

    printf("\n===== CLASSIFICACAO GERAL =====\n");

    for(int i=0; i<qtdGrupos; i++){

        ordenarPontos(grupos[i].times);
        ordenarSaldo(grupos[i].times);

        printf("\nGRUPO %c\n", grupos[i].grupo);

        for(int j=0; j<4; j++){

            printf("%dº %s | Pontos: %d | Saldo: %d\n",
                   j+1,
                   grupos[i].times[j].nome,
                   grupos[i].times[j].pontos,
                   grupos[i].times[j].saldo);
        }
    }
}

int menu(){
	
	int opcao;
	
	printf("\n===== COPA DO MUNDO =====\n");
    printf("1 - Criar Grupo\n");
    printf("2 - Informar Resultados\n");
	printf("3 - Imprimir Classificacao\n");
    printf("0 - Sair\n");
    scanf(" %d",&opcao);
    
    return opcao;
}
int main(){

    Grupo grupos[MAX_GRUPOS];
    int qtdGrupos = 0;

    do{
        switch(menu()){

            case 1:
                criarGrupo(grupos,&qtdGrupos);
                break;

            case 2:
                informarResultados(grupos,qtdGrupos);
                break;

            case 3:
                imprimirClassificacao(grupos,qtdGrupos);
                break;

            case 0:
                printf("Encerrando...\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }

    }while(1);

    return 0;
}
