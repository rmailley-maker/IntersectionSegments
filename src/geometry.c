#include "geometry.h"

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "rational.h"
#include "util.h"
//Thomas
struct Point * new_point(struct Rational x, struct Rational y) {
	struct Point * p = (struct Point*)malloc(sizeof(struct Point));
	if(p == NULL) {
		return NULL;
	}
	set_x(p,x);
	set_y(p,y);
	return p;
}

//Thomas
struct Rational get_x(const struct Point * p) {
	assert(p);

	return p->x;
}

//Thomas
struct Rational get_y(const struct Point * p) {
	assert(p);
	return p->y;
}

//Rudy
void set_x(struct Point * p, struct Rational new_x) {
	assert(p);
	p->x=new_x;
}


//Rudy
void set_y(struct Point * p, struct Rational new_y) {
	assert(p);
	p->y=new_y;
}

//Rudy
void print_point(const void * p) {
	assert(p);
	printf("(");
	print_rational(get_x(p));
	printf(", ");
	print_rational(get_y(p));
	printf(")");

}

//Rudy
struct Segment * new_segment(struct Point * endpoint1, struct Point * endpoint2) {
	struct Segment * s = (struct Segment*)malloc(sizeof(struct Segment));
	if(s == NULL) {
		return NULL;
	}
	s->endpoint1 = endpoint1;
	s->endpoint2 = endpoint2;
	return s;
}

//Thomas
void free_segment(void * s) {
	assert(s);
	free(get_endpoint1((struct Segment*)s));
	free(get_endpoint2((struct Segment*)s));
	free(s);
}
//Rudy
struct Point * get_endpoint1(const struct Segment * s) {
	assert(s);
	return s->endpoint1;
}
//Rudy
struct Point * get_endpoint2(const struct Segment * s) {
	assert(s);
	return s->endpoint2;
}
//Thomas
void set_endpoint1(struct Segment * s, struct Point * new_endpoint) {
	assert(s);
	assert(new_endpoint);
	s->endpoint1 = new_endpoint;
}
//Thomas
void set_endpoint2(struct Segment * s, struct Point * new_endpoint) {
	assert(s);
	assert(new_endpoint);
	s->endpoint2 = new_endpoint;
}
//Thomas
void print_segment(const void * s) {
	assert(s);
	const struct Segment * segment = (const struct Segment*)s;
	printf("[");
	print_point(get_endpoint1(segment));
	printf(";");
	print_point(get_endpoint2(segment));
	printf("]");
}
//Thomas
int point_precedes(const void * p1, const void * p2) {
	assert(p1);
	assert(p2);
	return lt(get_x(p1), get_x(p2)) || (eq(get_x(p1),get_x(p2)) && gt(get_y(p1),get_y(p2)));
}

/*fonction rajoutée par Rudy qui permet de calculer le paramètre
 *dans l'équation paramétrique du segment sachant l'abscisse du
 *point d'intersection*/

struct Rational find_parameter(const struct Segment * s, struct Rational x0) {
	assert(s);
	struct Point *p1=get_endpoint1(s);
	struct Point *p2=get_endpoint2(s);
	struct Rational x1=get_x(p1);
	struct Rational x2=get_x(p2);

	struct Rational num=rsub(x0,x1);
	struct Rational den=rsub(x2,x1);

	return rdiv(num,den);
}
/*fonction rajoutée par Rudy qui calcule l'ordonné du point d'intersection
 *entre s et la droite x=x0. Cette fonction utlise find_parameter.
 */
struct Rational calculate_ordinate(const struct Segment * s, struct Rational x0) {
	assert(s);
	struct Point *p1=get_endpoint1(s);
	struct Point *p2=get_endpoint2(s);
	struct Rational y1=get_y(p1);
	struct Rational y2=get_y(p2);

	struct Rational t=find_parameter(s, x0);

	struct Rational sub=rsub(y2,y1);
	struct Rational mul=rmul(t,sub);

	return radd(y1,mul);
}
//Rudy
int segment_precedes(const struct Segment * s1, const struct Segment * s2, struct Rational x0) {
	assert(s1);
	assert(s2);
	assert(lte(rmin(get_x(get_endpoint1(s1)), get_x(get_endpoint2(s1))), x0) &&
		   lte(x0, rmax(get_x(get_endpoint1(s1)), get_x(get_endpoint2(s1)))));
	assert(lte(rmin(get_x(get_endpoint1(s2)), get_x(get_endpoint2(s2))), x0) &&
		   lte(x0, rmax(get_x(get_endpoint1(s2)), get_x(get_endpoint2(s2)))));
	//calcul de y1=ordonné du point d'intersection entre s1 et la droite x=x0

	struct Rational y1=calculate_ordinate(s1,x0);


	//calcul de y2=ordonné du point d'intersection entre s2 et la droite x=x0
	struct Rational y2=calculate_ordinate(s2,x0);


	//si y1==y2 alors x0+epsilon
	if(eq(y1,y2)) {
		struct Rational epsilon={1,10000000000000};
		struct Rational new_x0=radd(x0,epsilon);


		//calcul de y1=ordonné du point d'intersection entre s1 et la droite x=x0
		y1=calculate_ordinate(s1,new_x0);

		//calcul de y2=ordonné du point d'intersection entre s2 et la droite x=x0
		y2=calculate_ordinate(s2,new_x0);

		if(gt(y1,y2)) {
			return 1;
		}
		else {
			return 0;
		}
	}
	else if(gt(y1,y2)) {
		return 1;

	}
	else {
		return 0;
	}

}

/**
 * Vérifie l'orientation du point \p q par rapport au segment défini par les points \p p et \p r .
 *
 * @param[in] p
 * @param[in] q
 * @param[in] r
 * @return
 * 0 si les trois points sont colinéaires,
 * 1 si \p q se trouve dans le sens horaire (clockwise) par rapport au segment [\p p, \p r ],
 * -1 si \p q se trouve dans le sens anti-horaire (counterclockwise) par rapport au segment [\p p, \p r ].
 */
//Rudy
static int get_orientation(const struct Point * p, const struct Point * q, const struct Point * r) {
	assert(p);
	assert(q);
	assert(r);
	struct Rational val =
				rsub(
					rmul(
						rsub(get_y(q), get_y(p)),
						rsub(get_x(r), get_x(q))
						),
					rmul(
						rsub(get_x(q), get_x(p)),
						rsub(get_y(r), get_y(q))
						)
					);
	if (eq(val, (struct Rational) {0,1}))
		return 0;
	else if (gt(val, (struct Rational) {0,1}))
		return 1;
	else
		return -1;
}

/**
 * Vérifie si le point \p q est inclus dans le carré défini par les points \p p et \p r .
 * Si \p p , \p q , \p r sont colinéaires, alors \p q se trouve dans le segment [\p p, \p r ].
 *
 * Remarque : Si le point \p q se trouve dans le bord du carré défini par les points \p p et \p r ,
 * alors on considère que \p q est inclus dans le carré.
 *
 * @param[in] p
 * @param[in] q
 * @param[in] r
 * @return 1 si \p q est inclus dans le carré définit par les points \p p et \p r , sinon 0.
 */
//Thomas
static int is_included(const struct Point * p, const struct Point * q, const struct Point * r) {
	assert(p);
	assert(q);
	assert(r);
	if (lte(rmin(get_x(p), get_x(r)), get_x(q)) && lte(get_x(q), rmax(get_x(p), get_x(r))) &&
		lte(rmin(get_y(p), get_y(r)), get_y(q)) && lte(get_y(q), rmax(get_y(p), get_y(r))))
			return 1;
	return 0;
}
//Thomas
int do_intersect(const struct Segment * s1, const struct Segment * s2) {
	assert(s1);
	assert(s2);

	// Find the four orientations needed for general and special cases
	int o1 = get_orientation(get_endpoint1(s1), get_endpoint2(s1), get_endpoint1(s2));
	int o2 = get_orientation(get_endpoint1(s1), get_endpoint2(s1), get_endpoint2(s2));
	int o3 = get_orientation(get_endpoint1(s2), get_endpoint2(s2), get_endpoint1(s1));
	int o4 = get_orientation(get_endpoint1(s2), get_endpoint2(s2), get_endpoint2(s1));

	// General case
	if ((min(o1, o2) == -1 && max(o1, o2) == 1) && (min(o3, o4) == -1 && max(o3, o4) == 1)) return 1;

	// Special Cases
	// p1, q1 and p2 are co-linear and p2 lies on segment p1q1
	if (o1 == 0 && is_included(get_endpoint1(s1), get_endpoint1(s2), get_endpoint2(s1))) {
		return 2;
	}

	// p1, q1 and q2 are co-linear and q2 lies on segment p1q1
	if (o2 == 0 && is_included(get_endpoint1(s1), get_endpoint2(s2), get_endpoint2(s1))) {
		return 2;
	}

	// p2, q2 and p1 are co-linear and p1 lies on segment p2q2
	if (o3 == 0 && is_included(get_endpoint1(s2), get_endpoint1(s1), get_endpoint2(s2))) {
		return 2;
	}

	// p2, q2 and q1 are co-linear and q1 lies on segment p2q2
	if (o4 == 0 && is_included(get_endpoint1(s2), get_endpoint2(s1), get_endpoint2(s2))) {
		return 2;
	}

	return 0; // Doesn't fall in any of the above cases
}

struct Rational calculate_det(const struct Segment *s1, const struct Segment *s2) {
	struct Point* A = get_endpoint1(s1);
	struct Point* B = get_endpoint2(s1);
	struct Point* C = get_endpoint1(s2);
	struct Point* D = get_endpoint2(s2);

	struct Rational detLeftPart = rsub(get_x(B),get_x(A));//xB-xA
	detLeftPart = rmul(detLeftPart,rsub(get_y(C),get_y(D))); //(xB-xA)(yC-yD)

	struct Rational detRightPart = rsub(get_x(C),get_x(D)); //xC - xD
	detRightPart = rmul(detRightPart,rsub(get_y(B),get_y(A))); //(xC - xD)(yB-yA)

	return rsub(detLeftPart,detRightPart); //(xB-xA)(yC-yD) - (xC-xD)(yB-yA)
}

struct Rational calculate_t1(const struct Segment *s1, const struct Segment *s2, const struct Rational det) {
	struct Point* A = get_endpoint1(s1);
	struct Point* C = get_endpoint1(s2);
	struct Point* D = get_endpoint2(s2);

	struct Rational t1LeftPart = rsub(get_x(C),get_x(A)); //xC - xA
	t1LeftPart = rmul(t1LeftPart, rsub(get_y(C),get_y(D))); //(xC - xA)(yC - yD)

	struct Rational t1RightPart = rsub(get_x(C),get_x(D)); //xC- xD
	t1RightPart = rmul(t1RightPart, rsub(get_y(C),get_y(A)));

	return rdiv(rsub(t1LeftPart,t1RightPart), det);
}

//Thomas
struct Point * get_intersection_point(const struct Segment * s1, const struct Segment * s2) {
	assert(s1);
	assert(s2);
	int hasIntersectionPoint = do_intersect(s1, s2);
	if(hasIntersectionPoint == 0 || hasIntersectionPoint == 2) {
		return NULL;
	}

	struct Rational det = calculate_det(s1,s2);
	struct Rational t1 = calculate_t1(s1,s2,det);

	struct Rational newPointX = get_x(get_endpoint2(s1)); //xB
	newPointX = rsub(newPointX, get_x(get_endpoint1(s1))); //xB-xA
	newPointX = rmul(newPointX, t1); //t1(xB-xA)
	newPointX = radd(newPointX, get_x(get_endpoint1(s1))); //xA + t1(xB-xA)

	struct Rational newPointY = get_y(get_endpoint2(s1)); //yB
	newPointY = rsub(newPointY, get_y(get_endpoint1(s1))); //yB-yA
	newPointY = rmul(newPointY, t1); //t1(yB-yA)
	newPointY = radd(newPointY, get_y(get_endpoint1(s1))); //yA + t1(yB-yA)

	return new_point(newPointX,newPointY);


}

