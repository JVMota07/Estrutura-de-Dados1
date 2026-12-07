#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct{
	
	int hospedes;
	int numero;
	char ar;
	float diaria;
	int disponivel;
	
}Quarto;

int menu(){
	
	int opc;
	
	printf("1- Cadastrar Quarto:\n");
	printf("2- Listar Quarto:\n");
	printf("3- Reservar Quarto:\n");
	scanf(" %d",&opc);
	
	return opc;
	
}

Quarto cadastrarQuarto(){
	
	Quarto novo;
	
	printf("Informe o numero do quarto\n");
	scanf(" %d",&novo.numero);
	
	printf("Informe a quantidade de hospedes\n");
	scanf(" %d",&novo.hospedes);
	
	printf("Informe se o quarto possui ar-condicionado\n");
	scanf(" %c",&novo.ar);
	
	printf("Informe o valor da diaria do quarto\n");
	scanf(" %f",&novo.diaria);
	
	novo.disponivel = 1;
	
	return novo;
	
}

void listarQuarto(Quarto* quartos,int contQuartos){
	
	printf("Num\tQtde.Hospede\tar\tdiaria\tdisponivel\t");
	
	for(int i=0;i<contQuartos;i++){
		
		printf("%d\t%d\t%c\t%.2f\t%d\t",quartos[i].numero
		,quartos[i].hospedes
		,quartos[i].ar
		,quartos[i].diaria
		,quartos[i].disponivel);
	}
	
}

int buscarQuarto (Quarto* quartos,int contQuartos){
	
	int qhospede;
	char condicionado;
	
	printf("Informe a quantidade de hospedes do quarto que deseja:\n");
	scanf(" %d",&qhospede);
	
	printf("Informe se o quarto que deseja possui ar-condicionado:[s/n]\n");
	scanf(" %c",&condicionado);
	
	for(int i=0;i<contQuartos;i++){
		if(quartos[i].hospedes >= qhospede && quartos[i].ar == condicionado && quartos[i].disponivel){
			
			printf("[%d]\t%d\tQ%d\t%c\t%.2f\t%d\t",i,quartos[i].numero
			,quartos[i].hospedes
			,quartos[i].ar
			,quartos[i].diaria
			,quartos[i].disponivel);
			
		}
		
	}
	int escolhido;
	
	printf("Qual quarto você deseja:\n");
	scanf(" %d",&escolhido);
	
	return escolhido;
	
}

void reservarQuarto(Quarto* quartos,int contQuartos){
	
	int vDiarias;
	char confirmar;
	int desejado = buscarQuarto(quartos,contQuartos);
	
	printf("Informe quantas diarias você deseja:\n");
	scanf(" %d",&vDiarias);
	
	float total = vDiarias * quartos[desejado].diaria;
	
	printf("O valor total é de: %f",total);
	printf("Você deseja confrimar a reserva?[s/n]\n");
	scanf(" %c",&confirmar);
		if(confirmar == 's'){
			printf("RESERVA CONFIRMADA!\n");
			quartos[desejado].disponivel = 0;
		}
	
}



int main(){
	
	Quarto quartos[1000];
	int contQuartos = 0;
	
	do{
		switch(menu()){
				
			case 1:quartos[contQuartos++] = cadastrarQuarto();
					break;
					
			case 2:listarQuarto(quartos,contQuartos);
					break;
			
			case 3:reservarQuarto(quartos,contQuartos);
					break;
			
			default: return 0;
		}
		
	}while(1);
return 0;
}

