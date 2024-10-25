#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"
#include "rational.h"
#include "list.h"
#include "tree.h"
#include "geometry.h"
#include "algo.h"

/////////////////////////////////////////////////////////////////////////////
///////////////////////////////// TEST LIST /////////////////////////////////
/////////////////////////////////////////////////////////////////////////////





/*static int compare_lists(struct list_t * l1, void * l2[], unsigned int size) {
	if (get_list_size(l1) != size)
		return 0;

	if (get_list_size(l1) != 0 && get_list_head(l1) == NULL)
		return 0;

	if (get_list_head(l1) == NULL)
		return 1;

	struct list_node_t * curr = get_list_head(l1);
	unsigned int i = 0;
	while (curr != NULL && l2) {
		if (get_list_node_data(curr) != l2[i])
			return 0;
		curr = get_successor(curr);
		i++;
	}

	curr = get_list_tail(l1);
	i = size-1;
	while (curr != NULL && l2) {
		if (get_list_node_data(curr) != l2[i])
			return 0;
		curr = get_predecessor(curr);
		i--;
	}
	return 1;
}

void test_list_insert_last() {
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	int * i3 = malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	*i3 = 3;

	struct list_t * L = new_list();
	int * tab[3];
	tab[0] = i1; tab[1] = i2; tab[2] = i3;

	list_insert_last(L, i1);
	if (compare_lists(L, (void*) tab, 1) == 0) printf("problème");
	list_insert_last(L, i2);
	if (compare_lists(L, (void*) tab, 2) == 0) printf("problème");
	list_insert_last(L, i3);
	if (compare_lists(L, (void*) tab, 3) == 0) printf("problème");
}
*/
///////////////////////////////////////////////////////////////////////
//////////////////////////////// MAIN /////////////////////////////////
///////////////////////////////////////////////////////////////////////
static int testgcd(long long a, long long b, long long res) {
	if(a<0)
		a=-a;
	if(b<0)
		b=-b;

	while(b!=0) {
		long long r=b;
		b=a%b;
		a=r;
	}
	return (a==res);
}




static void test_rational() {
	printf("test pgcd de 12 et 4 = 3 :%d\n",testgcd(12,4,3));
	printf("test pgcd de 0 et 0 = 0 :%d\n",testgcd(0,0,0));
	printf("test pgcd de 81 et 72 = 4 :%d\n",testgcd(81,72,4));
	printf("test pgcd de 25 et 125 = 25 :%d\n",testgcd(25,125,25));
	printf("test pgcd de 6 et 6 = 6 : %d \n", testgcd(6,6,6));
	printf("test pgcd de 0 et 9 = 9 :%d\n",testgcd(0,9,9));
	printf("test pgcd de 1 et 8 = 1 : %d \n", testgcd(1,8,1));
	printf("test pgcd de -5 et 25 = 5 : %d\n", testgcd(-5,25,5));
	printf("test pgcd de -36 et -6 = 6: %d\n", testgcd(-36,-6,6));
}


int main() {
	test_rational();
	return 0;
}