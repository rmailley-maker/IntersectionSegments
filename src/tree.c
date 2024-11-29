#include "tree.h"

#include <assert.h>
#include <list.h>
#include <stdio.h>
#include <stdlib.h>

#include "util.h"

/********************************************************************
 * tree_node_t
 ********************************************************************/

/**
 * Construit et initialise un nouveau nœud d'un arbre binaire de recherche.
 * Le facteur d'équilibre est initialisé à zero.
 * 
 * @param[in] key Clé du nouveau nœud.
 * @param[in] data Donnée à affecter au nouveau nœud.
 * @return le nouveau nœud créé
 */

//Rudy
static struct tree_node_t * new_tree_node(void * key, void * data) {
	struct tree_node_t * node = malloc(sizeof(struct tree_node_t));
	node->key = key;
	node->data = data;
	node->left = NULL;
	node->right = NULL;
	return node;
}

//Thomas
void * get_tree_node_key(const struct tree_node_t * node) {
	assert(node);
	return node->key;
}

//Thomas
void * get_tree_node_data(const struct tree_node_t * node) {
	assert(node);
	return node->data;
}

//Thomas
struct tree_node_t * get_left(const struct tree_node_t * node) {
	assert(node);
	return node->left;
}

//Thomas
struct tree_node_t * get_right(const struct tree_node_t * node) {
	assert(node);
	return node->right;
}

//Rudy
void set_tree_node_key(struct tree_node_t * node, void * new_key) {
	assert(node);
	node->key = new_key;
}

//Rudy
void set_tree_node_data(struct tree_node_t * node, void * new_data) {
	assert(node);
	node->data = new_data;
}

//Rudy
void set_left(struct tree_node_t * node, struct tree_node_t * new_left) {
	assert(node);
	node->left = new_left;
}

//Rudy
void set_right(struct tree_node_t * node, struct tree_node_t * new_right) {
	assert(node);
	node->right = new_right;
}

/*********************************************************************
 * tree_t
 *********************************************************************/

//Thomas
struct tree_t * new_tree() {
	// TODO
	struct tree_t* newTree = (struct tree_t*)malloc(sizeof(struct tree_t));
	if(newTree == NULL) {
		return NULL;
	}
	newTree->root = NULL;
	newTree->size = 0;
	return newTree;
}

//Rudy
int tree_is_empty(const struct tree_t * T) {
	assert(T);
	return get_root(T)==NULL && get_tree_size(T)==0;
}

//Rudy
unsigned int get_tree_size(const struct tree_t * T) {
	assert(T);
	return T->size;
}

//Thomas
struct tree_node_t * get_root(const struct tree_t * T) {
	assert(T);
	return T->root;
}

//Rudy
void increase_tree_size(struct tree_t * T) {
	assert(T);
	T->size++;
}

//Rudy
void decrease_tree_size(struct tree_t * T) {
	assert(T);
	T->size--;
}

//Thomas
void set_root(struct tree_t * T, struct tree_node_t * new_root) {
	assert(T);
	T->root = new_root;
}

/**
 * Libérer récursivement le sous-arbre raciné au nœud \p curr .
 * Dans le cas où le pointeur de fonction \p freeKey (respectivement
 * \p freeData ) n'est pas NULL, la mémoire de la clé (respectivement de la
 * donnée) du nœud actuel est aussi libérée.
 * NB : procédure récursive.
 * 
 * @param[in] curr
 * @param[in] freeKey 
 * @param[in] freeData 
 */

//Rudy
static void delete_tree_node(struct tree_node_t * curr, void (*freeKey)(void *), void (*freeData)(void *)) {
	if(curr==NULL) {
		return;
	}
	else {
		delete_tree_node(get_left(curr), freeKey, freeData);
		delete_tree_node(get_right(curr), freeKey, freeData);
		if(freeKey != NULL) {
			freeKey(get_tree_node_key(curr));
		}
		if(freeData != NULL) {
			freeData(get_tree_node_data(curr));
		}
		free(curr);
	}
}

// NB : Utiliser la procédure récursive delete_tree_node.

//Rudy
void delete_tree(struct tree_t * T, void (*freeKey)(void *), void (*freeData)(void *)) {
	assert(T);
	delete_tree_node(get_root(T), freeKey, freeData);
}

/**
 * Afficher récursivement le sous-arbre raciné au nœud \p curr en utilisant un
 * ordre infixe.
 * NB : procédure récursive.
 *
 * @param[in] curr 
 * @param[in] viewKey 
 * @param[in] viewData 
 */

//Thomas
//format : {<cléN1>;<valeurN1>} {<cléN2>;<valeurN2>}...
static void view_tree_inorder(struct tree_node_t * curr, void (*viewKey)(const void *), void (*viewData)(const void *)) {
	if(curr == NULL) {
		return;
	}
	view_tree_inorder(get_left(curr),viewKey,viewData);
	printf("{");
	viewKey(get_tree_node_key(curr));
	printf(";");
	viewData(get_tree_node_data(curr));
	printf("} ");
	view_tree_inorder(get_right(curr),viewKey,viewData);
}

// NB : Utiliser la procédure récursive view_tree_inorder.

//Thomas
void view_tree(const struct tree_t * T, void (*viewKey)(const void * key), void (*viewData)(const void * data)) {
	assert(T);
	view_tree_inorder(get_root(T),viewKey,viewData);
}

/**
 * Insérer un nouveau nœud de clé \p key et de donnée \p data au sous-arbre
 * binaire de recherche raciné au nœud \p curr .
 * Les clés sont comparées en utilisant le pointeur de fonction \p precedes .
 * Le nœud curant \p curr est en entrée/sortie et doit être mis à jour.
 * NB : fonction récursive.
 * 
 * @param[in,out] curr
 * @param[in] key 
 * @param[in] data 
 * @param[in] precedes
 */

//Thomas
static void insert_tree_node(struct tree_node_t ** curr, void * key, void * data,
							int (*precedes)(const void *, const void *)) {

	if(precedes(key,get_tree_node_key(*curr))) {
		if(get_left(*curr) == NULL) {
			set_left(*curr, new_tree_node(key,data));
		} else {
			struct tree_node_t* left = get_left(*curr);
			insert_tree_node(&left, key, data, precedes);
		}
	} else {

		if(get_right(*curr) == NULL) {
			set_right(*curr, new_tree_node(key,data));
		} else {
			struct tree_node_t* right = get_right(*curr);
			insert_tree_node(&right, key, data, precedes);
		}

	}

}

// NB : Utiliser la fonction récursive insert_tree_node.

//Thomas
void tree_insert(struct tree_t * T, void * key, void * data, int (*precedes)(const void * a, const void * b)) {
	assert(T);
	if(tree_is_empty(T)) {
		set_root(T, new_tree_node(key,data));
	} else {
		struct tree_node_t* root = get_root(T);
		insert_tree_node(&root, key, data, precedes);
	}
	increase_tree_size(T);
}

//Thomas
struct tree_node_t * tree_find_min(struct tree_node_t * curr) {
	assert(curr);
	if(get_left(curr) == NULL) {
		return curr;
	} else {
		return tree_find_min(get_left(curr));
	}
}

//Rudy
struct tree_node_t * tree_find_max(struct tree_node_t * curr) {
	assert(curr);
	if(get_right(curr)!=NULL) {
		return tree_find_max(get_right(curr));
	}
	return curr;
}

//Thomas
struct tree_node_t * tree_find_node(struct tree_node_t * curr, const void * key, int (*precedes)(const void *, const void *)) {
	if(curr == NULL) {
		return NULL;
	}

	if(precedes(key, get_tree_node_key(curr))) {
		return tree_find_node(get_left(curr), key, precedes);
	} else if(precedes(get_tree_node_key(curr), key)) {
		return tree_find_node(get_right(curr), key, precedes);
	} else {
		return curr;
	}
}

//Thomas
struct tree_node_t * tree_find_predecessor(struct tree_node_t * curr, const void * key, int (*precedes)(const void *, const void *)) {
	assert(curr);

	void* rootKey = get_tree_node_key(curr);


	/*
	 Tant que la clé actuel est plus grande que la clé entré, on va à gauche pour passer en dessous de la clé dont on cherche le prédecesseur
	 */

	if(precedes(key, rootKey)) {
		//S'il n'est pas possible d'aller davantage à gauche, alors ça veut dire qu'il n'y a pas de prédécesseur
		if(get_left(curr) == NULL) {
			return NULL;
		}

		return tree_find_predecessor(get_left(curr), key, precedes);
	}

	/*
	 Si la clé actuel est plus petite que la clé recherché, on essaye d'aller à droite pour maximiser,
	 si on ne peut pas, on a trouvé notre clé
	 */
	if(precedes(rootKey, key)) {
		if(get_right(curr) == NULL) {
			return curr;
		}

		struct tree_node_t* nextPredecessor = tree_find_predecessor(get_right(curr), key, precedes);
		/*
		 On n'est pas sûr de trouver un predecessor suivant en allant à droite, cela peut arriver notamment si le
		 predecessor se trouve à des niveaux supérieur au noeud de la clé recherché. C'est ici le cas avec pred(17) = 13
		 */
		if(nextPredecessor == NULL) {
			return curr;
		} else {
			return nextPredecessor;
		}
	}

	/*
	 SI la clé actuel est égal à la clé, comme c'est une inégalité strict qu'on recherche,
	 même chose que le cas où elle est supérieur à la clé entré
	 */
	if(get_left(curr) == NULL) {
		return NULL;
	}
	return tree_find_predecessor(get_left(curr), key, precedes);

}

//Rudy
struct tree_node_t * tree_find_successor(struct tree_node_t * curr, const void * key, int (*precedes)(const void *, const void *)) {
	assert(curr);
	if(get_left(curr)==NULL && get_right(curr)==NULL) {
		return NULL;
	}
	else {
		if(precedes(key,get_tree_node_key(curr))) {
			return tree_find_successor(get_left(curr),key,precedes);
		}
		else if(precedes(get_tree_node_key(curr),key)) {
			return tree_find_successor(get_right(curr),key,precedes);
		}
		else {
			/**
			 * Si la clé du noeud n'est ni inférieur ni supérieur à
			 * la clé de la racine, cela signifie que la clé du noeud est
			 * égale à la clé de la racine. On est donc sur le noeud que l'on
			 * cherche.
			 */
			if(get_right(curr)!=NULL) {
				//On utilise tree_find_min pour trouver le nœud qui contient la clé la plus petite
				tree_find_min(get_right(curr));
			}

		}

	}
}



/**
 * Supprimer le nœud de clé \p key du sous-arbre binaire de recherche raciné au
 * nœud \p curr . La donnée du nœud supprimé est restituée, tandis que la
 * mémoire du nœud avec clé \p key est libérée (mais pas la mémoire de la clé).
 * Les clés sont comparées en utilisant le pointeur de fonction \p precedes.
 * Le nœud curant \p curr est en entrée/sortie et doit être mis à jour.
 * NB : fonction récursive.
 * 
 * @param[in,out] curr
 * @param[in] key
 * @param[in] precedes
 * @return la donnée du nœud supprimé
 */

//Rudy
static void * remove_tree_node(struct tree_node_t ** curr, void * key, int (*precedes)(const void *, const void *)) {
	assert(curr);
	struct tree_node_t *node = *curr;

	if (precedes(key, get_tree_node_key(node))) {
		struct tree_node_t *left=get_left(node);
		void *data=remove_tree_node(&left, key, precedes);
		set_left(node,left);
		return data;
	} else if (precedes(get_tree_node_key(node), key)) {
		struct tree_node_t *right=get_right(node);
		void * data= remove_tree_node(&right, key, precedes);
		set_right(node,right);
		return data;
	} else {
		// on est sur le noeud current
		void *data = get_tree_node_data(node);
		if (get_left(node) == NULL && get_right(node) == NULL) {
			//cas 1: le noeud est une feuille
			*curr = NULL;
			free(node);
		} else if (get_left(node) == NULL || get_right(node) == NULL) {
			// cas 2 : le noeud a un seul fils
			if(get_left(node) != NULL) {
				//et il se trouve à gauche
				*curr=get_left(node);
				free(node);
			} else {
				//et il se trouve à droite
				*curr=get_right(node);
				free(node);
			}
		} else {
			// cas 3 : le noeud a deux enfants
			struct tree_node_t *successor = tree_find_successor(node, key, precedes);
			set_tree_node_data(node, get_tree_node_data(successor));
			set_tree_node_key(node, get_tree_node_key(successor));
			struct tree_node_t *right=get_right(node);
			remove_tree_node(&right, get_tree_node_key(successor), precedes);
			set_right(node,right);
		}
		return data;
		}
	}



// NB : Utiliser la fonction récursive remove_tree_node.

//Rudy
void * tree_remove(struct tree_t * T, void * key, int (*precedes)(const void * a, const void * b)) {
	assert(T);
	struct tree_node_t * root = get_root(T);
	struct tree_node_t ** curr= &root;
	void *data=remove_tree_node(curr, key, precedes);
	decrease_tree_size(T);

	set_root(T, root);
	return data;
}