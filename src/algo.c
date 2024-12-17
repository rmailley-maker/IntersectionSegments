#include "algo.h"

#include <stdlib.h>
#include <stdio.h>
#include <assert.h>

#include "util.h"
#include "rational.h"
#include "list.h"
#include "tree.h"
#include "geometry.h"

// ATTENTION : Pour simplifier vos algorithmes, pensez à comparer les deux points
// de chaque segment à l'aide de la fonction point_precedes et enregistrer le point
// qui précède sur le membre endpoint1 de la struct Segment, tandis que l'autre
// point sur le membre endpoint2 de la struct Segment.
//Rudy
struct list_t * load_segments(const char * input_filename) {

	struct list_t *list = new_list();
	int tab[8];
	FILE *PtFichier = NULL;

	PtFichier=fopen(input_filename, "r");
	if(PtFichier==NULL) {
		return NULL;
	}

	while (fscanf(PtFichier, "%lld/%lld,%lld/%lld %lld/%lld,%lld/%lld",
				  (long long *)&tab[0], (long long *)&tab[1], (long long *)&tab[2], (long long *)&tab[3],
				  (long long *)&tab[4], (long long *)&tab[5], (long long *)&tab[6], (long long *)&tab[7]) == 8) {

		struct Rational x1 = {tab[0], tab[1]};
		simplify(&x1);
		struct Rational y1 = {tab[2], tab[3]};
		simplify(&y1);
		struct Rational x2 = {tab[4], tab[5]};
		simplify(&x2);
		struct Rational y2 = {tab[6], tab[7]};
		simplify(&y2);


		struct Point * endpoint1 = new_point(x1, y1);
		struct Point * endpoint2 = new_point(x2, y2);

		struct Segment *seg = new_segment(endpoint1, endpoint2);

		list_insert_last(list, seg);
				  }

	fclose(PtFichier);
	return list;
}



//Rudy
void save_intersections(const char * output_filename, const struct list_t * intersections) {
	const struct list_node_t *current=get_list_head(intersections);
	FILE *PtFichier = NULL;

	PtFichier=fopen(output_filename, "w");
	if(PtFichier==NULL) {
		return;
	}

	while(current!=NULL) {
		//Je caste 'data' vers un pointeur de Point
		const struct Point *currentPoint = (struct Point *)current->data;
		const struct Rational x=get_x(currentPoint);
		const struct Rational y=get_y(currentPoint);
		fprintf(PtFichier,"%lld/%lld,%lld/%lld\n", get_numerator(x), get_denominator(x), get_numerator(y), get_denominator(y) );
		current=get_successor(current);
	}
	fclose(PtFichier);

}

struct list_t * all_pairs(const struct list_t * segments) {
	assert(segments);

	//Idée générale : pour tout i de 0 à N-2, pour tout j de i+1 à N-1, calculer le point d'intersection de (s_i,s_j)
	//et l'ajouter dans pairs s'il n'est pas null

	struct list_t *intersections = new_list();
	if(list_is_empty(segments)) {
		return intersections;
	}

	for(unsigned int i = 0; i < get_list_size(segments)-1; i++) {

		struct list_node_t* beginNode = get_list_head(segments);
		//On fait ce parcours pour se placer au bon point de départ dans la liste
		for(unsigned int k=0;k<i;k++) {
			beginNode = get_successor(beginNode);
		}
		struct Segment* s_i = (struct Segment *)get_list_node_data(beginNode);

		struct list_node_t* currentNode = get_successor(beginNode); //équivalent à l'initialisation j = i+1
		while(currentNode != NULL) {
			struct Segment* s_j = (struct Segment *)get_list_node_data(currentNode);
			struct Point* intersectionPoint = get_intersection_point(s_i,s_j);
			if(intersectionPoint != NULL) {
				list_insert_last(intersections, intersectionPoint);
			}
			currentNode = get_successor(currentNode);
		}
	}
	return intersections;
}

///////////////////////////////////////////////////////////////////////////////
//////////////////// ALGORITHME DE Bentley-Ottmann ///////////////////////////
///////////////////////////////////////////////////////////////////////////////

//Thomas
struct Event * new_event(int type, struct Point * event_point, struct Segment * s1, struct Segment * s2) {
	struct Event* event = malloc(sizeof(struct Event));
	event->type = type;
	event->event_point = event_point;
	event->s1 = s1;
	event->s2 = s2;
	return event;
}

//Rudy
int get_event_type(const struct Event * event) {
	assert(event);
	return event->type;
}

//Thomas
struct Point * get_event_point(const struct Event * event) {
	assert(event);
	return event->event_point;
}

//Rudy
struct Segment * get_event_segment1(const struct Event * event) {
	assert(event);
	return event->s1;
}

//Thomas
struct Segment * get_event_segment2(const struct Event * event) {
	assert(event);
	return event->s2;
}

/**
 * Initialise la structure des événements (arbre binaire de recherche) avec les
 * événements connus d'avance (début et fin des segments de la liste
 * \p segments ).
 * Pour rappel, l'arbre est ordonné selon l'ordre impliqué par la fonction
 * point_precedes.
 *
 * @param[in] segments
 * @return l'arbre des événements connus d'avance
 */

//Rudy
static struct tree_t * initialize_events(const struct list_t * segments) {
	assert(segments);
	struct tree_t *tree=new_tree();
	struct list_node_t *current=get_list_head(segments);
	while(current!=NULL) {
		//segment actuel
		struct Segment* s_i = (struct Segment *)get_list_node_data(current);
		struct Point* endpoint_1=get_endpoint1(s_i);
		struct Point* endpoint_2=get_endpoint2(s_i);

		if(point_precedes(endpoint_1,endpoint_2)) {
			//ajout du point de début de segment dans tree
			struct Event *p1=new_event(1,endpoint_1,s_i,NULL);
			tree_insert(tree,endpoint_1,p1,point_precedes);
			//ajout du point de fin de segment dans tree
			struct Event *p2=new_event(2,endpoint_2,s_i,NULL);
			tree_insert(tree,endpoint_2,p2,point_precedes);
		} else {
			struct Event *p1=new_event(1,endpoint_2,s_i,NULL);
			tree_insert(tree, endpoint_2, p1, point_precedes);
			struct Event *p2=new_event(2,endpoint_1,s_i,NULL);
			tree_insert(tree, endpoint_1, p2, point_precedes);
		}
		current=get_successor(current);
	}
	free(current);
	return tree;
}

//ajout d'une fonction pour tester facilement
struct tree_t * t_initialize_events(const struct list_t * segments) {
	return initialize_events(segments);
}

/**
 * Vérifie si les segments \p s1 et \p s2 s'intersectent après la position de
 * l'événement \p event . Si oui et si cette intersection n'est pas détectée
 * auparavant, elle sera ajoutée dans la structure des événements (\p events ),
 * ainsi que dans la liste des intersections (\p intersections ).
 *
 * @param[in] s1
 * @param[in] s2
 * @param[in] event
 * @param[in,out] events
 * @param[in,out] intersections
 */

//Thomas
static void test_and_set_intersection(struct Segment * s1, struct Segment * s2, struct Event * event, struct tree_t * events, struct list_t * intersections) {
	assert(s1);
	assert(s2);
	assert(event);
	assert(events);
	assert(intersections);

	//printf("Appel de test_and_set_intersection \n");

	struct Point* intersection = get_intersection_point(s1,s2);
	if(intersection != NULL) {
		//print_point(intersection);
		if(point_precedes(intersection,get_event_point(event)) || tree_find_node(get_root(events),intersection,point_precedes))
			return;

		list_insert_last(intersections, intersection);
		struct Event* intersection_event= new_event(0, intersection, s1,s2);
		tree_insert(events, intersection, intersection_event, point_precedes);
	}
}

void test_and_set_intersection_for_test(struct Segment * s1, struct Segment * s2, struct Event * event, struct tree_t * events, struct list_t * intersections) {
	test_and_set_intersection(s1,s2,event,events,intersections);
}

/**
 * Gestion de l'événement \p event de type intersection.
 * L'état de la ligne de balayage décrite par la liste \p status doit être mis
 * à jour. La structure des événements (\p events ) ainsi que la liste des
 * intersections (\p intersections ) seront éventuellement mises à jour si une
 * nouvelle intersection sera détectée (utilisez la procedure
 * test_and_set_intersection).
 *
 * @param[in] event
 * @param[in,out] status
 * @param[in,out] events
 * @param[in,out] intersections
 */

//Rudy

static void handle_intersection_event(struct Event * event, struct list_t * status, struct tree_t * events, struct list_t * intersections) {
	assert(event);
	assert(status);
	assert(events);
	assert(intersections);

	struct Segment *s1=get_event_segment1(event);

	struct Segment *s2=get_event_segment2(event);


	struct list_node_t *node_s1 = list_find_node(status, s1);
	struct list_node_t *node_s2 = list_find_node(status, s2);

	list_swap_nodes_data(node_s2, node_s1);

	struct Segment *s1_swap=get_list_node_data(node_s1);
	/*printf("Segment 1 après swap");
	print_segment(s1_swap);
	printf("\n");*/
	struct Segment *s2_swap=get_list_node_data(node_s2);
	/*printf("Segment 2 après swap");
	print_segment(s2_swap);
	printf("\n");*/

	/*if(segment_precedes(s2_swap,s1_swap,get_x(get_event_point(event)))) {
		printf("1er if: %d", segment_precedes(s2_swap,s1_swap,get_x(get_event_point(event))));
		if(get_successor(node_s1)!=NULL) {
			struct Segment *succ_nodes1=get_list_node_data(get_successor(node_s1));
			test_and_set_intersection(s1_swap,succ_nodes1, event, events, intersections);
		}
		if(get_predecessor(node_s2)!=NULL) {
			struct Segment *pred_nodes2=get_list_node_data(get_predecessor(node_s2));
			test_and_set_intersection(s2_swap,pred_nodes2, event, events, intersections);
		}
	}
	else {
		printf("2 ème if : %d",segment_precedes(s2_swap,s1_swap,get_x(get_event_point(event))));
		if(get_successor(node_s2)!=NULL) {
			struct Segment *succ_nodes2=get_list_node_data(get_successor(node_s2));
			print_segment(succ_nodes2);
			printf("\n");
			test_and_set_intersection(s2_swap,succ_nodes2, event, events, intersections);
		}
		if(get_predecessor(node_s1)!=NULL) {
			struct Segment *pred_nodes1=get_list_node_data(get_predecessor(node_s1));
			print_segment(pred_nodes1);
			printf("\n");
			test_and_set_intersection(s1_swap,pred_nodes1, event, events, intersections);
		}
	}*/
	if(get_successor(node_s1)!=NULL && get_successor(node_s1)!=node_s2) {
		struct Segment *succ_nodes1=get_list_node_data(get_successor(node_s1));
		/*print_segment(succ_nodes1);
		printf("\n");*/
		test_and_set_intersection(get_list_node_data(node_s1),succ_nodes1, event, events, intersections);
	}
	if(get_predecessor(node_s2)!=NULL && get_predecessor(node_s2)!=node_s1) {
		struct Segment *pred_nodes2=get_list_node_data(get_predecessor(node_s2));
		/*print_segment(pred_nodes2);
		printf("\n");*/
		test_and_set_intersection(get_list_node_data(node_s2),pred_nodes2, event, events, intersections);
	}
	if(get_successor(node_s2)!=NULL && get_successor(node_s2)!=node_s1) {
		struct Segment *succ_nodes2=get_list_node_data(get_successor(node_s2));
		/*print_segment(succ_nodes2);
		printf("\n");*/
		test_and_set_intersection(get_list_node_data(node_s2),succ_nodes2, event, events, intersections);
	}
	if(get_predecessor(node_s1)!=NULL && get_predecessor(node_s1)!=node_s2) {
		struct Segment *pred_nodes1=get_list_node_data(get_predecessor(node_s1));
		/*print_segment(pred_nodes1);
		printf("\n");*/
		test_and_set_intersection(get_list_node_data(node_s1),pred_nodes1, event, events, intersections);
	}

}
void t_handle_intersection_event(struct Event * event, struct list_t *status,struct tree_t * events, struct list_t * intersections) {
	handle_intersection_event(event, status,  events,  intersections) ;
}

/**
 * Gestion de l'événement \p event de type begin.
 * L'état de la ligne de balayage décrite par la liste \p status doit être mis
 * à jour. La structure des événements (\p events ) ainsi que la liste des
 * intersections (\p intersections ) seront éventuellement mises à jour si une
 * nouvelle intersection sera détectée (utilisez la procedure
 * test_and_set_intersection).
 *
 * @param[in] event
 * @param[in,out] status
 * @param[in,out] events
 * @param[in,out] intersections
 */
//Thomas
static void handle_begin_event(struct Event * event, struct list_t * status, struct tree_t * events, struct list_t * intersections) {
	assert(event);
	assert(status);
	assert(events);
	assert(intersections);


	struct Segment* segmentAInserer = get_event_segment1(event);
	//On insère l'élément à la bonne position dans status, de sorte à ce qu'elle soit trié par précédence des segments


	//Si la liste est vide, on insère simplement l'évènement
	if(list_is_empty(status)) {
		list_insert_first(status,segmentAInserer);
		return;
	}

	struct list_node_t* currentNode = get_list_head(status);
	struct Segment* currentSegment = NULL;
	struct Rational x = get_x(get_event_point(event));

	while(currentNode != NULL) {
		currentSegment = (struct Segment*)get_list_node_data(currentNode);
		if(segment_precedes(segmentAInserer,currentSegment,x))
			break;
		currentNode = get_successor(currentNode);
	}

	/*Si le segment ne précède aucun élément de la liste, on l'ajoute en dernier
	 et on n'a alors à tester que l'intersection entre le nouvel élément et son prédecesseur, càd la queue et son prédecesseur
	 */
	if(currentNode == NULL) {
		list_insert_last(status,segmentAInserer);
		struct Segment* predQueue = (struct Segment*)get_list_node_data(get_predecessor(get_list_tail(status)));
		test_and_set_intersection(segmentAInserer,  predQueue, event, events, intersections);
		return;

	}
	/*Sinon, on l'insère à la bonne position, et là on a aussi un cas particulier à gérer, qui est le cas où il
	 *précède le premier élément de la liste, auquel cas le premier élément n'a pas de prédecesseur
	 */

	if(get_predecessor(currentNode) == NULL) {
		list_insert_first(status,segmentAInserer);
		test_and_set_intersection(segmentAInserer,(struct Segment*)get_list_node_data(currentNode), event, events, intersections);
		return;
	}


	list_insert_after(status, segmentAInserer,get_predecessor(currentNode));

	struct list_node_t* predSegmentInsere = get_predecessor(get_predecessor(currentNode));

	test_and_set_intersection(segmentAInserer,(struct Segment*)get_list_node_data(predSegmentInsere), event, events, intersections);
	test_and_set_intersection(segmentAInserer,(struct Segment*)get_list_node_data(currentNode),event, events, intersections);



}

//Fonction ajouté par Thomas pour tester handle_begin_event
void handle_begin_event_for_test(struct Event * event, struct list_t * status, struct tree_t * events, struct list_t * intersections) {
	handle_begin_event(event,status,events,intersections);
}

/**
 * Gestion de l'événement \p event de type end.
 * L'état de la ligne de balayage décrite par la liste \p status doit être mis
 * à jour. La structure des événements (\p events ) ainsi que la liste des
 * intersections (\p intersections ) seront éventuellement mises à jour si une
 * nouvelle intersection sera détectée (utilisez la procedure
 * test_and_set_intersection).
 *
 * @param[in] event
 * @param[in,out] status
 * @param[in,out] events
 * @param[in,out] intersections
 */
//Rudy
static void handle_end_event(struct Event * event, struct list_t * status, struct tree_t * events, struct list_t * intersections) {
	assert(event);
	assert(status);
	assert(events);
	assert(intersections);
	struct Segment *segmentASupprimer=get_event_segment1(event);


	struct list_node_t *nodeSegmentASupprimer=list_find_node(status,segmentASupprimer);

	if(nodeSegmentASupprimer==NULL) {
		printf("node null \n");
	}

	if(get_predecessor(nodeSegmentASupprimer)!=NULL && get_successor(nodeSegmentASupprimer)!=NULL) {
		struct Segment *predSegmentASupprimer=get_list_node_data(get_predecessor(nodeSegmentASupprimer));
		struct Segment *succSegmentASupprimer=get_list_node_data(get_successor(nodeSegmentASupprimer));
		test_and_set_intersection(predSegmentASupprimer,succSegmentASupprimer,event, events, intersections);
	}

	list_remove_node(status,nodeSegmentASupprimer);


}

void t_handle_end_event(struct Event * event, struct list_t * status, struct tree_t * events, struct list_t * intersections) {
	handle_end_event(event, status,  events,  intersections) ;
}

//Thomas et Rudy
struct list_t * BentleyOttmann(const struct list_t * segments) {
		assert(segments);
		struct tree_t *events=initialize_events(segments);
		//view_tree(events,print_point,NULL);
		struct list_t *status=new_list();
		struct list_t *intersections=new_list();
		//int i=1;
		while(!tree_is_empty(events) ){
			//printf("--------Etape %d---------- \n", i);
			struct tree_node_t *node_current=get_root(events);
			const struct tree_node_t *node_event=tree_find_min(node_current);
			struct Event *event_current=tree_remove(events,get_tree_node_key(node_event),point_precedes);
			if(get_event_type(event_current)==1) {
				//printf("begin \n");
				//print_segment(get_event_segment1(event_current));
				//printf("\n");
				//print_point(get_event_point(event_current));
				//printf("La status est donc: \n");
				handle_begin_event(event_current, status, events,  intersections);
				//view_list(status,print_segment);
				//printf("\n");
			}
			else if(get_event_type(event_current)==2) {
				//printf("end \n");
				//print_segment(get_event_segment1(event_current));
				//printf("\n");
				//print_point(get_event_point(event_current));
				//printf("La status est donc: \n");
				handle_end_event(event_current, status, events,  intersections);
				//view_list(status, print_segment);
				//printf("\n");
			}
			else {
				//printf("intersection \n");
				handle_intersection_event(event_current, status, events,  intersections);
				//printf("La status est donc : \n");
				//view_list(status, print_segment);
				//printf("\n");
			}
			//i++;

		}


		return intersections;
}
