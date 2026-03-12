#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "map.h"

struct AdjListNode{
	int dest;
	struct AdjListNode* next;
};

typedef struct {
	int V;
	struct AdjListNode** array;
} Graph;

/*
FileLineInfo* charcount(FILE* fin) {
	FileLineInfo* info = malloc(sizeof(FileLineInfo));
	long cur = ftell(fin);
	if (fgetc(fin) != '\n') fseek(fin, cur, SEEK_SET);
	else fin++;
	int c, count = 1;

	for ( ;; ) {
		c = fgetc(fin);
		if(c == '\n' || c == EOF) break;
		count++;
	}

	fseek(fin, cur, SEEK_SET);
	info->fptr = fin;
	info->string_len = count;
	return info;
}
typedef struct {
	FILE* fptr;
	int string_len;
} FileLineInfo;
*/

struct AdjListNode* newAdjListNode(int dest) {
	struct AdjListNode* newNode = malloc(sizeof(struct AdjListNode));
	newNode->dest = dest;
	newNode->next = NULL;
	return newNode;
}

Graph* createGraph(int V) {
	Graph* graph = malloc(sizeof(Graph));
	graph->V = V;
	graph->array = calloc(V, sizeof(struct AdjListNode*));
	return graph;
}

void addEdge(Graph* graph, int src, int dest) {
	struct AdjListNode* node = newAdjListNode(dest);
	node->next = graph->array[src];
	graph->array[src] = node;
}

void printGraph(Graph* graph) {
	for (int i=0; i<graph->V; i++) {
		printf("%d: ", i);
		for (struct AdjListNode* cur = graph->array[i]; cur; cur = cur->next) {
			printf(" %d", cur->dest);
		}
		printf("\n");
	}
}

// open the .stuff/file-names.txt file
// scan and put the file names in a hashmap with incremental keys
// loop through the hashmap and scan each file for file-name pattern with regcomp() and regexec()
// at each iteration, if the pattern/file-name is found?, call addEdge() and create an edge

int print_entry(const void* key, size_t ksize, uintptr_t value, void* usr) {
	// prints the entry's key and value
	// assumes the key is a null-terminated string
    // If there is any error with printf, the iteration will abort
	return printf("Entry \"%s\": %i\n", (char*)key, (int)value);
}

void populateGraph() {
	FILE* fptr = fopen(".stuff/file-names.txt", "r");
	hashmap* m = hashmap_create();
	//FileLineInfo* info;
	char line[255];
	for (int i=0; i<2; i++) {
		fgets(line, 255, fptr);
		printf("line length:%d\n", (int)strnlen(line, 255));
		hashmap_set(m, line, strnlen(line, 255), i);
		hashmap_iterate(m, print_entry, NULL);
		printf("%s\n", line);
	}
	hashmap_iterate(m, print_entry, NULL);
	fclose(fptr);
}

int main() {
	int V = 5;
	Graph* graph = createGraph(V);

	addEdge(graph, 0, 1);
	addEdge(graph, 0, 4);
	addEdge(graph, 1, 2);
	addEdge(graph, 1, 3);
	addEdge(graph, 1, 4);
	addEdge(graph, 2, 3);
	addEdge(graph, 3, 4);

	// printf("Adjacency list representation: \n");
	// printGraph(graph);
	populateGraph();

	return 0;
}
