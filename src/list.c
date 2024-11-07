#include "list.h"

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "util.h"

/********************************************************************
 * list_node_t
 ********************************************************************/

/**
 * Construit et initialise un nouveau nœud d'une liste doublement chaînée.
 * Le paramètre \p data correspond à la donnée à affecter au nouveau nœud.
 * 
 * @param[in] data
 * @return le nouveau nœud créé
 */


 //Rudy

static struct list_node_t * new_list_node(void * data) {
	struct list_node_t * node = (struct list_node_t *)malloc(sizeof(struct list_node_t));
	if(node==NULL) {
		return NULL;
	}
	node->data = data;
	node->predecessor = NULL;
	node->successor = NULL;
	return node;
}

//Thomas
void * get_list_node_data(const struct list_node_t * node) {
	if(node == NULL) {
		return NULL;
	}
	return node->data;
}

//Rudy
struct list_node_t * get_successor(const struct list_node_t* node) {
	if(node==NULL) {
		return NULL;
	}
	return node->successor;
}

//Thomas
struct list_node_t * get_predecessor(const struct list_node_t * node) {
	if(node == NULL) {
		return NULL;
	}
	return node->predecessor;
}

//Rudy
void set_list_node_data(struct list_node_t * node, void * new_data) {
	if(node==NULL) {
		return;
	}
	node->data = new_data;
}

//Thomas
void set_successor(struct list_node_t * node, struct list_node_t * new_successor) {
	if(node == NULL) {
		return;
	}
	node->successor  = new_successor;
	if(new_successor==NULL) {
		return;
	}
	new_successor->predecessor = node;
}
//Rudy
void set_predecessor(struct list_node_t * node, struct list_node_t * new_predecessor) {
	if(node==NULL) {
		return;
	}
	node->predecessor = new_predecessor;
	if(new_predecessor==NULL) {
		return;
	}
	new_predecessor->successor = node;

}
/********************************************************************
 * list_t (Double-Linked List)
 ********************************************************************/

//Rudy
struct list_t * new_list() {
	struct list_t *L= (struct list_t *)malloc(sizeof(struct list_t));
	if(L==NULL) {
		return NULL;
	}
	L->head = NULL;
	L->tail = NULL;
	L->size = 0;
	return L;
}

//Thomas
int list_is_empty(const struct list_t * L) {
	return L->head == NULL;
}

//Rudy
unsigned int get_list_size(const struct list_t * L) {
	if(L==NULL) {
		return 0;
	}
	return L->size;
}

//Rudy
struct list_node_t * get_list_head(const struct list_t * L) {
	if(L==NULL) {
		return NULL;
	}
	return L->head;
}

//Rudy
struct list_node_t * get_list_tail(const struct list_t * L) {
	if(L==NULL) {
		return NULL;
	}
	return L->tail;
}

//Rudy
void increase_list_size(struct list_t * L) {
	if(L==NULL) {
		return;
	}
	L->size ++;
}

//Thomas
void decrease_list_size(struct list_t * L) {
	if(L == NULL) {
		return;
	}
	L->size--;
}

//Thomas
void set_list_size(struct list_t * L, unsigned int new_size) {
	if(L == NULL) {
		return;
	}
	L->size = new_size;
}

//Thomas
void set_list_head(struct list_t * L, struct list_node_t * new_head) {
	if(L == NULL) {
		return;
	}
	struct list_node_t * previousHead = L->head;
	if(L->head != NULL) {
		set_successor(new_head, previousHead->successor);
	} else { //S'il n'y a pas d'élément, on ajoute un élement donc on augmente la taille et on met à jour la queue aussi
		L->tail = new_head;
		increase_list_size(L);
	}
	L->head = new_head;
	if(previousHead!=NULL)
		free(previousHead);
}

//Thomas
void set_list_tail(struct list_t * L, struct list_node_t * new_tail) {
	if(L == NULL) {
		return;
	}
	struct list_node_t * previousTail = L->tail;
	if(L->tail != NULL) {
		set_predecessor(new_tail, previousTail->predecessor);
	} else { //S'il n'y a pas d'élément, on ajoute un élement donc on augmente la taille et on met à jour la tete aussi
		L->head = new_tail;
		increase_list_size(L);
	}
	L->tail = new_tail;

	if(previousTail!=NULL)
		free(previousTail);
}

//Rudy
void delete_list(struct list_t * L, void (*freeData)(void *)) {
	if(L==NULL) {
		return;
	}
	while(L->head != NULL) {
		struct list_node_t * temp = L->head;
		L->head = L->head->successor;
		if(freeData!=NULL) {
			freeData(temp->data);
		}
		free(temp);
	}
	free(L);

}

//Thomas
void view_list(const struct list_t * L, void (*viewData)(const void *)) {
	if(L == NULL || viewData == NULL) {
		return;
	}

	if(list_is_empty(L)) {
		return;
	}

	//Cas particulier de la première itération pour ne pas mettre de <-> avant
	struct list_node_t *current = L->head;
	viewData(current->data);
	current = current->successor;

	while(current != NULL) {
		printf(" <-> ");
		viewData(current->data);
		current = current->successor;
	}

}

//Rudy
void list_insert_first(struct list_t * L, void * data) {
	if(L==NULL) {
		return;
	}
	struct list_node_t * new_node = new_list_node(data);
	if(L->head == NULL) {
		L->head = new_node;
		L->tail = new_node;
	}
	else {
		set_successor(new_node, L->head);
		L->head = new_node;
	}
	increase_list_size(L);
}

//Rudy
void list_insert_last(struct list_t * L, void * data) {
	if(L==NULL) {
		return;
	}
	struct list_node_t * new_node = new_list_node(data);
	if(L->tail == NULL) {
		L->tail = new_node;
		L->head = new_node;
	}
	else {
		set_predecessor(new_node, L->tail);
		L->tail = new_node;
	}
	increase_list_size(L);
}

//Fonction ajouté par Thomas
int list_contains(struct list_t *L, struct list_node_t *node) {

	struct list_node_t *current = L->head;
	while(current != NULL) {
		if(current == node) {
			return 1;
		}
		current = current->successor;
	}
	return 0;

}


//Rudy
void list_insert_after(struct list_t * L, void * data, struct list_node_t * node) {
	if(L==NULL) {
		return;
	}

	//Je fais ce test pour être sûr que node est dans la liste car c'est une obligation
	if(node==NULL || !(list_contains(L, node))) {
		return;
	}

	struct list_node_t * new_node = new_list_node(data);
	struct list_node_t *aux = L->head;

	int trouve=0;

	while(aux!=NULL && !trouve) {
		if(aux==node) {
			if(get_successor(aux) == NULL) {
				set_successor(aux, new_node);
				//cas où la liste ne contient qu'un noeud dans ce cas new_node devient la tail
				L->tail=new_node;
				increase_list_size(L);
				trouve=1;

			} else {
				set_predecessor(aux->successor, new_node);
				set_successor(aux, new_node);
				increase_list_size(L);
				trouve=1;
			}
		}
		aux=aux->successor;
	}
}

//Thomas
void * list_remove_first(struct list_t * L) {

	if(L == NULL) {
		return NULL;
	}

	if(list_is_empty(L)) {
		return NULL;
	}

	struct list_node_t * head = L->head; //On garde l'ancienne tête pour la free plus tard
	void * data = head->data; //On garde la donnée de l'ancienne tête pour pouvoir la return après avoir free la tête

	if(head->successor != NULL) { //Cas liste à + d'1 élément
		L->head = head->successor;
		L->head->predecessor = NULL;
	} else { //Cas liste à 1 element
		L->head = NULL;
		L->tail = NULL;
	}

	decrease_list_size(L);

	free(head);
	return data;
}

//Thomas
void * list_remove_last(struct list_t * L) {

	if(L == NULL) {
		return NULL;
	}

	if(list_is_empty(L)) {
		return NULL;
	}

	struct list_node_t * tail = L->tail; //on garde l'ancienne queue pour la free plus tard
	void *data = tail->data; //On garde la donnée de l'ancienne queue pour pouvoir la return après avoir free la queue

	if(tail->predecessor != NULL) { //Cas liste à + d'1 élément
		L->tail = tail->predecessor;
		L->tail->successor = NULL;
	} else { //cas liste à 1 élément
		L->tail = NULL;
		L->head = NULL;
	}

	decrease_list_size(L);

	free(tail);
	return data;
}

//Thomas
void * list_remove_node(struct list_t * L, struct list_node_t * node) {

	if(L == NULL) {
		return NULL;
	}

	if(node == NULL) {
		return NULL;
	}

	if(list_is_empty(L)) {
		return NULL;
	}

	/*Cette vérification est importante : node pourrait très bien exister, mais ne pas se trouver dans L, mais dans une
	autre liste chaînée L2 par exemple, auquel cas les changements sur les successeurs et prédecesseurs de node
	auraient des répercussions sur L2 et non sur L, et alors on changerait la taille de L pour rien puisque les
	changements auront en réalité été fait dans L2*/

	if(!list_contains(L,node)) {
		return NULL;
	}

	if(node->predecessor == NULL) { //Si on supprime le premier élément de la liste chaînée
		return list_remove_first(L); //Autant utiliser la fonction appropriée pour ça au lieu de la réecrire
	}

	if(node->successor == NULL) { //Même raisonnement pour le dernier élément de la liste
		return list_remove_last(L);
	}

	//On relie le prédecesseur et le successeur de node entre eux
	node->predecessor->successor = node->successor;
	node->successor->predecessor = node->predecessor;

	decrease_list_size(L);
	void* data = node->data;
	free(node);
	return data;
}

//Rudy
struct list_node_t * list_find_node(struct list_t * L, void * data) {
	//On utilise un noeud auxiliaire pour ne pas modifier la liste
	struct list_node_t *aux = get_list_head(L);
	while (aux!=NULL) {
		if(get_list_node_data(aux)==data) {
			return aux;
		}
		aux = aux->successor;
	}
	return NULL;

}

//Thomas
void list_swap_nodes_data(struct list_node_t * node1, struct list_node_t * node2) {
	if(node1==NULL || node2==NULL) {
		return;
	}
	void* tmp = node1->data;
	node1->data = node2->data;
	node2->data = tmp;
}