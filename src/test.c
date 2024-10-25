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

static int testsimplify(struct Rational r, struct Rational expected) {
	simplify(&r);
	return r.numerator==expected.numerator && r.denominator==expected.denominator;
}

static int testmul(struct Rational r1, struct Rational r2, struct Rational expected) {
	struct Rational mul;
	mul=rmul(r1,r2);
	return mul.denominator==expected.denominator && mul.numerator==expected.numerator;
}

static int testadd(struct Rational r1, struct Rational r2, struct Rational expected) {
	struct Rational add;
	add=radd(r1,r2);
	return add.denominator==expected.denominator && add.numerator==expected.numerator;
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

	struct Rational r = {6,3};
	struct Rational expected = {2,1};
	printf("test simplify 6/3 = 2 : %d", testsimplify(r,expected));

	r.numerator=2;
	r.denominator=3;
	expected.numerator = 2;
	expected.denominator = 3;
	printf("test simplify 2/3 = 2/3 : %d", testsimplify(r,expected));

	r.numerator = 4;
	r.denominator = 6;
	expected.numerator = 2;
	expected.denominator = 3;
	printf("test simplify 4/6 = 2/3 : %d", testsimplify(r,expected));

	r.numerator = 0;
	r.denominator = 1;
	expected.numerator = 0;
	expected.denominator=1;
	printf("test simplify 0/1 = 0/1 : %d", testsimplify(r,expected));

	r.numerator = 3;
	r.denominator = 0;
	expected.numerator = 1;
	expected.denominator = 0;
	printf("test simplify 3/0 = 1/0 : %d", testsimplify(r,expected));

	r.numerator = 2024;
	r.denominator = 4;
	expected.numerator = 506;
	expected.denominator = 1;
	printf("test simplify 2024/4 = 506/1 : %d", testsimplify(r,expected));


	struct Rational r2;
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
	expected.numerator = -1;
	expected.denominator = -6;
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

}


int main() {
	test_rational();
	return 0;
}