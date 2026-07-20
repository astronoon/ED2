/*programa em C que Dado um grafo com salas e corredores,
determine quem chega primeiro à sala 0 (botão de emergência).
O impostor pode usar corredores e tubulações, enquanto o jogador
usa apenas os corredores. Se o jogador chegar antes ou no mesmo
tempo que o impostor, o resultado é "victory"; caso contrário, "defeat"*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

//estrutura da aresta no grafo
typedef struct {
	int destino;
	double peso;
} Aresta;

//estrutura da lista de adjacencia do grafo
typedef struct {
	Aresta* arestas;
	int num_arestas;
	int capacidade;
} Grafo;

//estrutura para dos nos do min-heap
typedef struct {
	int vertice;
	double distancia;
} NoHeap;

//estrutura do min-heap para Dijkstra
typedef struct {
	NoHeap* nos;
	int tamanho;
	int capacidade;
} Heap;

//cria heap
Heap* criar_heap(int capacidade) {
	Heap* heap = (Heap*)malloc(sizeof(Heap));
	if (!heap) {
		return NULL;
	}

	heap->nos = (NoHeap*)malloc(sizeof(NoHeap) * capacidade);
	if (!heap->nos) {
		free(heap);
		return NULL;
	}

	heap->tamanho = 0;
	heap->capacidade = capacidade;
	return heap;
}

//troca dois nos do heap
void heap_swap(NoHeap* a, NoHeap* b) {
	NoHeap temp = *a;
	*a = *b;
	*b = temp;
}

//insere um elemento na heap
void heap_push(Heap* heap, int vertice, double distancia) {
	//aumenta o vetor se necessario
	if (heap->tamanho >= heap->capacidade) {
		heap->capacidade *= 2;
		heap->nos = (NoHeap*)realloc(heap->nos, sizeof(NoHeap) * heap->capacidade);
	}

	//insere no final
	int i = heap->tamanho;
	heap->nos[i].vertice = vertice;
	heap->nos[i].distancia = distancia;
	heap->tamanho++;

	//sobe ate manter o heap
	while (i > 0) {
		int pai = (i - 1) / 2;
		if (heap->nos[i].distancia < heap->nos[pai].distancia) {
			heap_swap(&heap->nos[i], &heap->nos[pai]);
			i = pai;
		} else {
			break;
		}
	}
}

//remove o menor elemento
NoHeap heap_pop(Heap* heap) {
	//guarda a raiz
	NoHeap raiz = heap->nos[0];

	//coloca o ultimo na raiz
	heap->nos[0] = heap->nos[heap->tamanho - 1];
	heap->tamanho--;

	//desce ate manter o heap
	int i = 0;
	while (i < heap->tamanho) {
		int esquerdo = 2 * i + 1;
		int direito = 2 * i + 2;
		int menor = i;

		//verifica se o filho esquerdo eh o maior
		if (esquerdo < heap->tamanho && heap->nos[esquerdo].distancia < heap->nos[menor].distancia) {
			menor = esquerdo;
		}

		//verifica se o filho direito eh menor
		if (direito < heap->tamanho && heap->nos[direito].distancia < heap->nos[menor].distancia) {
			menor = direito;
		}

		//se o menor n eh o pai, troca e continua
		if (menor != i) {
			heap_swap(&heap->nos[i], &heap->nos[menor]);
			i = menor;
		} else {
			break;
		}
	}

	return raiz;
}

//verifica se o heap esta vazio
int heap_vazio(Heap* heap) {
	return heap->tamanho == 0;
}

//libera memoria do heap
void liberar_heap(Heap* heap) {
	if (heap) {
		if (heap->nos) {
			free(heap->nos);
		}
		free(heap);
	}
}

//adiciona uma aresta
void adicionar_aresta(Grafo* grafo, int origem, int destino, double peso) {
	//aumenta o vetor se necessario
	if (grafo[origem].num_arestas >= grafo[origem].capacidade) {
		grafo[origem].capacidade *= 2;
		grafo[origem].arestas = (Aresta*)realloc(grafo[origem].arestas,
		                        sizeof(Aresta) * grafo[origem].capacidade);
	}

	//adiciona a aresta
	grafo[origem].arestas[grafo[origem].num_arestas].destino = destino;
	grafo[origem].arestas[grafo[origem].num_arestas].peso = peso;
	grafo[origem].num_arestas++;
}

//algoritmo de dijkstra
void dijkstra(Grafo* graph, int num_vertices, int origem, double* distancias, double infinito) {
	//inicializa as distancias
	for (int i = 0; i < num_vertices; i++) {
		distancias[i] = infinito;
	}
	distancias[origem] = 0.0;

	//cria o heap
	Heap* heap = criar_heap(num_vertices);
	if (!heap) {
		return;
	}

	//insere a origem
	heap_push(heap, origem, 0.0);

	//processa enquanto houver vertices
	while (!heap_vazio(heap)) {
		//ignora caminho pior
		NoHeap atual = heap_pop(heap);
		int u = atual.vertice;
		double dist_u = atual.distancia;

		//se a distância atual é maior que a registrada, ignora
		if (dist_u > distancias[u] + 1e-9) {
			continue;
		}

		//para cada vizinho do vértice atual
		for (int i = 0; i < graph[u].num_arestas; i++) {
			int v = graph[u].arestas[i].destino;
			double peso = graph[u].arestas[i].peso;
			double nova_dist = dist_u + peso;

			//relaxa as arestas
			if (nova_dist + 1e-9 < distancias[v]) {
				distancias[v] = nova_dist;
				heap_push(heap, v, nova_dist);
			}
		}
	}

	//libera a memoria
	liberar_heap(heap);
}

//inicializa os grafos
void inicializar_grafos(Grafo* graph, int num_vertices, int capacidade_inicial) {
	for (int i = 0; i < num_vertices; i++) {
		graph[i].arestas = (Aresta*)malloc(sizeof(Aresta) * capacidade_inicial);
		graph[i].num_arestas = 0;
		graph[i].capacidade = capacidade_inicial;
	}
}

//libera memoria do grafo
void limpar_grafo(Grafo* graph, int num_vertices) {
	for (int i = 0; i < num_vertices; i++) {
		if (graph[i].arestas) {
			free(graph[i].arestas);
			graph[i].arestas = NULL;
		}
		graph[i].num_arestas = 0;
		graph[i].capacidade = 0;
	}
}

int main() {
	//variaveis da main
	int M, E, N, C;

	//le a entrada
	if (scanf("%d %d %d %d", &M, &E, &N, &C) != 4) {
		return 1;
	}

	//define um valor de infinito
	double infinito = (M - 1) * 11.0 + 100.0;

	//aloca os grafos
	Grafo* graph_jogador = (Grafo*)malloc(sizeof(Grafo) * M);
	Grafo* graph_impostor = (Grafo*)malloc(sizeof(Grafo) * M);

	//verifica a alocacao
	if (!graph_jogador || !graph_impostor) {
		if (graph_jogador) {
			free(graph_jogador);
		}
		if (graph_impostor) {
			free(graph_impostor);
		}
		return 1;
	}

	//inicializa os grafos
	int capacidade_inicial = E * 2 + 10;
	inicializar_grafos(graph_jogador, M, capacidade_inicial);
	inicializar_grafos(graph_impostor, M, capacidade_inicial);

	//le os corredores
	for (int i = 0; i < E; i++) {
		//variaveis
		int U, V;
		double D;

		//entrada
		scanf("%d %d %lf", &U, &V, &D);

		//adiciona aresta nos dois sentidos para o grafo do jogador
		adicionar_aresta(graph_jogador, U, V, D);
		adicionar_aresta(graph_jogador, V, U, D);

		//adiciona aresta nos dois sentidos para o grafo do impostor
		adicionar_aresta(graph_impostor, U, V, D);
		adicionar_aresta(graph_impostor, V, U, D);
	}

	//le as tubulacoes
	for (int i = 0; i < N; i++) {
		//variaveis
		int U, V;
		
		//entrada
		scanf("%d %d", &U, &V);
		
		//adiciona aresta nos dois sentidos para o grafo do impostor
		adicionar_aresta(graph_impostor, U, V, 1.0);
		adicionar_aresta(graph_impostor, V, U, 1.0);
	}

	//aloca os vetores de distancia
	double* dist_jogador = (double*)malloc(sizeof(double) * M);
	double* dist_impostor = (double*)malloc(sizeof(double) * M);

	//verifica a alocacao
	if (!dist_jogador || !dist_impostor) {
		if (dist_jogador) {
			free(dist_jogador);
		}
		if (dist_impostor) {
			free(dist_impostor);
		}
		limpar_grafo(graph_jogador, M);
		limpar_grafo(graph_impostor, M);
		free(graph_jogador);
		free(graph_impostor);
		return 1;
	}


	//dijkstra do jogador
	dijkstra(graph_jogador, M, 0, dist_jogador, infinito);

	//dijkstra do impostor
	dijkstra(graph_impostor, M, 0, dist_impostor, infinito);

	//responde as consultas
	for (int i = 0; i < C; i++) {
		int sala;
		scanf("%d", &sala);

		if (dist_jogador[sala] <= dist_impostor[sala] + 1e-9) {
			printf("victory\n");
		} else {
			printf("defeat\n");
		}
	}

	//libera toda a memória alocada
	limpar_grafo(graph_jogador, M);
	limpar_grafo(graph_impostor, M);
	free(graph_jogador);
	free(graph_impostor);
	free(dist_jogador);
	free(dist_impostor);

	return 0;
}