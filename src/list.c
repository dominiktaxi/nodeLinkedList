#include "list.h"
#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <stdio.h>
/*
	createListNode() finns för att göra koden lättare
	att skriva. det är en så kallad hjälpfunktion.

	den är _inte_ med i interfacet, och är därmed static.

	vad den ska göra:
	allokera minne för en ny nod
	undersök om allokering lyckas
		returnera NULL ifall mislyckas
	initiera noden
	returnera noden */

static struct node* createListNode(Data d) {
	List* n = malloc(sizeof(List));
	if(n != NULL)
	{
		n->d = d;
		n->rest = NULL;
	}
	else
	{
		return NULL;
	}
	// Denna funktion ska göra EN sak bra: allokera minne för en ny nod, check for NULL, och initiera 'd' och 'rest'.
	return n; //endast här för kompilering
}


//----

List* createEmptyList(void) {
	return NULL; //är korrekt, ändra inte
}

int isEmpty(List* l) {
	return l == NULL;
}

int addFirst(List** l, Data d) {
	List* new = malloc(sizeof(List));
	if(new == NULL)
	{
		return 0;
	}
	new->d = d;
	new->rest = *l;
	*l = new;
	return 1; //endast här för kompilering
}

int addLast(List** l, Data d) {
	if(*l == NULL)
	{
		addFirst(l, d);
		return 1;
	}
	List* temp = *l;
	
	List* new = malloc(sizeof(List));

	if(new == NULL) return 0;

	new->d = d;
	new->rest = NULL;
	while(1)
	{
		if(temp->rest == NULL)
		{
			temp->rest = new;
			break;
		}
		temp = temp->rest;
	}
	// Utan en tail pointer måste vi iterera till slutet av listan för att lägga till en nod sist.
	// Du kan låta din ADT lagra pekare till både första (head) och sista noden (tail) för att undvika detta.
	return 1; //endast här för kompilering
}

void removeFirst(List** l) {
	assert(!isEmpty(*l));
	List* temp = *l;
	*l = (*l)->rest;
	free(temp);
}

void removeLast(List** l) {
	assert(!isEmpty(*l));
	if((*l)->rest == NULL)
	{
		removeFirst(l);
		return;
	}
	List* temp = *l;
	while(1)
	{
		if(temp->rest->rest == NULL)
		{
			free(temp->rest);
			temp->rest = NULL;
			break;
			return;
		}
		temp = temp->rest;
	}
}

int removeElement(List** l, Data d) {
	assert(!isEmpty(*l));
	List* temp = *l;

	if((*l)->d == d)
	{
		*l = (*l)->rest;
		free(temp);
		temp = *l;
		printf("dude\n");
	}

	while(temp != NULL && temp->rest != NULL)
	{
		printf("dude2\n");
		if(temp->rest->d == d)
		{
			List* temp2 = NULL;
			
			temp2 = temp->rest->rest;

			free(temp->rest);
			temp->rest = temp2;
		}
		else
		{
			temp = temp->rest;
		}
	}
	
	return 0;
}

int isInList(List* l, Data d) {
	if(l == NULL)
	{
		return 0;
	}
	else if(l->d == d)
	{
		return 1;
	}
	else
	{
		List* temp = l;
		while(temp != NULL)
		{
			if(temp->d == d)
			{
				return 1;
			}
			temp = temp->rest;
		}
	}
	return 0;
}

int lengthOfList(List* l) {
	return 0; //endast här för kompilering
}

void clearList(List** l) {
	List* temp = *l;
	while(temp != NULL)
	{
		temp = (*l)->rest;
		removeFirst(l);
		*l = temp;
	}
	// Enklast och säkrast att köra removeFirst i en loop tills listan är tom.
	//postcondition: listan är tom (testa med assert)
}

void printList(List* l, FILE* stream) {
	if(l == NULL)
	{
		fprintf(stream, "[]\n");
	}
	else
	{
		List* traverse = l;
		while(traverse != NULL)
		{
			fprintf(stream, "%d\n", traverse->d);
			traverse = traverse->rest;
		}
	}
	// Tom lista ska skriva ut: []
	// Icke-tom lista ska skriva ut: [data1, data2, data3]
}

Data getFirstElement(List* l) {
	//precondition: listan är inte tom (testa med assert)
	return 0; //endast här för kompilering
}

Data getLastElement(List* l) {
	//precondition: listan är inte tom (testa med assert)
	return 0; //endast här för kompilering
}