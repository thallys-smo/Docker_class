/*
 * 			servidorMultiTCP.c
 *
 * Este programa foi desenvolvido para simular uma aplicacao servidora
 * multithread
 *
 * Funcao:     Receber e retornar streams compostos de caracteres de
 *             multiplas conexoes de clientes
 * Plataforma: Linux (Unix) ou Windows com CygWin
 * Compilar:   gcc -Wall -lpthread servidorMultiTCP.c -o servidorMultiTCP
 * Uso:        ./servidorMultiTCP [porta_do_servidor]
 *
 * Autor:      Jose Martins Junior
 *
 */

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <netdb.h>

#include <pthread.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define QUEUE_LENGTH 5      //Tamanho maximo da fila de conexoes de clientes
#define MAX_FLOW_SIZE 1000  //Tamanho maximo do buffer de caracteres
#define true 1

pthread_mutex_t mut1, mut2;  //Mutexes globais para uso das threads
int threadId;          //Id das threads - variavel global - condicao de disputa

void *servThread(int *connId) { //Inicio da funcao que cada thread executarah
	int Id, sentBytes, recvBytes;
	char buf[MAX_FLOW_SIZE];
	pthread_mutex_lock(&mut1);   //Inicio de uma regiao critica
	Id = ++threadId;
	pthread_mutex_unlock(&mut1); //Final de uma regiao critica
	printf("Thread %d - abrindo conexao\n", Id);
	do {

/*
 *******************************************************************************
               Recebendo as mensagens do cliente
 *******************************************************************************
 */
		memset(buf,0,sizeof(buf));
		recvBytes = recv((int)connId, buf, MAX_FLOW_SIZE, 0);
		if (recvBytes <= 0) {
			if (recvBytes < 0)
				printf("Thread %d - A conexao foi perdida\n", Id);
			else
				printf("Thread %d - Encerrando a conexao do cliente\n", Id);
		}
/*----------------------------------------------------------------------------*/

		else {

/*
 *******************************************************************************
               Enviando as mensagens para o cliente
 *******************************************************************************
 */
			pthread_mutex_lock(&mut2);   //Inicio de uma regiao critica
			sentBytes = send((int)connId, buf, strlen(buf), 0);
			pthread_mutex_unlock(&mut2); //Final de uma regiao critica
			if (sentBytes < 0) {
				printf("Thread %d - A conexao foi perdida\n", Id);
				recvBytes=0;
			}
			else {
				printf(	"Thread %d - Mensagem enviada: [%s]\n", Id, buf);
			}
/*----------------------------------------------------------------------------*/

		}
	} while (recvBytes > 0);
	close((int)connId);
	pthread_exit(0);  //Encerramento da thread
} //Final da funcao que cada thread executarah


int main(int argc, char *argv[]){
	int sockId, bindRet, getRet, connId, serverPort;
	unsigned int servLen, cliLen;
	struct sockaddr_in server, client;

/*
 *******************************************************************************
               Abrindo um socket do tipo stream (TCP)
 *******************************************************************************
 */
	sockId = socket(AF_INET, SOCK_STREAM, 0);
	if (sockId < 0) {
		printf("Stream socket nao pode ser aberto\n");
		return(1);
	}
/*----------------------------------------------------------------------------*/

/*
 *******************************************************************************
               Setando os atributos da estrutura do socket
 *******************************************************************************
 */
	server.sin_family	= AF_INET;
	server.sin_addr.s_addr = INADDR_ANY;
	if (argc == 2) {
		serverPort	= atoi(argv[1]);
		if (serverPort <= 0) {
			printf("Porta Invalida: %s\n", argv[1]);
			close(sockId);
			return(1);
		}
		else server.sin_port	= htons(serverPort);
	}
	else server.sin_port = 0;
/*----------------------------------------------------------------------------*/

/*
 *******************************************************************************
               Fazendo o bind para o stream socket aberto
 *******************************************************************************
 */
	bindRet = bind(sockId, (struct sockaddr *)&server, sizeof(server));
	if (bindRet < 0) {
		printf("O bind para o stream socket falhou\n");
		close(sockId);
		return(1);
	}
/*----------------------------------------------------------------------------*/

/*
 *******************************************************************************
               Obtendo o nome do socket
 *******************************************************************************
 */
	servLen = sizeof(server);
	getRet	= getsockname(sockId, (struct sockaddr *)&server, &servLen);
	if (getRet < 0) {
		printf("Nao foi possivel obter o nome do socket\n");
		close(sockId);
		return(1);
	}
/*----------------------------------------------------------------------------*/

	printf("Porta do servidor: %d\n", ntohs(server.sin_port));

/*
 *******************************************************************************
               Colocando o servidor em modo listening
 *******************************************************************************
 */
	listen(sockId, QUEUE_LENGTH);
/*----------------------------------------------------------------------------*/

	do {

/*
 *******************************************************************************
               Habilitando o servidor de receber conexoes
 *******************************************************************************
 */
		cliLen = sizeof(client);
		connId = accept(sockId, (struct sockaddr *)&client, &cliLen);
		if (connId < 0)
			printf("O socket nao pode aceitar conexoes\n");
/*----------------------------------------------------------------------------*/

		else {  //Criacao de um thread para atender cada cliente
			pthread_t newThread;
			pthread_create(&newThread, 0, (void *)servThread, (void *)connId);
		}
	} while (true);
	close(sockId);
	return(0);
}

