#include "common.h"
#include <stdio.h>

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

typedef struct {
	lelt name;
	lelt impl;
} primitive_entry;

// todo merge with next function?
lelt *make_name_list(primitive_entry *table)
{
	lelt *result = empty_list;
	primitive_entry *entry = &(table[0]);
	do {
		result = cons(&(entry->name), result);
		entry++;
	} while (entry->name.type);
	return result;
}

lelt *make_impl_list(primitive_entry *table)
{
	lelt *result = empty_list;
	primitive_entry *entry = &(table[0]);
	do {
		result = cons(&(entry->impl), result);
		entry++;
	} while (entry->name.type);
	return result;
}

void *setup_environment(void)
{
	static primitive_entry primitive_table[] = {
		{ { symbol, { "load" } }, { primitive, .func = { load, one_arg } } },
		{ { symbol, { "equal?" } }, { primitive, .func = { is_equal_primitive, two_args } } },
		{ { symbol, { "cons" } }, { primitive, .func = { cons, two_args } } },
		{ { symbol, { "car" } }, { primitive, .func = { car, one_arg } } },
		{ { symbol, { "cdr" } }, { primitive, .func = { cdr, one_arg } } },
		{ { symbol, { "list" } }, { primitive, .func = { list, call_directly } } },
		{ { symbol, { "+" } }, { primitive, .func = { plus, call_directly } } },
		{ { symbol, { "-" } }, { primitive, .func = { minus, call_directly } } },
		{ { symbol, { "*" } }, { primitive, .func = { multiply, call_directly } } },
		{ { symbol, { "square" } }, { primitive, .func = { square, one_arg } } },
		{ { symbol, { "/" } }, { primitive, .func = { quotient, two_args } } }, // todo true divide
		{ { symbol, { "quotient" } }, { primitive, .func = { quotient, two_args } } },
		{ { symbol, { "remainder" } }, { primitive, .func = { remainder_primitive, two_args } } },
		{ { symbol, { "even?" } }, { primitive, .func = { is_even, one_arg } } },
		{ { symbol, { "odd?" } }, { primitive, .func = { is_odd, one_arg } } },
		{ { symbol, { "=" } }, { primitive, .func = { is_equal_numbers, two_args } } },
		{ { symbol, { ">" } }, { primitive, .func = { is_greater, two_args } } },
		{ { symbol, { "<" } }, { primitive, .func = { is_less, two_args } } },
		{ { symbol, { ">=" } }, { primitive, .func = { is_greater_or_equal, two_args } } },
		{ { symbol, { "<=" } }, { primitive, .func = { is_less_or_equal, two_args } } },
		{ { symbol, { "make-hash-table" } }, { primitive, .func = { make_hash_table, no_args } } },
		{ { 0 }, { 0 } },
	};
	
	lelt *primitive_procedure_names = make_name_list(primitive_table);
	lelt *primitive_procedure_objects = make_impl_list(primitive_table);
	void *initial_env = extend_environment(primitive_procedure_names, primitive_procedure_objects, the_empty_environment);
	define_variable(&true_const, &t_const, initial_env);
	define_variable(&false_const, &f_const, initial_env);
	define_variable(&t_const, &t_const, initial_env);
	define_variable(&f_const, &f_const, initial_env);
	return initial_env;
}

void *global_environment = NULL;
