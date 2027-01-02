#include "common.h"
#include <stdio.h>
#include <stdarg.h>

lelt quote_const = { symbol, { "quote" } };
lelt set_const = { symbol, { "set!" } };
lelt define_const = { symbol, { "define" } };
lelt lambda_const = { symbol, { "lambda" } };
lelt if_const = { symbol, { "if" } };
lelt true_const = { symbol, { "true" } };
lelt false_const = { symbol, { "false" } };
lelt t_const = { symbol, { "#t" } };
lelt f_const = { symbol, { "#f" } };
lelt begin_const = { symbol, { "begin" } };
lelt primitive_const = { symbol, { "primitive" } };
lelt procedure_const = { symbol, { "procedure" } };
lelt cond_const = { symbol, { "cond" } };
lelt else_const = { symbol, { "else" } };

bool is_self_evaluating(lelt *e) { return (!e || is_number(e) || is_string(e)); }
bool is_variable(lelt *e) { return is_symbol(e); }
bool is_false(lelt *e) { return is_equal(e, &f_const); }
bool is_true(lelt *e) { return !is_false(e); }

bool is_tagged_list(lelt *e, lelt *tag) { return (is_pair(e) && is_equal(car(e), tag)); }

bool is_quoted(lelt *e) { return is_tagged_list(e, &quote_const); }
lelt *text_of_quotation(lelt *e) { return cadr(e); }
lelt *make_quoted(lelt *e) { return cons(&quote_const, cons(e, empty_list)); }

bool is_assignment(lelt *e) { return is_tagged_list(e, &set_const); }
lelt *assignment_value(lelt *e) { return cadr(e); }
lelt *assignment_variable(lelt *e) { return caddr(e); }

bool is_lambda(lelt *e) { return is_tagged_list(e, &lambda_const); }
lelt *lambda_parameters(lelt *e) { return cadr(e); }
lelt *lambda_body(lelt *e) { return cddr(e); }
lelt *make_lambda(lelt *parameters, lelt *body) { return cons(&lambda_const, cons(parameters, body)); }

bool is_definition(lelt *e) { return is_tagged_list(e, &define_const); }
lelt *definition_variable(lelt *e) { return (is_symbol(cadr(e)) ? cadr(e) : caadr(e)); }
lelt *definition_value(lelt *e) { return (is_symbol(cadr(e)) ? caddr(e) : make_lambda(cdadr(e), cddr(e))); }

bool is_if(lelt *e) { return is_tagged_list(e, &if_const); }
lelt *if_predicate(lelt *e) { return cadr(e); }
lelt *if_consequent(lelt *e) { return caddr(e); }
lelt *if_alternative(lelt *e) {	return (cdddr(e) ? cadddr(e) : &f_const); }
lelt *make_if(lelt *pred, lelt *conseq, lelt *alt) { return cons(&if_const, cons(pred, cons(conseq, cons(alt, empty_list)))); }

bool is_begin(lelt *e) { return is_tagged_list(e, &begin_const); }
lelt *begin_actions(lelt *e) { return cdr(e); }
bool is_last_exp(lelt *e) { return !cdr(e); }
lelt *first_exp(lelt *e) { return car(e); }
lelt *rest_exps(lelt *e) { return cdr(e); }
lelt *make_begin(lelt *e) { return cons(&begin_const, e); }

bool is_application(lelt *e) { return is_pair(e); }
lelt *operator(lelt *e) { return car(e); }
lelt *operands(lelt *e) { return cdr(e); }
bool is_no_operands(lelt *e) { return !e; }
bool is_last_operand(lelt *e) { return !cdr(e); }
lelt *first_operand(lelt *e) { return car(e); }
lelt *rest_operands(lelt *e) { return cdr(e); }

lelt *make_procedure(lelt *params, lelt *body, lelt *env) { return cons(&procedure_const, cons(params, cons(body, cons(env, empty_list)))); }
bool is_compound_procedure(lelt *e) { return is_tagged_list(e, &procedure_const); }
lelt *procedure_parameters(lelt *e) { return cadr(e); }
lelt *procedure_body(lelt *e) { return caddr(e); }
lelt *procedure_environment(lelt *e) { return cadddr(e); }

lelt *adjoin_arg(lelt *arg, lelt *arglist) { return append(arglist, cons(arg, empty_list)); }

void *the_empty_environment = empty_list;

lelt *enclosing_environment(lelt *e) { return cdr(e); }
lelt *first_frame(lelt *e) { return car(e); }
lelt *make_frame(lelt *vars, lelt *vals) { return cons(vars, vals); }
lelt *frame_variables(lelt *frame) { return car(frame); }
lelt *frame_values(lelt *frame) { return cdr(frame); }

lelt *add_binding_to_frame(lelt *var, lelt *val, lelt *frame)
{
	set_car(frame, cons(var, car(frame)));
	set_cdr(frame, cons(val, cdr(frame)));
	return frame;
}

lelt *define_variable(lelt *var, lelt *val, lelt *env)
{
	lelt *frame = first_frame(env);
	ensure(frame);
	lelt *vars = frame_variables(frame);
	lelt *vals = frame_values(frame);
scan:
	if (!vars)
		return add_binding_to_frame(var, val, frame);
	if (is_equal(var, car(vars)))
		return set_car(vals, val);
	vars = cdr(vars);
	vals = cdr(vals);
	goto scan;	
}

lelt *lookup_variable_value(lelt *var, lelt *env)
{
env_loop:
	if (env == the_empty_environment) {
		fprintf(stderr, "error: unbound variable in get: \"%s\"\n", var->sym);
		ensure(env != the_empty_environment);
	}
	lelt *frame = first_frame(env);
	ensure(frame);
	lelt *vars = frame_variables(frame);
	lelt *vals = frame_values(frame);
scan:
	if (!vars) {
		env = enclosing_environment(env);
		goto env_loop;
	}
	if (is_equal(var, car(vars)))
		return car(vals);
	vars = cdr(vars);
	vals = cdr(vals);
	goto scan;
}

lelt *set_variable_value(lelt *var, lelt *val, lelt *env)
{
env_loop:
	if (env == the_empty_environment) {
		fprintf(stderr, "error: unbound variable in set: \"%s\"\n", var->sym);
		ensure(env != the_empty_environment);
	}
	lelt *frame = first_frame(env);
	ensure(frame);
	lelt *vars = frame_variables(frame);
	lelt *vals = frame_values(frame);
scan:
	if (!vars) {
		env = enclosing_environment(env);
		goto env_loop;
	}
	if (is_equal(var, car(vars)))
		return set_car(vals, val);
	vars = cdr(vars);
	vals = cdr(vals);
	goto scan;
}

lelt *extend_environment(lelt *vars, lelt *vals, lelt *base_env)
{
	ensure(vars);
	ensure(vals);
	//(if (= (length vars) (length vals))
	//(if (< (length vars) (length vals))
	//(error "Too many arguments supplied" vars vals)
	//(error "Too few arguments supplied" vars vals))))	
	return cons(make_frame(vars, vals), base_env);
}

lelt *sequence_to_exp(lelt *e)
{
	if (!e)
		return empty_list;
	return (is_last_exp(e) ? first_exp(e) : make_begin(e));
}

lelt *cond_predicate(lelt *clause) { return car(clause); }
lelt *cond_actions(lelt *clause) { return cdr(clause); }
bool is_cond_else_clause(lelt *clause) { return is_equal(cond_predicate(clause), &else_const); }

lelt *expand_clauses(lelt *clauses)
{
	if (!clauses)
		return &false_const; // no else clause
	lelt *first = car(clauses);
	lelt *rest = cdr(clauses);
	if (is_cond_else_clause(first)) {
		if (!rest)
			return sequence_to_exp(cond_actions(first));
		ensure(0); //(error "ELSE clause isn't last -- COND->IF" clauses))
	}
	return make_if(cond_predicate(first), sequence_to_exp(cond_actions(first)), expand_clauses(rest));
}

bool is_cond(lelt *e) { return is_tagged_list(e, &cond_const); }
lelt *cond_clauses(lelt *e) { return cdr(e); }
lelt *cond_to_if(lelt *e) { return expand_clauses(cond_clauses(e)); }

lelt equal_name = { symbol, { "equal?" } };
lelt cons_name = { symbol, { "cons" } };
lelt car_name = { symbol, { "car" } };
lelt cdr_name = { symbol, { "cdr" } };
lelt list_name = { symbol, { "list" } };
lelt plus_name = { symbol, { "+" } };
lelt minus_name = { symbol, { "-" } };
lelt multiply_name = { symbol, { "*" } };
lelt square_name = { symbol, { "square" } };
lelt divide_name = { symbol, { "/" } };
lelt quotient_name = { symbol, { "quotient" } };
lelt remainder_name = { symbol, { "remainder" } };
lelt is_even_name = { symbol, { "even?" } };
lelt is_odd_name = { symbol, { "odd?" } };
lelt equal_numbers_name = { symbol, { "=" } };
lelt greater_name = { symbol, { ">" } };
lelt less_name = { symbol, { "<" } };
lelt greater_or_equal_name = { symbol, { ">=" } };
lelt less_or_equal_name = { symbol, { "<=" } };
lelt make_hash_table_name = { symbol, { "make-hash-table" } };

lelt equal_primitive = { primitive, .func = { is_equal_primitive, two_args } };
lelt cons_primitive = { primitive, .func = { cons, two_args } };
lelt car_primitive = { primitive, .func = { car, one_arg } };
lelt cdr_primitive = { primitive, .func = { cdr, one_arg } };
lelt list_primitive = { primitive, .func = { list, call_directly } };
lelt plus_primitive = { primitive, .func = { plus, call_directly } };
lelt minus_primitive = { primitive, .func = { minus, call_directly } };
lelt multiply_primitive = { primitive, .func = { multiply, call_directly } };
lelt square_primitive = { primitive, .func = { square, one_arg } };
lelt quotient_primitive = { primitive, .func = { quotient, two_args } };
lelt remainder_prim = { primitive, .func = { remainder_primitive, two_args } };
lelt is_even_primitive = { primitive, .func = { is_even, one_arg } };
lelt is_odd_primitive = { primitive, .func = { is_odd, one_arg } };
lelt equal_numbers_primitive = { primitive, .func = { is_equal_numbers, two_args } };
lelt greater_primitive = { primitive, .func = { is_greater, two_args } };
lelt less_primitive = { primitive, .func = { is_less, two_args } };
lelt greater_or_equal_primitive = { primitive, .func = { is_greater_or_equal, two_args } };
lelt less_or_equal_primitive = { primitive, .func = { is_less_or_equal, two_args } };
lelt make_hash_table_primitive = { primitive, .func = { make_hash_table, no_args } };

typedef struct {
	lelt name;
	lelt impl;
} primitive_entry;

primitive_entry primitive_table[] = {
	{ { symbol, { "load" } }, { primitive, .func = { load, one_arg } } },
	{ { 0 }, { 0 } },
};

// todo merge with next function?
lelt *make_name_list(void)
{
	lelt *result = empty_list;
	primitive_entry *entry = &(primitive_table[0]);
	do {
		result = cons(&(entry->name), result);
		entry++;
	} while (entry->name.type);
	return result;
}

lelt *make_impl_list(void)
{
	lelt *result = empty_list;
	primitive_entry *entry = &(primitive_table[0]);
	do {
		result = cons(&(entry->impl), result);
		entry++;
	} while (entry->name.type);
	return result;
}

lelt *make_inv_list(lelt *first, ...)
{
	if (!first)
		return empty_list;
	
	va_list args;
	va_start(args, first);

	lelt *result = empty_list;
	lelt *elt = first;
	do {
		result = cons(elt, result);
		elt = va_arg(args, void *);
	} while (elt);
	
	va_end(args);
	return result;
}

void *setup_environment(void)
{
	lelt *primitive_procedure_names = make_inv_list(
													&equal_name,
													&cons_name,
													&car_name,
													&cdr_name,
													&list_name,
													&plus_name,
													&minus_name,
													&multiply_name,
													&square_name,
													&divide_name,
													&quotient_name,
													&remainder_name,
													&is_even_name,
													&is_odd_name,
													&equal_numbers_name,
													&greater_name,
													&less_name,
													&greater_or_equal_name,
													&less_or_equal_name,
													&make_hash_table_name,
													empty_list);
	lelt *primitive_procedure_objects = make_inv_list(
													  &equal_primitive,
													  &cons_primitive,
													  &car_primitive,
													  &cdr_primitive,
													  &list_primitive,
													  &plus_primitive,
													  &minus_primitive,
													  &multiply_primitive,
													  &square_primitive,
													  &quotient_primitive, // todo true divide
													  &quotient_primitive,
													  &remainder_prim,
													  &is_even_primitive,
													  &is_odd_primitive,
													  &equal_numbers_primitive,
													  &greater_primitive,
													  &less_primitive,
													  &greater_or_equal_primitive,
													  &less_or_equal_primitive,
													  &make_hash_table_primitive,
													  empty_list);
	void *initial_env = extend_environment(primitive_procedure_names, primitive_procedure_objects, the_empty_environment);
	lelt *primitive_procedure_names2 = make_name_list();
	lelt *primitive_procedure_objects2 = make_impl_list();
	initial_env = extend_environment(primitive_procedure_names2, primitive_procedure_objects2, initial_env);
	define_variable(&true_const, &t_const, initial_env);
	define_variable(&false_const, &f_const, initial_env);
	define_variable(&t_const, &t_const, initial_env);
	define_variable(&f_const, &f_const, initial_env);
	return initial_env;
}

void *global_environment = NULL;
