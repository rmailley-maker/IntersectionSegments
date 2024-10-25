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
	r->numerator = new_numerator;
}

void set_denominator(struct Rational * r, long long new_denominator) {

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
		long long r=b;
		b=a%b;
		a=r;
	}
	return a;

}

void simplify(struct Rational * r) {
	long long simplifier = gcd(r->numerator, r->denominator);
	r->numerator /= simplifier;
	r->denominator /= simplifier;
}

int gt(struct Rational a, struct Rational b) {
	//TODO
}

int lt(struct Rational a, struct Rational b) {
	// TODO
}

int gte(struct Rational a, struct Rational b) {
	// TODO
}

int lte(struct Rational a, struct Rational b) {
	// TODO
}

int eq(struct Rational a, struct Rational b) {
	// TODO
}

int neq(struct Rational a, struct Rational b) {
	// TODO
}

// Pensez à simplifier le résultat.
struct Rational radd(struct Rational a, struct Rational b) {
	struct Rational r;
	set_denominator(&r, b.denominator*a.denominator);
	set_numerator(&r, b.numerator*a.denominator+a.numerator*b.denominator);
	simplify(&r);
	return r;
}

// Pensez à simplifier le résultat.
struct Rational rsub(struct Rational a, struct Rational b) {
	// TODO
}

// Pensez à simplifier le résultat.
struct Rational rmul(struct Rational a, struct Rational b) {
	struct Rational r;
	set_denominator(&r, b.denominator*a.denominator);
	set_numerator(&r,b.numerator*a.numerator);
	simplify(&r);
	return r;
}

// Pensez à simplifier le résultat.
struct Rational rdiv(struct Rational a, struct Rational b) {
	// TODO
}

struct Rational rmax(struct Rational a, struct Rational b) {
	// TODO
}

struct Rational rmin(struct Rational a, struct Rational b) {
	// TODO
}

void print_rational(struct Rational r) {
	if(r.denominator==1)
		printf("%lld\n", r.numerator);
	else
		printf("%lld/%lld\n", r.numerator, r.denominator);

}