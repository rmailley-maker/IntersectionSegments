#include <math.h>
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





static int compare_lists(struct list_t * l1, void * l2[], unsigned int size) {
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
	if (compare_lists(L, (void*) tab, 1) == 0) printf("problème 1 \n");
	list_insert_last(L, i2);
	if (compare_lists(L, (void*) tab, 2) == 0) printf("problème 2 \n");
	list_insert_last(L, i3);
	if (compare_lists(L, (void*) tab, 3) == 0) printf("problème 3 \n");
	delete_list(L,freeInt);

}

void test_list_insert_first() {
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	int * i3 = malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	*i3 = 3;

	struct list_t * L = new_list();
	int * tab[3];
	tab[0] = i1;

	list_insert_first(L, i1);
	if(compare_lists(L, (void*) tab, 1)==0) {
		printf("problème 1 \n");
	}

	tab[0]=i2;
	tab[1]=i1;

	list_insert_first(L, i2);
	if(compare_lists(L, (void*) tab, 2)==0) {
		printf("problème 2 \n");
	}

	tab[0]=i3;
	tab[1]=i2;
	tab[2]=i1;

	list_insert_first(L, i3);
	if(compare_lists(L, (void*) tab, 3)==0) {
		printf("problème 3 \n");
	}
	delete_list(L,freeInt);
}

void test_list_remove_first() {
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	int * i3 = malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	*i3 = 3;

	struct list_t * L = new_list();

	list_insert_last(L,i1);
	list_insert_last(L,i2);
	list_insert_last(L,i3);


	int * tab[2];
	tab[0] = i2;
	tab[1] = i3;
	int* currentData = list_remove_first(L);
	if(compare_lists(L, (void*) tab, 2)==0 || currentData == NULL || *currentData != *i1) {
		printf("Problème avec suppression de 1");
		printf("List null : %d", list_is_empty(L));
	}

	currentData = list_remove_first(L);
	tab[0] = i3;
	if(compare_lists(L, (void*) tab, 1)==0 || currentData == NULL || *currentData != *i2) {
		printf("Problème avec suppression de 2 : %d", *currentData);
	}

	currentData = list_remove_first(L);
	if(compare_lists(L, (void*) tab, 0)==0 || currentData == NULL || *currentData != *i3) {
		printf("Problème avec suppression de 3 : %d", *currentData);
	}
	delete_list(L,freeInt);

}
void test_list_find_node() {
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	int * i3 = malloc(sizeof(int));
	int *i32=malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	*i3 = 3;
	*i32=32;
	struct list_node_t * node1=(struct list_node_t *)malloc(sizeof(struct list_node_t));
	struct list_node_t * node2=(struct list_node_t *)malloc(sizeof(struct list_node_t));
	struct list_node_t * node3=(struct list_node_t *)malloc(sizeof(struct list_node_t));
	set_list_node_data(node2, i2);
	set_list_node_data(node1,i1);
	set_list_node_data(node3,i3);
	set_successor(node1, node2);
	set_predecessor(node2,node1);

	set_predecessor(node2,node1);
	set_successor(node1,node2);
	set_predecessor(node3, node2);
	set_successor(node2,node3);


	struct list_t * L = new_list();

	list_insert_last(L,i1);
	list_insert_last(L,i2);
	list_insert_last(L,i3);

	const struct list_node_t *nodeTrouve=list_find_node(L,i1);

	if (*(int*)get_list_node_data(nodeTrouve) != *i1) {
		printf("problème 1\n");
	}

	//On regarde si la data du successor est bien celle attendue
	if (*(int*)get_list_node_data(get_successor(nodeTrouve)) != *i2) {
		printf("problème 2\n");
	}

	if (list_find_node(L, i32) != NULL) {
		printf("problème 3\n");
	}

	nodeTrouve = list_find_node(L, i2);
	if (*(int*)get_list_node_data(nodeTrouve) != *i2) {
		printf("problème 4\n");
	}

	//On regarde si la data du successor est bien celle attendue
	if (*(int*)get_list_node_data(get_successor(nodeTrouve)) != *i3) {
		printf("problème 5\n");
	}
	delete_list(L,freeInt);



}

void test_list_remove_last() {
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	int * i3 = malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	*i3 = 3;

	struct list_t * L = new_list();

	list_insert_last(L,i1);
	list_insert_last(L,i2);
	list_insert_last(L,i3);

	int * tab[2];
	tab[0] = i1;
	tab[1] = i2;
	int* currentData = list_remove_last(L);
	if(compare_lists(L, (void*) tab, 2)==0 || currentData == NULL || *currentData != *i3) {
		printf("Problème avec suppression de 3 : %d", *currentData);
	}

	currentData = list_remove_last(L);
	tab[0] = i3;
	if(compare_lists(L, (void*) tab, 1)==0 || currentData == NULL || *currentData != *i2) {
		printf("Problème avec suppression de 2 : %d", *currentData);
	}

	currentData = list_remove_last(L);
	if(compare_lists(L, (void*) tab, 0)==0 || currentData == NULL || *currentData != *i1) {
		printf("Problème avec suppression de 1 : %d", *currentData);
	}

	currentData = list_remove_last(L);
	if(compare_lists(L, (void*) tab, 0)==0 || currentData != NULL) {
		printf("Problème avec suppression dans liste vide");
	}
	delete_list(L,freeInt);

}

void test_list_remove_node() {
	int *i1 = malloc(sizeof(int));
	int *i2 = malloc(sizeof(int));
	int *i3 = malloc(sizeof(int));
	int *i4 = malloc(sizeof(int));
	int *i5 = malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	*i3 = 3;
	*i4 = 4;
	*i5 = 5;

	struct list_t* L = new_list();
	list_insert_last(L,i1);
	list_insert_last(L,i2);
	list_insert_last(L,i3);
	list_insert_last(L,i4);

	int * tab[4];
	tab[0] = i1;
	tab[1] = i2;
	tab[2] = i3;
	tab[3] = i4;


	struct list_node_t * nodeNotInTheList = (struct list_node_t*)malloc(sizeof(struct list_node_t));
	set_list_node_data(nodeNotInTheList, i5);

	int* currentData = list_remove_node(L,nodeNotInTheList);
	if(compare_lists(L,(void*)tab, 4)==0 || currentData != NULL) {
		printf("Problème suppression d'élément pas dans la liste\n");
	}


	tab[0] = i1;
	tab[1] = i3;
	tab[2] = i4;

	struct list_node_t * nodeI2 = list_find_node(L, i2);

	currentData = list_remove_node(L,nodeI2);
	if(compare_lists(L, (void*) tab, 3)==0 || currentData == NULL || *currentData != *i2) {
		printf("Problème suppression de 2\n");
	}


	struct list_node_t * nodeI3 = list_find_node(L, i3);
	currentData = list_remove_node(L,nodeI3);
	tab[1] = i4;
	if(compare_lists(L,(void*) tab, 2) == 0 || currentData == NULL || *currentData != *i3) {
		printf("Problème suppression de 3\n");
	}

	struct list_node_t * nodeI4 = list_find_node(L,i4);
	currentData = list_remove_node(L,nodeI4);
	if(compare_lists(L, (void*) tab, 1)==0 || currentData == NULL || *currentData != *i4) {
		printf("Problème suppression de 4\n");
	}

	struct list_node_t * nodeI1 = list_find_node(L, i1);
	currentData = list_remove_node(L,nodeI1);
	if(compare_lists(L, (void*)tab, 0) == 0 || currentData == NULL || *currentData != *i1) {
		printf("Problème suppression de 1\n");
	}
	delete_list(L,freeInt);






}

void test_view_list() {

	int* i1 = malloc(sizeof(int));
	int* i2 = malloc(sizeof(int));
	int* i3 = malloc(sizeof(int));

	*i1 = 1;
	*i2 = 2;
	*i3 = 3;

	struct list_t * L = new_list();
	printf(" => ");
	view_list(L, viewInt);
	printf("\n");

	list_insert_last(L, i1);
	printf("1 => ");
	view_list(L, viewInt);
	printf("\n");

	list_insert_last(L,i2);
	printf("1 <-> 2 => ");
	view_list(L,viewInt);
	printf("\n");

	list_insert_last(L,i3);
	printf("1 <-> 2 <-> 3 => ");
	view_list(L,viewInt);
	printf("\n");
	delete_list(L,freeInt);
}

void test_list_insert_after() {
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	int * i3 = malloc(sizeof(int));
	int *i32=malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	*i3 = 3;
	*i32=32;
	struct list_node_t *node1 = (struct list_node_t*)malloc(sizeof(struct list_node_t));
	struct list_node_t *node32 = (struct list_node_t*)malloc(sizeof(struct list_node_t));

	int * tab[4];
	tab[0] = i1;
	tab[1]=0;
	tab[2]=0;

	struct list_t * L = new_list();
	list_insert_last(L, i1);
	


	if(compare_lists(L, (void*) tab, 1)==0 )
		printf("problème 1\n");


	tab[1]=i2;
	node1 = list_find_node(L, i1);

	list_insert_after(L,i2, node1);


	if(compare_lists(L, (void*) tab, 2)==0)
		printf("problème 2\n");

	list_insert_after(L,i3, node32);

	if(compare_lists(L,(void*) tab, 2)==0)
		printf("problème 3\n");


	list_insert_after(L, i3, node1);

	tab[1]=i3;
	tab[2]=i2;

	if(compare_lists(L,(void*)tab, 3)==0)
		printf("problème 5 \n");

	tab[1]=i32;
	tab[2]=i3;
	tab[3]=i2;

	list_insert_after(L, i32, node1);


	if(compare_lists(L,(void*)tab, 4)==0)
		printf("problème 6 \n");
	delete_list(L,freeInt);


}


void test_list_swap_nodes_data() {
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	int * i3 = malloc(sizeof(int));

	int* tab[3];


	struct list_t * L = new_list();

	list_insert_last(L,i1);
	list_insert_last(L,i2);
	list_insert_last(L,i3);

	struct list_node_t * node1 = list_find_node(L,i1);
	struct list_node_t * node2 = list_find_node(L,i2);
	struct list_node_t * node3 = list_find_node(L,i3);

	list_swap_nodes_data(node1,node2);

	tab[0] = i2;
	tab[1] = i1;
	tab[2] = i3;

	if(compare_lists(L, (void*) tab, 3) == 0) {
		printf("Problème échange 1er et 2ème élément");
	}

	list_swap_nodes_data(node2,node3);
	tab[1] = i3;
	tab[2] = i1;

	if(compare_lists(L, (void*) tab, 3) == 0) {
		printf("Problème échange 2ème et 3ème élément");
	}

	list_swap_nodes_data(node3,node1);
	tab[2] = i2;
	tab[0] = i1;

	if(compare_lists(L, (void*) tab, 3) == 0) {
		printf("Problème échange 3ème et 1er élément");
	}

	list_swap_nodes_data(node1,node1);

	if(compare_lists(L, (void*) tab, 3) == 0) {
		printf("Problème échange 1er élément avec lui-même");
	}
	delete_list(L,freeInt);


}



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

static int testsimplify(struct Rational r, struct Rational expected) {
	simplify(&r);
	return r.numerator==expected.numerator && r.denominator==expected.denominator;
}


static int testdiff(struct Rational r1, struct Rational r2, struct Rational expected) {
	struct Rational res = rsub(r1,r2);
	return res.numerator == expected.numerator && res.denominator == expected.denominator;
}

static int testmul(struct Rational r1, struct Rational r2, struct Rational expected) {
	struct Rational mul;
	mul=rmul(r1,r2);
	print_rational(mul);
	return mul.denominator==expected.denominator && mul.numerator==expected.numerator;
}

static int testadd(struct Rational r1, struct Rational r2, struct Rational expected) {
	struct Rational add;
	add=radd(r1,r2);
	return add.denominator==expected.denominator && add.numerator==expected.numerator;
}


static int testgt(struct Rational r1, struct Rational r2, int res) {
	return(gt(r1, r2)==res);
}

static int testgte(struct Rational r1, struct Rational r2, int res) {
	return(gte(r1, r2)==res);
}

static int testdiv(struct Rational r1, struct Rational r2, struct Rational expected) {
	struct Rational div;
	div = rdiv(r1,r2);
	return div.numerator==expected.numerator && div.denominator==expected.denominator;

}

int testlt(struct Rational r1, struct Rational r2, int expected) {
	return lt(r1,r2) == expected;
}

int testlte(struct Rational r1, struct Rational r2, int expected) {
	return lte(r1,r2) == expected;
}

int testmin(struct Rational r1, struct Rational r2, struct Rational expected) {
	struct Rational min = rmin(r1,r2);
	return min.numerator == expected.numerator && min.denominator == expected.denominator;
}

int testmax(struct Rational r1, struct Rational r2, struct Rational expected) {
	struct Rational max = rmax(r1,r2);
	return max.numerator==expected.numerator && max.denominator==expected.denominator;
}

int testeq(struct Rational r1, struct Rational r2, int expected) {
	return eq(r1,r2)==expected;
}

int testneq(struct Rational r1, struct Rational r2, int expected) {
	return neq(r1,r2)==expected;
}




void set_fraction(struct Rational *r, long long new_numerator, long long new_denominator) {
	r->numerator = new_numerator;
	r->denominator = new_denominator;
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

	//Test simplification

	struct Rational r = {6,3};
	struct Rational expected = {2,1};
	printf("test simplify 6/3 = 2 : %d\n", testsimplify(r,expected));

	set_fraction(&r,2,3);
	set_fraction(&expected,2,3);
	printf("test simplify 2/3 = 2/3 : %d\n", testsimplify(r,expected));

	set_fraction(&r,4,6);
	set_fraction(&r,2,3);
	printf("test simplify 4/6 = 2/3 : %d\n", testsimplify(r,expected));


	set_fraction(&r,0,1);
	set_fraction(&expected,0,1);
	printf("test simplify 0/1 = 0/1 : %d\n", testsimplify(r,expected));

	r.numerator = 2024;
	r.denominator = 4;
	expected.numerator = 506;
	expected.denominator = 1;
	printf("test simplify 2024/4 = 506/1 : %d\n", testsimplify(r,expected));

	//Fin test simplification

	//test difference

	struct Rational r2 = {0,0};

	set_fraction(&r, 3,4);
	set_fraction(&r2, 3,4);



	set_fraction(&expected, 0, 1);
	printf("test difference 3/4 - 3/4 = 0/1 : %d\n", testdiff(r,r2,expected));


	set_fraction(&r, 4,6);
	set_fraction(&r2, 5,8);
	set_fraction(&expected, 1,24);

	printf("test difference 4/6 - 5/8 = 1/24  %d \n", testdiff(r,r2,expected));



	set_fraction(&r, 500, 499);
	set_fraction(&r2, 800,788);
	set_fraction(&expected, -1300,98303);

	printf("test difference 500/499 - 800/788 = -1300/98303 : %d \n", testdiff(r,r2,expected));



	r.numerator = 1;
	r.denominator = 2;
	r2.numerator = 2;
	r2.denominator = 4;
	expected.numerator = 1;
	expected.denominator = 4;
	printf("test multiplication 1/2 et 2/4 : %d \n",testmul(r,r2, expected) );

	r.numerator = 2;
	r.denominator = -4;
	r2.numerator = -2;
	r2.denominator=6;
	expected.numerator = 1;
	expected.denominator = 6;
	printf("test multiplication 2/-4 et -2/6 : %d \n",testmul(r,r2, expected) );

	r.numerator=2;
	r.denominator=3;
	r2.numerator=-8;
	r2.denominator=9;
	expected.numerator=-2;
	expected.denominator=9;
	printf("test addition 2/3 et -8/9 : %d\n",testadd(r,r2, expected) );

	r.numerator=1;
	r.denominator=3;
	r2.numerator=256;
	r2.denominator=8;
	expected.numerator=97;
	expected.denominator=3;
	printf("test addition 1/3 et 256/8: %d\n", testadd(r,r2,expected));


	set_fraction(&r,-1,1);
	set_fraction(&r2,-2,1);
	printf("-1>-2 %d\n", testgt(r, r2, 1));

	set_fraction(&r,63,5);
	set_fraction(&r2,89,7);
	printf("63/5 > 89/7 : %d \n", testgt(r,r2,0 ));

	set_fraction(&r, 2, 3);
	printf("2/3 !> 2/3: %d \n", testgt(r,r,0));

	set_fraction(&r, -2, 3);
	printf("Test de gte: 2/3 == 2/3: %d \n", testgte(r,r,1));
	
	set_fraction(&r,2,3);
	set_fraction(&r2,2,3);
	set_fraction(&expected, 1,1);
	printf("test division (2/3)/(2/3) = 1/1 : %d\n", testdiv(r,r2, expected));

	set_fraction(&r,2,3);
	set_fraction(&r2,5,8);
	set_fraction(&expected,16,15);
	printf("test division (2/3)/(5/8) = 16/15 : %d\n", testdiv(r,r2, expected));

	set_fraction(&r, 135,122);
	set_fraction(&r2, 200, 199);
	set_fraction(&expected, 5373, 4880);
	printf("test division (135/122)/(200/199) = 5373/4880 : %d\n", testdiv(r,r2, expected));

	//test eq
	set_fraction(&r, -2, 3);
	set_fraction(&r2, -2, 3);
	printf("-2/3 == -2/3: %d \n", testeq(r, r2, 1));

	set_fraction(&r, 1, 2);
	set_fraction(&r2, 2, 4);
	printf("1/2 == 2/4: %d \n", testeq(r,r2,1));

	//test neq
	set_fraction(&r, -2, 3);
	set_fraction(&r2, -2, 5);
	printf("-2/3 != -2/3: %d \n", testneq(r, r2, 1));

	set_fraction(&r, 1, 2);
	set_fraction(&r2, 3, 4);
	printf("1/2 != 3/4: %d \n", testneq(r,r2,1));


	//test lt

	set_fraction(&r, 2,3);
	set_fraction(&r2, 3, 4);
	printf("test 2/3 < 3/4 : %d\n", testlt(r,r2,1));

	set_fraction(&r, 2,3);
	set_fraction(&r2, 2, 3);
	printf("test 2/3 < 2/3 : %d\n", testlt(r,r2,0));

	set_fraction(&r, 2,3);
	set_fraction(&r2, 1, 2);
	printf("test 2/3 < 1/2 : %d\n", testlt(r,r2,0));

	set_fraction(&r,-2,3);
	set_fraction(&r2,5,2);
	printf("test -2/3 < 5/2 : %d\n", testlt(r,r2,1));


	//test lte
	set_fraction(&r, 2,3);
	set_fraction(&r2, 3, 4);
	printf("test 2/3 <= 3/4 : %d\n", testlte(r,r2,1));

	set_fraction(&r, 2,3);
	set_fraction(&r2, 2, 3);
	printf("test 2/3 <= 2/3 : %d\n", testlte(r,r2,1));

	set_fraction(&r, 2,3);
	set_fraction(&r2, 1, 2);
	printf("test 2/3 <= 1/2 : %d\n", testlte(r,r2,0));

	set_fraction(&r,-2,3);
	set_fraction(&r2,5,2);
	printf("test -2/3 <= 5/2 : %d\n", testlte(r,r2,1));

	//test rmin
	set_fraction(&r, 2,3);
	set_fraction(&r2, 3, 4);
	set_fraction(&expected,2,3);
	printf("test min(2/3,3/4) = 2/3 : %d\n", testmin(r,r2, expected));

	set_fraction(&r, 2,3);
	set_fraction(&r2, 2, 3);
	set_fraction(&expected, 2,3);
	printf("test min(2/3,2/3) = 2/3 : %d\n", testmin(r,r2, expected));

	set_fraction(&r, 2,3);
	set_fraction(&r2, 1, 2);
	set_fraction(&expected, 1,2);
	printf("test min(2/3,1/2) = 1/2 : %d\n", testmin(r,r2, expected));


	set_fraction(&r, -2,3);
	set_fraction(&r2, 5, 2);
	set_fraction(&expected, -2,3);
	printf("test min(-2/3,5/2) = -2/3 : %d\n", testmin(r,r2, expected));

	//test rmax
	set_fraction(&r, 8, 7);
	set_fraction(&r2, 9, 7);
	set_fraction(&expected, 9, 7);
	printf("test max(8/7, 9/7)=9/7 : %d\n", testmax(r, r2, expected));

	set_fraction(&r, 9, 7);
	set_fraction(&r2, 9, 7);
	set_fraction(&expected, 9, 7);
	printf("test max(9/7,9/7)=9/7 : %d\n", testmax(r,r2,expected));

	set_fraction(&r, -9, 7);
	set_fraction(&r2, 9, 7);
	set_fraction(&expected, 9, 7);
	printf(" test max(9/7, -9/7)=9/7 : %d\n", testmax(r,r2, expected));

	set_fraction(&r, 2, 3);
	set_fraction(&r2, 1, 2);
	set_fraction(&expected, 2, 3);
	printf("test max(2/3, 1/2)=2/3 : %d\n", testmax(r,r2, expected));

}

int test_new_list() {
	struct list_t * L=new_list();
	const unsigned int taille = get_list_size(L);
	free(L);
	return taille==0;

}

int test_get_list_head() {
	struct list_t * L=new_list();
	struct list_node_t * head = get_list_head(L);
	free(L);
	if(head == NULL) {
		free(head);
		return 1;
	} else {
		free(head);
		return 0;
	}
}
int test_increase_list_size() {
	struct list_t * L=new_list();
	increase_list_size(L);
	const unsigned int taille = get_list_size(L);
	free(L);
	return taille==1;
}

int test_decrease_list_size() {
	struct list_t * L=new_list();
	int * i1 = (int*)malloc(sizeof(int));
	*i1=0;
	list_insert_last(L,i1);
	decrease_list_size(L);
	const unsigned int taille = get_list_size(L);
	delete_list(L, freeInt);
	return taille == 0;
}

int test_set_list_size() {
	struct list_t* L = new_list();
	int * i1 = (int*)malloc(sizeof(int));
	int * i2 = (int*)malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	list_insert_last(L,i1);
	list_insert_last(L,i2);
	set_list_size(L,100);
	unsigned int taille = get_list_size(L);
	delete_list(L,freeInt);
	return taille == 100;
}

//procédures test geometry
void test_print_point() {
	struct Rational r = {1,2};
	struct Rational r1= {2,3};
	struct Point *p=new_point(r,r1);
	printf("affichage attendu : (1/2, 2/3) \n");
	printf("affichage obtenu : ");
	print_point(p);
	printf("\n");


	set_numerator(&r, 6);
	set_denominator(&r, 2);
	simplify(&r);

	set_numerator(&r1, 7);
	set_denominator(&r1, 1);
	simplify(&r1);

	set_x(p,r);
	set_y(p,r1);

	printf("affichage attendu : (3, 7) \n");
	printf("affichage obtenu : ");
	print_point(p);
	printf("\n");
	free(p);

}


void test_load_segments() {
	struct list_t * L = new_list();
	L=load_segments("./data/input");
	printf("affichage attendu : [(1, 1);(4, 4)] <-> [(1, 5);(4, 2)] <-> [(5, 5);(6, 0)] <-> [(-1, 0);(0, 4)] <-> [(-1, 4);(3, 0)] <-> [(8, 1);(0, 5/2)] \n ");
	printf("affichage obtenu : ");
	view_list(L,print_segment);
	printf("\n");

	L=load_segments("./data/input_ui");
	printf("affichage attendu : [(40, 40);(160, 160)] <-> [(40, 200);(160, 80)] <-> [(200, 200);(240, 0)] <-> [(-40, 0);(0, 160)] <-> [(-40, 160);(120, 0)] <-> [(320, 40);(0, 100)] \n ");
	printf("affichage obtenu : ");
	view_list(L,print_segment);
	printf("\n");

	delete_list(L,free_segment);

}

void test_save_intersections() {
	struct list_t * L = new_list();

	const struct Rational x1={1,1};
	const struct Rational y1={1,2};
	const struct Rational x2={2,3};
	const struct Rational y2={5,3};
	const struct Rational x3={3,4};
	const struct Rational y3={5,4};

	struct Point * p1=new_point(x1,y1);
	struct Point *p2=new_point(x2,y2);
	struct Point *p3=new_point(x3,y3);

	list_insert_last(L,p1);
	list_insert_last(L,p2);
	list_insert_last(L,p3);

	save_intersections("./data_test/output.txt",L);


	struct list_t *listLecture = new_list();
	int tab[4];
	FILE *PtFichier = NULL;

	PtFichier=fopen("./data_test/output.txt", "r");

	while (fscanf(PtFichier, "%lld/%lld,%lld/%lld",
				  (long long *)&tab[0], (long long *)&tab[1], (long long *)&tab[2], (long long *)&tab[3]) == 4) {

		struct Rational x1 = {tab[0], tab[1]};
		simplify(&x1);
		struct Rational y1 = {tab[2], tab[3]};
		simplify(&y1);

		struct Point *p1 = new_point(x1, y1);

		list_insert_last(listLecture, p1);
				  }

	fclose(PtFichier);

	struct list_node_t * currentL=L->head;;
	struct list_node_t * currentListLecture=L->head;

	while (currentL!=NULL && currentListLecture!=NULL) {
		const struct Point *pL = (struct Point *)currentL->data;
		const struct Point *pListeLecture= (struct Point *)currentListLecture->data;
		if(eq(pL->x, pListeLecture->x ) && eq(pL->y, pListeLecture->y)) {
			currentL=currentL->successor;
			currentListLecture=currentListLecture->successor;
		}
		else {
			printf("probleme");
		}
	}
	delete_list(L,free);
	delete_list(listLecture,free);
	free(currentL);
	free(currentListLecture);



}

void test_print_segment() {
	struct Point * p1 = new_point((struct Rational){2,3},(struct Rational){1,2});
	struct Point * p2 = new_point((struct Rational){5,1},(struct Rational){4,5});
	struct Segment * s = new_segment(p1,p2);
	printf("[(2/3, 1/2);(5, 4/5)] -> ");
	print_segment(s);
	printf("\n");

	free_segment(s);

}

int compare_point(struct Point * p1, struct Point * p2) {
	return eq(p1->x, p2->x) && eq(p1->y, p2->y);
}

struct Rational new_fraction(int nun, int denom) {
	struct Rational fraction = {nun, denom};
	return fraction;
}

struct Rational new_entier(int num) {
	return new_fraction(num,1);
}

void test_get_intersection_point() {

	//Cas où il y a point d'intersection
	struct Point * s1Begin = new_point(new_entier(2),new_entier(2));
	struct Point * s1End = new_point(new_entier(4),new_entier(4));

	struct Segment * s1 = new_segment(s1Begin,s1End);

	struct Point * s2Begin = new_point(new_entier(4), new_entier(2));
	struct Point * s2End = new_point(new_entier(2),new_entier(4));

	struct Segment * s2 = new_segment(s2Begin,s2End);

	struct Point * expectedPoint = new_point(new_entier(3),new_entier(3));

	struct Point * actualPoint = get_intersection_point(s1,s2);

	if(actualPoint == NULL || !compare_point(expectedPoint,actualPoint)) {
		printf("Problème de intersection de [(2,2);(4,4)] et [(4,2),(2,4)]");
	}

	//Cas où il n'y a pas de point d'intersection
	set_x(s2Begin,new_entier(3));
	set_y(s2Begin,new_entier(3));
	set_x(s2End, new_entier(6));
	set_y(s2End,new_entier(6));

	actualPoint = get_intersection_point(s1,s2);

	if(actualPoint != NULL) {
		printf("Problème de intersection de [(0,0);(2,2)] et [(3,3);(6,6)]");
	}

	free_segment(s1);
	free_segment(s2);
	free(actualPoint);
	free(expectedPoint);


}



int compare_list_point(struct list_t* L, struct Point* l2[], int size) {

	if(L == NULL) {
		return 0;
	}

	if(get_list_size(L) != (unsigned int)size) {
		return 0;
	}

	struct list_node_t* currentNode = get_list_head(L);
	for(int i=0;i<size;i++) {

		if(!compare_point((struct Point*)get_list_node_data(currentNode), l2[i])) {
			return 0;
		}
		currentNode = get_successor(currentNode);
	}
	free(currentNode);
	return 1;


}

int test_all_pairs() {

	struct list_t* segments =  load_segments("./data/input");
	if(segments == NULL) {
		printf("Fichier non trouvé");
		return 0;
	}
	struct list_t* intersections = all_pairs(segments);

	struct Point* supposedIntersectionsPoint[6];
	supposedIntersectionsPoint[0] = new_point(new_entier(3),new_entier(3));
	supposedIntersectionsPoint[1] = new_point(new_fraction(3,2),new_fraction(3,2));
	supposedIntersectionsPoint[2] = new_point(new_fraction(40,19), new_fraction(40,19));
	supposedIntersectionsPoint[3] = new_point(new_fraction(40,7), new_fraction(10,7));
	supposedIntersectionsPoint[4] = new_point(new_fraction(-1,5), new_fraction(16,5));
	supposedIntersectionsPoint[5] = new_point(new_fraction(8,13),new_fraction(31,13));

	return compare_list_point(intersections, supposedIntersectionsPoint, 6);

	delete_list(segments, free_segment);
	delete_list(intersections, free);
	for(int i=0;i<=5;i++) {
		free(supposedIntersectionsPoint[i]);
	}


}

void test_point_precedes() {
	//Cas où p1.x < p2.x
	struct Point * p1 = new_point(new_entier(2),new_entier(1));
	struct Point * p2 = new_point(new_entier(4),new_entier(2));
	if(point_precedes(p1,p2) == 0) {
		printf("Problème 1\n");
	}

	if(point_precedes(p2,p1) != 0) {
		printf("Problème 2\n");
	}

	//Cas où p1.x = p2.x et p1.y > p2.y

	set_x(p2,get_x(p1));
	set_y(p2,new_entier(0));

	if(point_precedes(p1,p2) == 0) {
		printf("Problème 3\n");
	}

	if(point_precedes(p2,p1) != 0) {
		printf("Problème 4\n");
	}

	//Cas où p1.x > p2.x
	set_x(p1, new_entier(5));

	if(point_precedes(p1,p2) != 0) {
		printf("Problème 5\n");
	}

	if(point_precedes(p2,p1) == 0) {
		printf("Problème 6\n");
	}

	//Cas où p1.x = p2.x et p1.y < p2.y
	set_x(p1,get_x(p2));
	set_y(p1, new_entier(-1));

	if(point_precedes(p1,p2) != 0) {
		printf("Problème 7\n");
	}

	if(point_precedes(p2,p1) == 0) {
		printf("Problème 8\n");
	}

	free(p1);
	free(p2);

}

void test_segment_precedes() {
    //cas où les segments ne se croisent pas au point x0
	struct Point *p1=new_point(new_entier(1),new_entier(1));
	struct Point *p2=new_point(new_entier(3),new_entier(2));
	struct Segment *s1=new_segment(p1,p2);

	struct Point *p3=new_point(new_entier(1),new_entier(4));
	struct Point *p4=new_point(new_entier(2),new_entier(2));
	struct Segment *s2=new_segment(p3,p4);

	struct Rational x0=new_fraction(3,2);

	if(segment_precedes(s1,s2,x0)!=0) {
		printf("problème 1\n");
	}

	if(segment_precedes(s2,s1,x0)!=1) {
		printf("problème 2\n");
	}

	//cas où les segments se croisent au point d'abscisse x0
	set_x(p1,new_entier(-1));
	set_y(p1,new_entier(4));

	set_x(p2,new_entier(3));
	set_y(p2,new_entier(0));

	set_x(p3,new_entier(8));
	set_y(p3,new_entier(1));

	set_x(p4,new_entier(0));
	set_y(p4,new_fraction(5,2));


	x0=new_fraction(8,13);

	if(segment_precedes(s1,s2,x0)!=0) {
		printf("problème 3\n");
	}

	if(segment_precedes(s2,s1,x0)!=1) {
		printf("problème 4\n");
	}

	//ajout d'un test supplémentaire

	set_x(p1,new_entier(1));
	set_y(p1,new_entier(1));

	set_x(p2,new_entier(4));
	set_y(p2,new_entier(4));

	set_x(p3,new_entier(-1));
	set_y(p3,new_entier(3));

	set_x(p4,new_entier(6));
	set_y(p4,new_entier(0));

	struct Point *inter=get_intersection_point(s1,s2);
	//La droite passe au niveau de l'interection des 2 segments
	x0=get_x(inter);

	if(segment_precedes(s1,s2,x0)!=1) {
		printf("problème 5\n");
	}

	if(segment_precedes(s2,s1,x0)!=0) {
		printf("problème 6\n");
	}
	//La droite passe autre part

	x0=new_fraction(3,2);
	if(segment_precedes(s1,s2,x0)!=0) {
		printf("problème 7\n");
	}

	if(segment_precedes(s2,s1,x0)!=1) {
		printf("problème 8\n");
	}
	free_segment(s1);
	free_segment(s2);
}



int compare_tree_node(struct tree_node_t *root1, struct tree_node_t *root2, int (*precedesKey)(const void *, const void *),  int (*precedesData)(const void *, const void *)) {
	if(root1==NULL && root2==NULL) {
		return 1;
	}


	if(root1==NULL || root2==NULL){
		return 0;
	}

	if(precedesKey(get_tree_node_key(root1), get_tree_node_key(root2))) {
		return 0;
	}
	if(precedesKey(get_tree_node_key(root2), get_tree_node_key(root1))) {
		return 0;
	}

	if(precedesData(get_tree_node_data(root2), get_tree_node_data(root1))) {
		printf("1");
		return 0;
	}
	if(precedesData(get_tree_node_data(root1), get_tree_node_data(root2))) {
		printf("2");
		return 0;
	}

	else {
		//fils droit des noeuds
		struct tree_node_t *FD1=get_right(root1);
		struct tree_node_t *FD2=get_right(root2);

		//fils gauche des noeuds
		struct tree_node_t *FG1=get_left(root1);
		struct tree_node_t *FG2=get_left(root2);

		return compare_tree_node(FD1,FD2, precedesKey, precedesData) && compare_tree_node(FG1,FG2, precedesKey, precedesData);

	}
}

int compare_tree(struct tree_t *tree1, struct tree_t *tree2, int (*precedesKey)(const void *, const void *),  int (*precedesData)(const void *, const void *))  {
	if(tree1==NULL && tree2==NULL) {
		return 1;
	}
	if(tree1==NULL || tree2==NULL) {
		return 0;
	}

	if(get_tree_size(tree1) != get_tree_size(tree2)) {
		return 0;
	}

	return compare_tree_node(get_root(tree1),get_root(tree2), precedesKey, precedesData);
}

void test_compare_tree() {
	struct tree_t* tree1 = new_tree();
	struct tree_t* tree2 = new_tree();
	struct tree_t* tree3 = new_tree();

	//test où les arbre sont tous les 2 vides
	if(compare_tree(tree1,tree2,intSmallerThan, intSmallerThan)!=1) {
		printf("problème 1");
	}

	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	int * i3 = malloc(sizeof(int));
	int * i4=malloc(sizeof(int));
	int * i5 = malloc(sizeof(int));
	int * i6 = malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	*i3 = 3;
	*i4=4;
	*i5=5;
	*i6=6;


	//création node1
	struct tree_node_t *node1= malloc(sizeof(struct tree_node_t));
	set_tree_node_key(node1, i1);
	set_tree_node_data(node1, i1);
	set_right(node1, NULL);
	set_left(node1, NULL);

	set_root(tree1, node1);
	increase_tree_size(tree1);
	set_root(tree2, node1);
	increase_tree_size(tree2);

	//test où les arbres n'ont qu'une racine et c'est la même
	if(compare_tree(tree1, tree2, intSmallerThan, intSmallerThan)!=1) {
		printf("problème 2");
	}
	//création node2
	struct tree_node_t *node2= malloc(sizeof(struct tree_node_t));
	set_tree_node_key(node2, i2);
	set_tree_node_data(node2, i2);
	set_right(node2, NULL);
	set_left(node2, NULL);

	set_right(node1,node2);


	increase_tree_size(tree1);

	increase_tree_size(tree2);

	//test où les 2 arbres ont un fils droit
	if(compare_tree(tree1, tree2, intSmallerThan, intSmallerThan)!=1) {
		printf("problme 3 \n");
	}

	set_right(node1, NULL);
	set_left(node1,node2);



	//test où les 2 arbres ont un fils gauche
	if(compare_tree(tree1, tree2, intSmallerThan, intSmallerThan)!=1) {
		printf("probleme 4 \n");
	}
	//création node3
	struct tree_node_t *node3= malloc(sizeof(struct tree_node_t));
	set_tree_node_key(node3, i3);
	set_tree_node_data(node3, i3);
	set_right(node3, NULL);
	set_left(node3, NULL);

	set_left(node1,node2);
	set_right(node1,node3);

	increase_tree_size(tree1);

	increase_tree_size(tree2);

	//test où les 2 arbres ont 2 fils
	if(compare_tree(tree1, tree2, intSmallerThan, intSmallerThan)!=1) {
		printf("probleme 5 \n");
	}

	struct tree_node_t *node4= malloc(sizeof(struct tree_node_t));
	set_tree_node_key(node4, i4);
	set_tree_node_data(node4, i4);
	set_right(node4, NULL);
	set_left(node4, NULL);

	struct tree_node_t *node5= malloc(sizeof(struct tree_node_t));
	set_tree_node_key(node5, i5);
	set_tree_node_data(node5, i5);
	set_right(node5, NULL);
	set_left(node5, NULL);

	set_right(node2,node5);
	set_left(node3,node4);

	increase_tree_size(tree1);
	increase_tree_size(tree2);

	//cas où les noeuds à gauche et à droite de la racine ont des fils.
	if(compare_tree(tree1, tree2, intSmallerThan, intSmallerThan)!=1) {
		printf("probleme 6 \n");
	}

	struct tree_node_t *node6= malloc(sizeof(struct tree_node_t));
	set_tree_node_key(node6, i6);
	set_tree_node_data(node6, i6);
	set_right(node6, NULL);
	set_left(node6, NULL);

	set_root(tree3, node6);
	increase_tree_size(tree3);


	//cas où les 2 arbres sont différents
	if(compare_tree(tree1, tree3, intSmallerThan, intSmallerThan)!=0) {
		printf("probleme 7 \n");
	}

	freeInt(i1);
	freeInt(i2);
	freeInt(i3);
	freeInt(i4);
	freeInt(i5);
	freeInt(i6);

	free(node1);
	free(node2);
	free(node3);
	free(node4);
	free(node5);
	free(node6);

	free(tree1);
	free(tree2);
	free(tree3);


}

static struct tree_node_t * create_tree_node(void * key, void * data) {
	struct tree_node_t * node = malloc(sizeof(struct tree_node_t));
	node->key = key;
	node->data = data;
	node->left = NULL;
	node->right = NULL;
	return node;
}

struct tree_t* arbre_cours() {
	struct tree_t* tree = new_tree();
	tree->size = 8;
	int* i1 = (int*)malloc(sizeof(int));
	int* i2 = (int*)malloc(sizeof(int));
	int* i3 = (int*)malloc(sizeof(int));
	int* i4 = (int*)malloc(sizeof(int));
	int* i5 = (int*)malloc(sizeof(int));
	int* i6 = (int*)malloc(sizeof(int));
	int* i7 = (int*)malloc(sizeof(int));
	int* i8 = (int*)malloc(sizeof(int));

	*i1 = 13;
	*i2 = 9;
	*i3 = 22;
	*i4 = 4;
	*i5 = 17;
	*i6 = 31;
	*i7 = 1;
	*i8 = 6;

	struct tree_node_t *node1 = create_tree_node(i1,i1);
	struct tree_node_t *node2 = create_tree_node(i2,i2);
	struct tree_node_t *node3 = create_tree_node(i3,i3);
	struct tree_node_t *node4 = create_tree_node(i4,i4);
	struct tree_node_t *node5 = create_tree_node(i5,i5);
	struct tree_node_t *node6 = create_tree_node(i6,i6);
	struct tree_node_t *node7 = create_tree_node(i7,i7);
	struct tree_node_t *node8 = create_tree_node(i8,i8);

	set_root(tree,node1);

	set_left(node1,node2);
	set_right(node1,node3);
	set_left(node2,node4);
	set_left(node3,node5);
	set_right(node3,node6);
	set_left(node4,node7);
	set_right(node4,node8);

	return tree;
}

void test_view_tree() {

	int* i1 = (int*)malloc(sizeof(int));
	int* i2 = (int*)malloc(sizeof(int));
	int* i3 = (int*)malloc(sizeof(int));
	int* i4 = (int*)malloc(sizeof(int));
	int* i5 = (int*)malloc(sizeof(int));
	int* i6 = (int*)malloc(sizeof(int));
	int* i7 = (int*)malloc(sizeof(int));
	int* i8 = (int*)malloc(sizeof(int));

	*i1 = 13;
	*i2 = 9;
	*i3 = 22;
	*i4 = 4;
	*i5 = 17;
	*i6 = 31;
	*i7 = 1;
	*i8 = 6;

	//affichage arbre vide
	struct tree_t* tree = new_tree();
	printf(" => ");
	view_tree(tree,viewInt,viewInt);
	printf("\n");

	//affichage arbre avec racine seulement
	struct tree_node_t *node1 = create_tree_node(i1,i1);
	set_root(tree, node1);
	printf("{13;13} => ");
	view_tree(tree,viewInt,viewInt);
	printf("\n");

	//affichage arbre avec fils gauche uniquement
	struct tree_node_t *node2 = create_tree_node(i2,i2);
	set_left(node1,node2);
	printf("{9;9} {13;13} => ");
	view_tree(tree,viewInt,viewInt);
	printf("\n");

	//affichage arbre avec fils droit uniquement
	struct tree_node_t *node3 = create_tree_node(i3,i3);
	set_left(node1,NULL);
	set_right(node1,node3);
	printf("{13;13} {22;22} => ");
	view_tree(tree,viewInt,viewInt);
	printf("\n");

	//affichage arbre avec les deux fils
	set_left(node1,node2);
	printf("{9;9} {13;13} {22;22} => ");
	view_tree(tree,viewInt,viewInt);
	printf("\n");

	//affichage arbre complet (exemple du cours)
	struct tree_node_t *node4 = create_tree_node(i4,i4);
	struct tree_node_t *node5 = create_tree_node(i5,i5);
	struct tree_node_t *node6 = create_tree_node(i6,i6);
	struct tree_node_t *node7 = create_tree_node(i7,i7);
	struct tree_node_t *node8 = create_tree_node(i8,i8);

	set_left(node2,node4);
	set_left(node3,node5);
	set_right(node3,node6);
	set_left(node4,node7);
	set_right(node4,node8);

	printf("{1;1} {4;4} {6;6} {9;9} {13;13} {17;17} {22;22} {31;31} => ");
	view_tree(tree,viewInt,viewInt);
	printf("\n");

	delete_tree(tree,freeInt, NULL);
}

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


void test_find_max() {
	int* i1 = (int*)malloc(sizeof(int));
	int* i2 = (int*)malloc(sizeof(int));
	int* i3 = (int*)malloc(sizeof(int));
	int* i4 = (int*)malloc(sizeof(int));
	int* i5 = (int*)malloc(sizeof(int));
	int* i6 = (int*)malloc(sizeof(int));
	int* i7 = (int*)malloc(sizeof(int));
	int* i8 = (int*)malloc(sizeof(int));

	*i1 = 13;
	*i2 = 9;
	*i3 = 22;
	*i4 = 4;
	*i5 = 17;
	*i6 = 31;
	*i7 = 1;
	*i8 = 6;


	struct tree_node_t *node1= create_tree_node(i1,i1);

	//cas d'un seul noeud
	if(tree_find_max(node1)!=node1) {
		printf("probleme 1 \n");
	}

	struct tree_node_t *node2 = create_tree_node(i2,i2);
	set_left(node1,node2);

	//cas d'un noeud qui a un seul fils gauche
	if(tree_find_max(node1)!=node1) {
		printf("probleme 2 \n");
	}

	struct tree_node_t *node3 = create_tree_node(i3,i3);
	struct tree_node_t *node6 = create_tree_node(i6,i6);

	set_right(node3,node6);

	//cas d'un noeud qui a un seul fils droit
	if(tree_find_max(node3)!=node6){
		printf("probleme 3 \n");
	}

	struct tree_node_t *node5 = create_tree_node(i5,i5);
	set_right(node1,node5);

	//cas d'un noeud qui a deux fils
	if(tree_find_max(node1)!=node5) {
		printf("probleme 4 \n");
	}

	struct tree_t *tree=arbre_cours();

	//cas de l'arbre du cours
	if(!intEqualTo(get_tree_node_key(tree_find_max(get_root(tree))),i6)) {
		printf("probleme 5 \n");
	}

	delete_tree(tree, freeInt, NULL);
	delete_tree_node(node1, freeInt, NULL);
	delete_tree_node(node3, freeInt, NULL);




}

void test_tree_find_successor() {
	struct tree_t *tree=arbre_cours();

	int* i1 = (int*)malloc(sizeof(int));
	int* i2 = (int*)malloc(sizeof(int));
	int* i3 = (int*)malloc(sizeof(int));
	int* i4 = (int*)malloc(sizeof(int));
	int* i5 = (int*)malloc(sizeof(int));
	int* i6 = (int*)malloc(sizeof(int));
	int* i7 = (int*)malloc(sizeof(int));
	int* i8 = (int*)malloc(sizeof(int));

	*i1 = 13;
	*i2 = 9;
	*i3 = 22;
	*i4 = 4;
	*i5 = 17;
	*i6 = 31;
	*i7 = 1;
	*i8 = 6;


	if(!intEqualTo(get_tree_node_key(tree_find_successor(get_root(tree),i2,intSmallerThan)),i1)) {
		printf("probleme 1 \n");
	}

	//cas où il y a un seul successeur
	if(!intEqualTo(get_tree_node_key(tree_find_successor(get_root(tree),i3,intSmallerThan)),i6)) {
		printf("probleme 2 \n");
	}

	//cas où il y a 3 successeurs potentiels
	if(!intEqualTo(get_tree_node_key(tree_find_successor(get_root(tree),i1,intSmallerThan)),i5)) {
		printf("probleme 3 \n");
	}

	//cas avec key=i4
	if(!intEqualTo(get_tree_node_key(tree_find_successor(get_root(tree),i4,intSmallerThan)),i8)) {
		printf("probleme 4 \n");
	}

	//cas supplémentaire avec key=i8
	if(!intEqualTo(get_tree_node_key(tree_find_successor(get_root(tree),i8,intSmallerThan)),i2)) {
		printf("probleme 5 \n");
	}

	freeInt(i1);
	freeInt(i2);
	freeInt(i3);
	freeInt(i4);
	freeInt(i5);
	freeInt(i6);
	freeInt(i7);
	freeInt(i8);

	delete_tree(tree, freeInt, NULL);
}



void test_insert_tree() {
	int* i1 = (int*)malloc(sizeof(int));
	int* i2 = (int*)malloc(sizeof(int));
	int* i3 = (int*)malloc(sizeof(int));
	int* i4 = (int*)malloc(sizeof(int));
	int* i5 = (int*)malloc(sizeof(int));
	int* i6 = (int*)malloc(sizeof(int));
	int* i7 = (int*)malloc(sizeof(int));
	int* i8 = (int*)malloc(sizeof(int));

	*i1 = 13;
	*i2 = 9;
	*i3 = 22;
	*i4 = 4;
	*i5 = 17;
	*i6 = 31;
	*i7 = 1;
	*i8 = 6;

	struct tree_node_t* node1 = create_tree_node(i1,i1);
	struct tree_node_t* node2 = create_tree_node(i2,i2);
	struct tree_node_t* node3 = create_tree_node(i3,i3);
	struct tree_node_t* node4 = create_tree_node(i4,i4);
	struct tree_node_t* node5 = create_tree_node(i5,i5);
	struct tree_node_t* node6 = create_tree_node(i6,i6);
	struct tree_node_t* node7 = create_tree_node(i7,i7);
	struct tree_node_t* node8 = create_tree_node(i8,i8);

	//arbre vide
	struct tree_t* currentTree = new_tree();
	tree_insert(currentTree, i1,i1,intSmallerThan);

	struct tree_t* expectedTree = new_tree();
	set_root(expectedTree,node1);
	increase_tree_size(expectedTree);
	if(!compare_tree(currentTree,expectedTree, intSmallerThan, intSmallerThan)) {
		printf("Problème 1\n");
	}


	tree_insert(currentTree,i2,i2,intSmallerThan);
	set_left(node1,node2);
	increase_tree_size(expectedTree);
	if(!compare_tree(currentTree,expectedTree, intSmallerThan, intSmallerThan)) {
		printf("Problème 2\n");
	}

	tree_insert(currentTree, i3,i3, intSmallerThan);
	set_right(node1,node3);
	increase_tree_size(expectedTree);
	if(!compare_tree(currentTree,expectedTree, intSmallerThan, intSmallerThan)) {
		printf("Problème 3\n");
	}

	tree_insert(currentTree,i4,i4, intSmallerThan);
	set_left(node1, node4);
	increase_tree_size(expectedTree);
	if(!compare_tree(currentTree,expectedTree,intSmallerThan,intSmallerThan)) {
		printf("Problème 4\n");
	}

	tree_insert(currentTree,i5,i5, intSmallerThan);
	set_left(node2,node5);
	increase_tree_size(expectedTree);
	if(!compare_tree(currentTree,expectedTree,intSmallerThan,intSmallerThan)) {
		printf("Problème 5\n");
	}

	tree_insert(currentTree, i6,i6, intSmallerThan);
	set_right(node2, node6);
	increase_tree_size(expectedTree);
	if(!compare_tree(currentTree,expectedTree,intSmallerThan,intSmallerThan)) {
		printf("Problème 6\n");
	}

	tree_insert(currentTree,i7,i7, intSmallerThan);
	set_left(node4,node7);
	increase_tree_size(expectedTree);
	if(!compare_tree(currentTree,expectedTree,intSmallerThan,intSmallerThan)) {
		printf("Problème 7\n");
	}

	tree_insert(currentTree,i8,i8, intSmallerThan);
	set_right(node4,node8);
	increase_tree_size(expectedTree);
	if(!compare_tree(currentTree,expectedTree,intSmallerThan,intSmallerThan)) {
		printf("Problème 8\n");
	}

	delete_tree(currentTree, freeInt, NULL);
	delete_tree(expectedTree, freeInt, NULL);


}

void test_find_min() {

	int* i1 = (int*)malloc(sizeof(int));
	int* i2 = (int*)malloc(sizeof(int));
	int* i3 = (int*)malloc(sizeof(int));
	int* i7 = (int*)malloc(sizeof(int));
	*i1 = 13;
	*i2 = 9;
	*i3 = 22;
	*i7 = 1;

	//Cas un seul noeud
	struct tree_t* tree = new_tree();
	struct tree_node_t* node1 = create_tree_node(i1,i1);
	set_root(tree,node1);


	if(tree_find_min(node1) != node1) {
		printf("Problème 1\n");
	}

	//Fils gauche uniquement
	struct tree_node_t* node2 = create_tree_node(i2,i2);
	set_left(node1,node2);

	if(tree_find_min(node1) != node2) {
		printf("Problème 2\n");
	}

	//Fils droit uniquement
	struct tree_node_t* node3 = create_tree_node(i3,i3);
	set_left(node1,NULL);
	set_right(node1,node3);

	if(tree_find_min(node1) != node1) {
		printf("Problème 3\n");
	}

	//Fils gauche et fils droit
	set_left(node1,node2);

	if(tree_find_min(node1) != node2) {
		printf("Problème 4");
	}

	struct tree_t* arbreComplet = arbre_cours();

	if(!intEqualTo(get_tree_node_key(tree_find_min(get_root(arbreComplet))), i7)) {
		printf("Problème 5");
	}

	delete_tree(tree, freeInt, NULL);
	delete_tree(arbreComplet, freeInt, NULL);

}

void test_tree_find_node() {
	int * i1= (int*)malloc(sizeof(int));
	int * i2 = (int*)malloc(sizeof(int));
	int * i3 = (int*)malloc(sizeof(int));
	int * i4 = (int*)malloc(sizeof(int));
	int * i5 = (int*)malloc(sizeof(int));
	int * i6 = (int*)malloc(sizeof(int));
	int * i7 = (int*)malloc(sizeof(int));
	int * i8 = (int*)malloc(sizeof(int));
	int * i9 = (int*)malloc(sizeof(int));

	*i1 = 13;
	*i2 = 9;
	*i3 = 22;
	*i4 = 4;
	*i5 = 17;
	*i6 = 31;
	*i7 = 1;
	*i8 = 6;
	*i9 = 2;
	//Cas arbre vide
	struct tree_t* tree = new_tree();
	struct tree_node_t* node1 = create_tree_node(i1,i1);

	struct tree_node_t* actualNode = tree_find_node(get_root(tree), get_tree_node_key(node1), intSmallerThan) ;

	if(actualNode != NULL) {
		printf("Problème 1\n");
	}

	//Un seul élément
	set_root(tree,node1);

	actualNode = tree_find_node(get_root(tree), get_tree_node_key(node1), intSmallerThan);

	if(!intEqualTo(get_tree_node_key(actualNode), i1)) {
		printf("Problème 2\n");
	}

	//Insertion fils gauche
	struct tree_node_t* node2 = create_tree_node(i2,i2);
	set_left(node1,node2);
	actualNode = tree_find_node(get_root(tree), get_tree_node_key(node2), intSmallerThan);

	if(!intEqualTo(get_tree_node_key(actualNode), i2)) {
		printf("Problème 3\n");
	}

	//Cas fils droit uniquement
	set_left(node1,NULL);
	struct tree_node_t* node3 = create_tree_node(i3,i3);
	set_right(node1,node3);

	actualNode = tree_find_node(get_root(tree), get_tree_node_key(node3), intSmallerThan);

	if(!intEqualTo(get_tree_node_key(actualNode), i3)) {
		printf("Problème 4\n");
	}

	//Cas deux fils : on essaye les 3 noeuds + un quatrième noeud qui n'existe pas
	set_left(node1,node2);

	actualNode = tree_find_node(get_root(tree), get_tree_node_key(node1), intSmallerThan);
	if(!intEqualTo(get_tree_node_key(actualNode), i1)) {
		printf("Problème 5\n");
	}

	actualNode = tree_find_node(get_root(tree), get_tree_node_key(node2), intSmallerThan);
	if(!intEqualTo(get_tree_node_key(actualNode), i2)) {
		printf("Problème 6\n");
	}

	actualNode = tree_find_node(get_root(tree), get_tree_node_key(node3), intSmallerThan);
	if(!intEqualTo(get_tree_node_key(actualNode), i3)) {
		printf("Problème 7\n");
	}

	struct tree_node_t* node4 = create_tree_node(i4,i4);
	actualNode = tree_find_node(get_root(tree), get_tree_node_key(node4), intSmallerThan);
	if(actualNode != NULL) {
		printf("Problème 8\n");
	}

	//On prend l'arbre du cours et on teste la présence de tous les éléments + on test avec un élément inexistant

	struct tree_node_t* node5 = create_tree_node(i5,i5);
	struct tree_node_t* node6 = create_tree_node(i6,i6);
	struct tree_node_t* node7 = create_tree_node(i7,i7);
	struct tree_node_t* node8 = create_tree_node(i8,i8);

	struct tree_t* arbreComplet = arbre_cours();

	actualNode = tree_find_node(get_root(arbreComplet), get_tree_node_key(node1), intSmallerThan);
	if(!intEqualTo(get_tree_node_key(actualNode), i1)) {
		printf("Problème 9\n");
	}

	actualNode = tree_find_node(get_root(arbreComplet), get_tree_node_key(node2), intSmallerThan);
	if(!intEqualTo(get_tree_node_key(actualNode), i2)) {
		printf("Problème 10\n");
	}

	actualNode = tree_find_node(get_root(arbreComplet), get_tree_node_key(node3), intSmallerThan);
	if(!intEqualTo(get_tree_node_key(actualNode), i3)) {
		printf("Problème 11\n");
	}

	actualNode = tree_find_node(get_root(arbreComplet), get_tree_node_key(node4), intSmallerThan);
	if(!intEqualTo(get_tree_node_key(actualNode), i4)) {
		printf("Problème 12\n");
	}

	actualNode = tree_find_node(get_root(arbreComplet), get_tree_node_key(node5), intSmallerThan);
	if(!intEqualTo(get_tree_node_key(actualNode), i5)) {
		printf("Problème 13\n");
	}

	actualNode = tree_find_node(get_root(arbreComplet), get_tree_node_key(node6), intSmallerThan);
	if(!intEqualTo(get_tree_node_key(actualNode), i6)) {
		printf("Problème 14\n");
	}

	actualNode = tree_find_node(get_root(arbreComplet), get_tree_node_key(node7), intSmallerThan);
	if(!intEqualTo(get_tree_node_key(actualNode), i7)) {
		printf("Problème 15\n");
	}

	actualNode = tree_find_node(get_root(arbreComplet), get_tree_node_key(node8), intSmallerThan);
	if(!intEqualTo(get_tree_node_key(actualNode), i8)) {
		printf("Problème 16\n");
	}

	struct tree_node_t* node9 = create_tree_node(i9,i9);

	actualNode = tree_find_node(get_root(arbreComplet), get_tree_node_key(node9), intSmallerThan);

	if(actualNode != NULL) {
		printf("Problème 17\n");
	}


	delete_tree(tree, freeInt, NULL);
	delete_tree(arbreComplet, freeInt, NULL);
}

void test_tree_find_predecessor () {
	struct tree_t* tree = new_tree();
	int* i1 = malloc(sizeof(int));
	int* i2 = malloc(sizeof(int));
	int* i3 = malloc(sizeof(int));

	*i1 = 13;
	*i2 = 9;
	*i3 = 22;

	//Cas arbre à 1 élément


	tree_insert(tree, i1,i1,intSmallerThan);

	struct tree_node_t* actual = tree_find_predecessor(get_root(tree),i1,intSmallerThan);

	if(actual != NULL) {
		printf("Problème 1\n");
	}

	//Cas arbre avec fils gauche

	//Predecesseur de 13

	tree_insert(tree,i2,i2,intSmallerThan);

	actual = tree_find_predecessor(get_root(tree), i1,intSmallerThan);
	if(!intEqualTo(get_tree_node_key(actual), i2)) {
		printf("Problème 2\n");
	}

	//Predecesseur de 9


	actual = tree_find_predecessor(get_root(tree),i2,intSmallerThan);
	if(actual != NULL) {

		printf("Problème 3\n");
	}

	//Cas avec arbre fils droit
	set_left(get_root(tree), NULL);
	tree_insert(tree,i3,i3, intSmallerThan);

	//Prédecesseur de 13


	actual = tree_find_predecessor(get_root(tree), i1, intSmallerThan);
	if(actual != NULL) {
		printf("Problème 4\n");
	}

	//Prédecesseur de 22


	actual = tree_find_predecessor(get_root(tree), i3, intSmallerThan);;

	if(!intEqualTo(i1, get_tree_node_key(actual))) {
		printf("Problème 5\n");
	}

	//Arbre avec fils gauche + fils droit
	tree_insert(tree, i2,i2, intSmallerThan);

	//Prédecesseur de 13


	actual = tree_find_predecessor(get_root(tree), i1, intSmallerThan);
	if(!intEqualTo(i2, get_tree_node_key(actual))) {
		printf("Problème 6\n");
	}

	//Prédecessuer de 9

	actual = tree_find_predecessor(get_root(tree), i2, intSmallerThan);
	if(actual != NULL) {
		printf("Problème 7\n");
	}

	//Prédecesseur de 22

	actual = tree_find_predecessor(get_root(tree),i3,intSmallerThan);
	if(!intEqualTo(i1, get_tree_node_key(actual))) {
		printf("Problème 8\n");
	}

	//Test avec arbre du cours complet

	struct tree_t* arbreComplet = arbre_cours();

	int* i4 = malloc(sizeof(int));
	int* i5 = malloc(sizeof(int));
	int* i6 = malloc(sizeof(int));
	int* i7 = malloc(sizeof(int));
	int* i8 = malloc(sizeof(int));

	*i4 = 4;
	*i5 = 17;
	*i6 = 31;
	*i7 = 1;
	*i8 = 6;

	//Pred(13) = 9

	actual = tree_find_predecessor(get_root(arbreComplet), i1, intSmallerThan);
	if(!intEqualTo(i2, get_tree_node_key(actual))) {
		printf("Problème 9\n");
	}

	//Pred(9) = 6

	actual = tree_find_predecessor(get_root(arbreComplet), i2, intSmallerThan);
	if(!intEqualTo(i8, get_tree_node_key(actual))) {
		printf("Problème 10\n");
	}

	//Pred(22) = 17


	actual = tree_find_predecessor(get_root(arbreComplet), i3, intSmallerThan);
	if(!intEqualTo(i5,get_tree_node_key(actual))) {
		printf("Problème 11\n");
	}

	//Pred(4) = 1

	actual = tree_find_predecessor(get_root(arbreComplet), i4, intSmallerThan);
	if(!intEqualTo(i7,get_tree_node_key(actual))) {
		printf("Problème 12\n");
	}

	//Pred(17) = 13

	actual = tree_find_predecessor(get_root(arbreComplet), i5, intSmallerThan);
	if(!intEqualTo(i1, get_tree_node_key(actual))) {
		printf("Problème 13\n");
	}

	//Pred(31) = 22

	actual = tree_find_predecessor(get_root(arbreComplet), i6, intSmallerThan);
	if(!intEqualTo(i3,get_tree_node_key(actual))) {
		printf("Problème 14\n");
	}

	//Pred(1) = NULL

	actual = tree_find_predecessor(get_root(arbreComplet), i7, intSmallerThan);
	if(actual != NULL) {
		printf("Problème 15\n");
	}

	//Pred(6) = 4

	actual = tree_find_predecessor(get_root(arbreComplet), i8, intSmallerThan);
	if(!intEqualTo(i4,get_tree_node_key(actual))) {
		printf("Problème 16\n");
	}

	delete_tree(tree, freeInt, NULL);
	delete_tree(arbreComplet, freeInt, NULL);

}

void test_remove_tree() {
	//construction des noeuds pour faire l'arbre attendu
	struct tree_t* tree_expected = new_tree();
	int* i1 = (int*)malloc(sizeof(int));
	int* i2 = (int*)malloc(sizeof(int));
	int* i3 = (int*)malloc(sizeof(int));
	int* i4 = (int*)malloc(sizeof(int));
	int* i5 = (int*)malloc(sizeof(int));
	int* i6 = (int*)malloc(sizeof(int));
	int* i7 = (int*)malloc(sizeof(int));
	int* i8 = (int*)malloc(sizeof(int));

	*i1 = 13;
	*i2 = 9;
	*i3 = 22;
	*i4 = 4;
	*i5 = 17;
	*i6 = 31;
	*i7 = 1;
	*i8 = 6;

	struct tree_node_t *node1 = create_tree_node(i1,i1);
	struct tree_node_t *node2 = create_tree_node(i2,i2);
	struct tree_node_t *node3 = create_tree_node(i3,i3);
	struct tree_node_t *node4 = create_tree_node(i4,i4);
	struct tree_node_t *node5 = create_tree_node(i5,i5);
	struct tree_node_t *node6 = create_tree_node(i6,i6);
	struct tree_node_t *node7 = create_tree_node(i7,i7);
	struct tree_node_t *node8 = create_tree_node(i8,i8);

	//arbre complet fourni à la fonction remove_tree_node
	struct tree_t* tree_complet = arbre_cours();

	//cas 1: le noeud à supprimer est une feuille (noeud avec clé i8=6)
	tree_expected->size=7;
	set_root(tree_expected,node1);

	set_left(node1,node2);
	set_right(node1,node3);
	set_left(node2,node4);
	set_left(node3,node5);
	set_right(node3,node6);
	set_left(node4,node7);

	/*view_tree(tree_expected,viewInt, viewInt);
	printf("\n");
	*/

	tree_remove(tree_complet, i8, intSmallerThan);

	/*view_tree(tree_complet,viewInt, viewInt);
	printf("\n");
	*/

	if(!compare_tree(tree_complet, tree_expected,intSmallerThan,intSmallerThan)) {
		printf("problème 1: suppression d'une feuille \n");
	}

	//cas 2: le noeud à supprimer a un seul fils (noeud avec clé i2=9)

	set_left(node1,node4);
	set_right(node4, node8);

	/*view_tree(tree_expected,viewInt, viewInt);
	printf("\n");*/


	tree_complet=arbre_cours();


	tree_remove(tree_complet, i2, intSmallerThan);

	/*view_tree(tree_complet,viewInt, viewInt);
	printf("\n");*/


	if(!compare_tree(tree_complet, tree_expected,intSmallerThan,intSmallerThan)) {
		printf("problème 2: suppression d'un noeud avec un seul fils. \n");
	}


	//cas 3: le noeud à supprimer a deux fils (noeud avec clé i1=13)

	set_tree_node_key(node1,i5);
	set_tree_node_data(node1,i5);
	set_left(node1,node2);
	set_left(node3,NULL);

	/*view_tree(tree_expected,viewInt, viewInt);
	printf("\n");*/

	tree_complet=arbre_cours();

	tree_remove(tree_complet, i1, intSmallerThan);

	/*view_tree(tree_complet, viewInt, viewInt);
	printf("\n");*/

	if(!compare_tree(tree_complet,tree_expected,intSmallerThan,intSmallerThan)) {
		printf("problème 3:suppression d'un noeud avec 2 fils (racine) \n ");
	}

	delete_tree(tree_expected,freeInt, NULL);
	delete_tree(tree_complet,freeInt, NULL);
}

struct list_t* list_segments() {
	//construction d'une liste avec les 3 premiers sef=gments de input.txt
	struct list_t *list=new_list();
	//construction du segment 1
	struct Point *A=new_point(new_entier(1),new_entier(1));
	struct Point *B=new_point(new_entier(4),new_entier(4));
	struct Segment *s1=new_segment(A,B);

	//construction du segment 2
	struct Point *C=new_point(new_entier(1),new_entier(5));
	struct Point *D=new_point(new_entier(4),new_entier(2));
	struct Segment *s2=new_segment(C,D);

	//construction du segment 3
	struct Point *E=new_point(new_entier(5),new_entier(5));
	struct Point *F=new_point(new_entier(6),new_entier(0));
	struct Segment *s3=new_segment(E,F);

	list_insert_last(list,s1);
	list_insert_last(list,s2);
	list_insert_last(list,s3);

	return list;

}
//fonction precedes_event donné à compare_tree pour comparer les data
int precedes_event(const void *A,const void *B) {
	return get_event_type(A)<get_event_type(B)
	&& point_precedes(get_event_point(A),get_event_point(B));
}
//fonction pour affichage event (on décide d'afficher juste le type)
void print_event(const void *A) {
	printf("%d",get_event_type(A));
}

void delete_event(struct Event *event) {
	free(get_event_point(event));
	if(get_event_segment1(event)!=NULL)
		free_segment(get_event_segment1(event));
	if(get_event_segment2(event)!=NULL)
		free_segment(get_event_segment2(event));

}

void test_initialize_events() {
	struct list_t *segments=list_segments();

	struct tree_t *tree_got=t_initialize_events(segments);
	struct tree_t *tree_expected=new_tree();
	struct Point *A=new_point(new_entier(1),new_entier(1));
	struct Point *B=new_point(new_entier(4),new_entier(4));
	struct Point *C=new_point(new_entier(1),new_entier(5));
	struct Point *D=new_point(new_entier(4),new_entier(2));
	struct Point *E=new_point(new_entier(5),new_entier(5));
	struct Point *F=new_point(new_entier(6),new_entier(0));

	struct Segment *s1=new_segment(A,B);
	struct Segment *s2=new_segment(C,D);
	struct Segment *s3=new_segment(E,F);

	//nodes s1
	struct tree_node_t * nA=create_tree_node(A,new_event(1,A,s1,NULL));
	struct tree_node_t * nB=create_tree_node(B,new_event(2,B,s1,NULL));
	//nodes s2
	struct tree_node_t * nC=create_tree_node(C,new_event(1,C,s2,NULL));
	struct tree_node_t* nD=create_tree_node(D,new_event(2,D,s2,NULL));
	//nodes s3
	struct tree_node_t * nE=create_tree_node(E,new_event(1,E,s3,NULL));
	struct tree_node_t * nF=create_tree_node(F,new_event(2,F,s3,NULL));


	//création de l'arbre attendu
	set_left(nA,nC);
	set_right(nA,nB);
	set_right(nB,nD);
	set_right(nD,nE);
	set_right(nE,nF);
	set_root(tree_expected,nA);
	tree_expected->size=6;

	view_tree(tree_expected,print_point,print_event);
	printf("\n");
	view_tree(tree_got,print_point,print_event);
	printf("\n");


	if(compare_tree(tree_expected,tree_got,point_precedes,precedes_event)!=1) {
		printf("problème \n");
	}

	free_segment(s1);
	free_segment(s2);
	free_segment(s3);
	delete_list(segments,free_segment);
	delete_tree_node(nA,NULL, free);


}



void test_test_and_set_intersection() {
	struct list_t* segments = list_segments();

	struct tree_t* events = t_initialize_events(segments);
	struct tree_t* expected_events = t_initialize_events(segments);

	struct list_t* intersections = new_list();
	struct Event* e1 = (struct Event*)tree_find_min(get_root(events))->data;
	struct Event* e2 = (struct Event*)get_tree_node_data(tree_find_successor(get_root(events), get_event_point(e1), point_precedes));

	test_and_set_intersection_for_test(e1->s1, e2->s1, e2, events,intersections);

	struct Point* expectedIntersectionsPoint[1];

	expectedIntersectionsPoint[0] = get_intersection_point(e1->s1,e2->s1);


	struct Event* expectedIntersectionEvent = new_event(0,expectedIntersectionsPoint[0],get_event_segment1(e1), get_event_segment1(e2));

	tree_insert(expected_events, expectedIntersectionsPoint[0],  expectedIntersectionEvent,point_precedes);

	if(!compare_list_point(intersections, expectedIntersectionsPoint, 1) || !compare_tree(events,expected_events,point_precedes, precedes_event)) {
		printf("Problème 1");
	}

	delete_list(segments,free_segment);
	delete_tree(events,NULL, NULL);
	delete_tree(expected_events,NULL, NULL);
	free(e1);
	free(e2);
}

void test_handle_intersection_event() {
	struct Point *A=new_point(new_entier(1),new_entier(1));
	struct Point *B=new_point(new_entier(4),new_entier(4));
	struct Point *C=new_point(new_entier(1),new_entier(5));
	struct Point *D=new_point(new_entier(4),new_entier(2));

	struct Segment *s1=new_segment(A,B);
	struct Segment *s2=new_segment(C,D);

	struct list_t *segments=list_segments();
	struct tree_t *tree_init=t_initialize_events(segments);
	/*view_tree(tree_init,print_point,print_event);
	printf("\n");*/

	struct list_t *status=new_list();
	list_insert_last(status,s2);
	list_insert_last(status,s1);

	tree_remove(tree_init,C,point_precedes);
	tree_remove(tree_init,A,point_precedes);
	//view_tree(tree_init,print_point,print_event);

	struct Event *event=new_event(0,new_point(new_entier(3), new_entier(3)),s1,s2);

	struct list_t *intersections=new_list();
	list_insert_last(intersections,new_point(new_entier(3),new_entier(3)));

	t_handle_intersection_event(event, status, tree_init, intersections);
	//view_list(status, print_segment);
	void *expected_status[2];
	expected_status[0]=s1;
	expected_status[1]=s2;
	//view_list(status, print_segment);
	if(compare_lists(status,expected_status,2)!=1) {
		printf("probleme 1\n");
	}

	struct Point *expected_intersections[1];
	expected_intersections[0]=new_point(new_entier(3),new_entier(3));


	if(compare_list_point(intersections,expected_intersections,1)!=1) {
		printf("probleme 2\n");
	}

	free_segment(s1);
	free_segment(s2);
	delete_list(segments,free_segment);
	free(status);
	delete_list(intersections,free);
	free(event);
}


void test_handle_end_event() {
	struct Point *A=new_point(new_entier(1),new_entier(1));
	struct Point *B=new_point(new_entier(4),new_entier(4));
	struct Point *C=new_point(new_entier(1),new_entier(5));
	struct Point *D=new_point(new_entier(4),new_entier(2));
	struct Point *E=new_point(new_entier(5),new_entier(5));
	struct Point *F=new_point(new_entier(6),new_entier(0));

	struct Segment *s1=new_segment(A,B);
	struct Segment *s2=new_segment(C,D);
	struct Segment *s3=new_segment(E,F);

	struct list_t *segments=list_segments();
	struct tree_t *tree_init=t_initialize_events(segments);


	struct list_t *status=new_list();
	list_insert_last(status,s1);
	list_insert_last(status,s2);

	tree_remove(tree_init,C,point_precedes);
	tree_remove(tree_init,A,point_precedes);
	tree_remove(tree_init,B,point_precedes);

	//test évènement fin de s1
	struct Event *event=new_event(2,new_point(new_entier(4), new_entier(4)),s1,NULL);

	struct list_t *intersections=new_list();
	list_insert_last(intersections,new_point(new_entier(3),new_entier(3)));

	t_handle_end_event(event, status, tree_init, intersections);

	void *expected_status_1[1];
	expected_status_1[0]=s2;


	if(compare_lists(status,expected_status_1,1)!=1) {
		printf("probleme 1\n");
	}

	struct Point *expected_intersections[1];
	expected_intersections[0]=new_point(new_entier(3),new_entier(3));

	if(compare_list_point(intersections,expected_intersections,1)!=1) {
		printf("probleme 2\n");
	}

	//test évènment fin de s2

	event=new_event(2,new_point(new_entier(4), new_entier(2)),s2,NULL);

	tree_remove(tree_init,D,point_precedes);

	t_handle_end_event(event, status, tree_init, intersections);

	void *expected_status_2[1];

	if(compare_lists(status,expected_status_2,0)!=1) {
		printf("probleme 3\n");
	}


	if(compare_list_point(intersections,expected_intersections,1)!=1) {
		printf("probleme 4\n");
	}

	//test évènment fin de s3

	list_insert_first(status, s3);

	event=new_event(2,new_point(new_entier(6), new_entier(0)),s3,NULL);

	tree_remove(tree_init,E,point_precedes);
	tree_remove(tree_init,F, point_precedes);

	t_handle_end_event(event, status, tree_init, intersections);


	void *expected_status_3[1];


	if(compare_lists(status,expected_status_3,0)!=1) {
		printf("probleme 5\n");
	}


	if(compare_list_point(intersections,expected_intersections,1)!=1) {
		printf("probleme 6\n");
	}

	delete_list(segments,free_segment);
	delete_tree(tree_init,free,NULL);
	delete_list(intersections,free);
	delete_list(status, free_segment);
	free(event);

}

void test_handle_begin_event() {

	struct list_t* segments = list_segments();
	struct tree_t* events = t_initialize_events(segments);

	struct list_t* status = new_list();
	struct list_t* intersections = new_list();

	//Evènement début s2
	struct Event* e = (struct Event*)get_tree_node_data(tree_find_min(get_root(events)));
	tree_remove(events,get_event_point(e), point_precedes);

	handle_begin_event_for_test(e, status, events, intersections);

	struct Segment* expectedStatus[2];
	expectedStatus[0] = get_event_segment1(e);

	struct Point* expectedIntersections[1];



	int statusEgaux = compare_lists(status, (void*)expectedStatus, 1);
	int intersectionsEgaux = compare_list_point(intersections,expectedIntersections, 0);

	if(!statusEgaux || !intersectionsEgaux) {
		printf("Problème 1\n");
	}



	//Evènement début s1

	e = (struct Event*) get_tree_node_data(tree_find_min(get_root(events)));
	tree_remove(events,get_event_point(e), point_precedes);
	expectedStatus[1] = get_event_segment1(e);

	expectedIntersections[0] = get_intersection_point(expectedStatus[0], expectedStatus[1]);

	handle_begin_event_for_test(e, status, events, intersections);

	statusEgaux = compare_lists(status, (void*)expectedStatus, 2);
	intersectionsEgaux = compare_list_point(intersections,expectedIntersections, 1);

	if(!statusEgaux || !intersectionsEgaux) {
		printf("Problème 2\n");
	}



	//Cas intersection qu'on ne test pas
	e = (struct Event*) get_tree_node_data(tree_find_min(get_root(events)));
	tree_remove(events,get_event_point(e), point_precedes);

	//Echange entre s2 et s1
	list_swap_nodes_data(get_list_head(status), get_list_tail(status));

	//Cas de fin s1 qu'on ne test pas
	e = (struct Event*) get_tree_node_data(tree_find_min(get_root(events)));
	tree_remove(events,get_event_point(e), point_precedes);

	list_remove_first(status);

	//Cas de fin de s2 qu'on ne teste pas
	e = (struct Event*) get_tree_node_data(tree_find_min(get_root(events)));
	tree_remove(events,get_event_point(e), point_precedes);

	list_remove_first(status);

	//début s3

	e = (struct Event*) get_tree_node_data(tree_find_min(get_root(events)));
	tree_remove(events,get_event_point(e), point_precedes);

	expectedStatus[0] = get_event_segment1(e);

	handle_begin_event_for_test(e, status, events, intersections);

	statusEgaux = compare_lists(status, (void*)expectedStatus, 1);
	intersectionsEgaux = compare_list_point(intersections,expectedIntersections, 1);

	if(!statusEgaux || !intersectionsEgaux) {
		printf("Problème 3\n");
	}

	delete_list(segments, free_segment);
	free(events);
	delete_list(intersections, free);
	free(status);
}

void test_algo_bentley_ottmann() {
	struct Point* expectedIntersections[6];

	expectedIntersections[0] = new_point(new_fraction(-1,5),new_fraction(16,5));
	expectedIntersections[1] = new_point(new_fraction(8,13),new_fraction(31,13));
	expectedIntersections[2] = new_point(new_fraction(3,2),new_fraction(3,2));
	expectedIntersections[3] = new_point(new_fraction(40,19),new_fraction(40,19));
	expectedIntersections[4] = new_point(new_entier(3),new_entier(3));
	expectedIntersections[5] = new_point(new_fraction(40,7), new_fraction(10,7));


	struct list_t* segments = load_segments("./data/input");
	/*view_list(segments, print_segment);
	printf("\n");*/
	struct list_t* actualIntersections = BentleyOttmann(segments);
	//view_list(actualIntersections, print_point);
	if(!compare_list_point(actualIntersections,expectedIntersections,6)) {
		printf("Problème\n");
	}

	delete_list(segments, free_segment);
	delete_list(actualIntersections, free);


}

void test_list() {
	printf("\n");
	printf("=============================================== \n");
	printf("-------------------Test de list_t:------------- \n");
	printf("Test de new_list et get_list_size : %d \n", test_new_list());
	printf("Test de get_list_head : %d \n", test_get_list_head());
	printf("Test de increase_list_size : %d \n", test_increase_list_size());
	printf("Test de list_insert_first (affiche problème) : \n");
	test_list_insert_first();
	printf("Test de list_insert_last (affiche problème) : \n");
	test_list_insert_last();
	printf("Test de list_remove_first (affiche problème) : \n");
	test_list_remove_first();
	printf("Test de list_find_node (affiche problème): \n");
	test_list_find_node();
	printf("Test de list_remove_last (affiche problème) : \n");
	printf("Test de view_list : \n");
	test_view_list();
	printf("Test de decrease_list_size : %d \n", test_decrease_list_size());
	printf("Test de list_insert_after (affiche problème): \n");
	test_list_insert_after();
	printf("Test de list_remove_node (affiche problème) : \n");
	printf("Test de set_list_size : %d\n", test_set_list_size());
	test_list_remove_node();
	printf("Test de list_swap_nodes_data (affiche problème) : \n");
	test_list_swap_nodes_data();
}

void test_geometry() {
	printf("=============================================== \n");
	printf("-------------------Test de geometry:------------- \n");
	printf("Test print point : :\n");
	test_print_point();
	printf("Test print segment : \n");
	test_print_segment();
	printf("Test get_intersection_point (affiche problème) : \n");
	test_get_intersection_point();
	printf("Test point_precedes (affiche problème) : \n");
	test_point_precedes();
	printf("Test segment_precedes (affiche problème) : \n");
	test_segment_precedes();
}

void test_fichier() {
	printf("================================================== \n");
	printf("------------------Test gestion fichier---------------- : \n");
	printf("Test load_segments \n");
	test_load_segments();
	printf("Test save_intersections (affiche probleme) \n");
	test_save_intersections();
}
void test_algo_glouton(){
	printf("================================================== \n");
	printf("------------------Test algorithme glouton---------------- : \n");
	printf("test all pairs : %d\n", test_all_pairs());
}

void test_tree_t() {
	printf("\n");
	printf("================================================== \n");
	printf("------------------Test tree_t---------------- : \n");

	//test de compare tree
	printf("test de la fonction compare tree (affiche problème) : \n");
	test_compare_tree();
	printf("test de l'affichage : \n");
	test_view_tree();
	printf("test de insert_tree (affiche problème) : \n");
	printf("test de tree_find_min (affiche problème) : \n");
	test_find_min();

	printf("test de tree_find_max (affiche problème) : \n");
	test_find_max();
	printf("test de tree_find_node (affiche problème) : \n");
	test_tree_find_node();

	printf("test de tree_find_successor (affiche problème) : \n");
	test_tree_find_successor();

	printf("test de tree_find_predecessor (affiche problème) : \n");
	test_tree_find_predecessor();

	printf("test de tree_remove (affiche problème) :\n");
	test_remove_tree();
}


void test_algo_BentleyOttmann() {
	printf("\n");
	printf("==================================================== \n");
	printf("------------------Bentley & Ottmann---------------- : \n");
	printf("test de initialize_events (affiche problème): \n");
	test_initialize_events();
	printf("test de handle_intersection_event (affiche problème): \n");
	test_handle_intersection_event();
	printf("test de test_and_set_intersection (afficeh problème) : \n");
	test_test_and_set_intersection();
	printf("test de handle_begin_event (affiche problème) : \n");
	test_handle_begin_event();
	printf("test de handle_end_event (affiche problème) : \n");
	test_handle_end_event();
	printf("test de BentleyOttmann (affiche problème) : \n");
	test_algo_bentley_ottmann();
}


int main(){
	test_rational();
	test_list();
	test_geometry();
	test_fichier();
	test_algo_glouton();
	test_tree_t();
	test_algo_BentleyOttmann();
	return 0;
}