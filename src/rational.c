#include "rational.h"

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "util.h"

long long get_numerator(struct Rational r) {
	return r.numerator;
}

long long get_denominator(struct Rational r) {
	return r.denominator;
}

void set_numerator(struct Rational * r, long long new_numerator) {
	assert(r);
	r->numerator = new_numerator;
}

void set_denominator(struct Rational * r, long long new_denominator) {
	assert(r);
	r->denominator = new_denominator;
}



/**
 * Restitue le Plus Grand Diviseur Commun de \p a et \p b .
 *
 * @param[in] a
 * @param[in] b
 * @return PGCD(a,b)
 */
static long long gcd(long long a, long long b) {
	if(a<0)
		a=-a;
	if(b<0)
		b=-b;

	while(b!=0) {
		const long long r=b;
		b=a%b;
		a=r;
	}
	return a;

}

void simplify(struct Rational * r) {
	assert(r);
	/*if(get_denominator(*r) == 0) {
		ShowMessage("Erreur : division par 0 interdite", 1);
	}*/
	const long long simplifier = gcd(get_numerator(*r), get_denominator(*r));
	const long long new_numerator=get_numerator(*r)/simplifier;
	const long long new_denominator=get_denominator(*r)/simplifier;
	set_numerator(r,new_numerator);
	set_denominator(r,new_denominator);

	if(get_denominator(*r)< 0) {
		set_numerator(r,-get_numerator(*r));
		set_denominator(r,-get_denominator(*r));
	}
}
// à faire
int gt(struct Rational a, struct Rational b) {
	return(get_numerator(a)*get_denominator(b)>get_numerator(b)*get_denominator(a));
}

int lt(struct Rational a, struct Rational b) {
	return get_numerator(rsub(a,b)) < 0;
}

//à faire
int gte(struct Rational a, struct Rational b) {
	return(get_numerator(a)*get_denominator(b)>=get_numerator(b)*get_denominator(a));
}

int lte(struct Rational a, struct Rational b) {
	return get_numerator(rsub(a,b)) <= 0;
}

//à faire
int eq(struct Rational a, struct Rational b) {
	return get_numerator(a)*get_denominator(b)==get_numerator(b)*get_denominator(a);

}

// à faire
int neq(struct Rational a, struct Rational b) {
	return !(eq(a,b));
}

// Pensez à simplifier le résultat.
struct Rational radd(struct Rational a, struct Rational b) {
	struct Rational r={1,1};
	set_numerator(&r, get_numerator(b)*get_denominator(a)+get_numerator(a)*get_denominator(b));
	set_denominator(&r, get_denominator(b)*get_denominator(a));
	simplify(&r);
	return r;
}

// Pensez à simplifier le résultat.
struct Rational rsub(struct Rational a, struct Rational b) {
	long long newNum = get_numerator(a) * get_denominator(b) - get_denominator(a) * get_numerator(b);
	long long newDen = get_denominator(a)*get_denominator(b);
	struct Rational res = {newNum,newDen};
	simplify(&res);
	return res;
}

// Pensez à simplifier le résultat.
struct Rational rmul(struct Rational a, struct Rational b) {
	struct Rational r={1,1};
	set_numerator(&r,get_numerator(b)*get_numerator(a));
	set_denominator(&r, get_denominator(b)*get_denominator(a));
	simplify(&r);
	return r;
}

struct Rational inverse(struct Rational a) {
	struct Rational res = {get_denominator(a),get_numerator(a)};
	simplify(&res);
	return res;
}

// Pensez à simplifier le résultat.
struct Rational rdiv(struct Rational a, struct Rational b) {
	return rmul(a,inverse(b));
}

//à faire
struct Rational rmax(struct Rational a, struct Rational b) {
	if(gte(a,b))
		return a;
	else
		return b;
}

// à faire
struct Rational rmin(struct Rational a, struct Rational b) {
	if(lte(a,b))
		return a;
	else
		return b;
}

void print_rational(struct Rational r) {
	if(get_denominator(r)==1)
		printf("%lld", get_numerator(r));
	else
		printf("%lld/%lld", get_numerator(r), get_denominator(r));

}