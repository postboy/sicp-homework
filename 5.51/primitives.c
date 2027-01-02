#include "common.h"
#include <string.h>

typedef lelt *(*callback_0_elts)(void);

lelt *apply_0(callback_0_elts func, lelt *args)
{
	ensure(!args);
	return func();
}

lelt *apply_1(callback_list func, lelt *args)
{
	lelt *first = car(args);
	ensure(first);
	ensure(!cdr(args));
	return func(first);
}

typedef lelt *(*callback_2_elts)(lelt *, lelt *);

lelt *apply_2(callback_2_elts func, lelt *args)
{
	lelt *first = car(args);
	ensure(first);
	lelt *second = cadr(args);
	ensure(!cddr(args));
	return func(first, second);
}

// todo more general and effective apply because this is ugly
lelt *apply_primitive_procedure(lelt *proc, lelt *args)
{
	ensure(proc);
	ensure(proc->func.callback);
	switch (proc->func.variant) {
	case no_args:
		return apply_0(proc->func.callback, args);
	case one_arg:
		return apply_1(proc->func.callback, args);
	case two_args:
		return apply_2(proc->func.callback, args);
	case call_directly: {
		callback_list func = (callback_list)proc->func.callback;
		return func(args);
	}
	default:
		ensure(false); // error
		return empty_list;
	}
}

lelt *set_car(lelt *e, lelt *val)
{
	ensure(is_pair(e));
	ensure(val);
	e->pair.car = val;
	return e;
}

lelt *set_cdr(lelt *e, lelt *val)
{
	ensure(is_pair(e));
	ensure(val);
	e->pair.cdr = val;
	return e;
}

lelt *cons(lelt *car, lelt *cdr)
{
	lelt *result = gc_alloc(sizeof(lelt));
	result->type = pair;
	result->pair.car = car;
	result->pair.cdr = cdr;
	return result;
}

lelt *car(lelt *e)
{
	ensure(is_pair(e));
	return e->pair.car;
}

lelt *cdr(lelt *e)
{
	ensure(is_pair(e));
	return e->pair.cdr;
}

lelt *cadr(lelt *e) { return car(cdr(e)); }
lelt *cddr(lelt *e) { return cdr(cdr(e)); }
lelt *caadr(lelt *e) { return car(car(cdr(e))); }
lelt *caddr(lelt *e) { return car(cdr(cdr(e))); }
lelt *cdadr(lelt *e) { return cdr(car(cdr(e))); }
lelt *cdddr(lelt *e) { return cdr(cdr(cdr(e))); }
lelt *cadddr(lelt *e) { return car(cdr(cdr(cdr(e)))); }

lelt *list(lelt *args) { return args; }

lelt *append(lelt *a, lelt *b)
{
	if (!a)
		return b;
	return cons(car(a), append(cdr(a), b));
}

bool is_number(lelt *e)
{
	ensure(e);
	return (e->type == integer);
}

bool is_string(lelt *e)
{
	ensure(e);
	return (e->type == string);
}

bool is_symbol(lelt *e)
{
	ensure(e);
	return (e->type == symbol);	
}

bool is_pair(lelt *e)
{
	ensure(e);
	return (e->type == pair);	
}

bool is_primitive_procedure(lelt *e) {
	ensure(e);
	return (e->type == primitive);
}

bool is_equal(lelt *a, lelt *b)
{
	if (!a && !b)
		return true;
	if (!a || !b)
		return false;
	if (a->type != b->type)
		return false;
	if (is_string(a))
		return !strcmp(a->str, b->str);
	if (is_symbol(a))
		return !strcmp(a->sym, b->sym);
	if (is_number(a))
		return (a->intg == b->intg);
	if (is_pair(a))
		return (is_equal(car(a), car(b)) && is_equal(cdr(a), cdr(b)));
	if (is_primitive_procedure(a))
		return (a->func.callback == b->func.callback && a->func.variant == b->func.variant);
	ensure(false); // error!
	return false;
}

lelt *is_equal_primitive(lelt *a, lelt *b) { return is_equal(a, b) ? &t_const : &f_const; }

lelt *is_equal_numbers(lelt *a, lelt *b)
{
	ensure(is_number(a));
	ensure(is_number(b));
	return (a->intg == b->intg) ? &t_const : &f_const;
}

lelt *is_greater(lelt *a, lelt *b)
{
	ensure(is_number(a));
	ensure(is_number(b));
	return (a->intg > b->intg) ? &t_const : &f_const;
}

lelt *is_less(lelt *a, lelt *b)
{
	ensure(is_number(a));
	ensure(is_number(b));
	return (a->intg < b->intg) ? &t_const : &f_const;
}

lelt *is_greater_or_equal(lelt *a, lelt *b)
{
	ensure(is_number(a));
	ensure(is_number(b));
	return (a->intg >= b->intg) ? &t_const : &f_const;
}

lelt *is_less_or_equal(lelt *a, lelt *b)
{
	ensure(is_number(a));
	ensure(is_number(b));
	return (a->intg <= b->intg) ? &t_const : &f_const;
}

lelt *plus(lelt *rest)
{
	lelt *result = gc_alloc(sizeof(lelt));
	result->type = integer;
	result->intg = 0;
	while (rest) {
		lelt *cur = car(rest);
		ensure(is_number(cur));
		result->intg += cur->intg;
		rest = cdr(rest);
	}
	return result;
}

lelt *minus(lelt *args)
{
	lelt *first = car(args);
	ensure(is_number(first));
	lelt *result = gc_alloc(sizeof(lelt));
	result->type = integer;
	lelt *rest = cdr(args);
	if (!rest) {
		result->intg = -first->intg;
		return result;
	}
	result->intg = first->intg;
	do {
		lelt *cur = car(rest);
		ensure(is_number(cur));
		result->intg -= cur->intg;
		rest = cdr(rest);
	} while (rest);
	return result;
}

lelt *multiply(lelt *rest)
{
	lelt *result = gc_alloc(sizeof(lelt));
	result->type = integer;
	result->intg = 1;
	while (rest) {
		lelt *cur = car(rest);
		ensure(is_number(cur));
		result->intg *= cur->intg;
		rest = cdr(rest);
	}
	return result;
}

lelt *square(lelt *e)
{
	ensure(is_number(e));
	lelt *result = gc_alloc(sizeof(lelt));
	result->type = integer;
	result->intg = e->intg * e->intg;
	return result;
}

lelt *quotient(lelt *a, lelt *b)
{
	ensure(is_number(a));
	ensure(is_number(b));
	ensure(b->intg);
	lelt *result = gc_alloc(sizeof(lelt));
	result->type = integer;
	result->intg = a->intg / b->intg;
	return result;
}

lelt *remainder_primitive(lelt *a, lelt *b)
{
	ensure(is_number(a));
	ensure(is_number(b));
	ensure(b->intg);
	lelt *result = gc_alloc(sizeof(lelt));
	result->type = integer;
	result->intg = a->intg % b->intg;
	return result;
}

lelt *abs_primitive(lelt *e)
{
	ensure(is_number(e));
	if (e->intg >= 0)
		return e;
	lelt *result = gc_alloc(sizeof(lelt));
	result->type = integer;
	result->intg = -e->intg;
	return result;
}

lelt *is_even(lelt *e)
{
	ensure(is_number(e));
	return (e->intg % 2) ? &f_const : &t_const;
}

lelt *is_odd(lelt *e)
{
	ensure(is_number(e));
	return (e->intg % 2) ? &t_const : &f_const;
}

// TODO
lelt *make_hash_table(void)
{
	return empty_list;
}
