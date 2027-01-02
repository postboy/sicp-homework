#pragma once

#include <stddef.h>
#include <stdbool.h>

typedef struct lelt_struct lelt;

typedef struct {
	lelt *car;
	lelt *cdr;
} lpair;

typedef enum {
	string,
	symbol,
	number,
	pair,
	primitive,
} ltype;

typedef enum {
	no_args,
	one_arg,
	two_args,
	call_directly,
} apply_variant;

typedef struct {
	void *callback;
	apply_variant variant;
} primitive_func;

struct lelt_struct {
	ltype type;
	union {
		const char *str;
		const char *sym;
		long long num;
		lpair pair;
		primitive_func func;
	};
};

#define empty_list NULL

// evaluator.c

extern lelt *val_reg;
extern bool is_inside_load;
extern lelt empty_input_signal;
void run_evaluator(void);

// primitives.c

typedef lelt *(*callback_list)(lelt *);

lelt *apply_primitive_procedure(lelt *proc, lelt *args);

lelt *set_car(lelt *e, lelt *val);
lelt *set_cdr(lelt *e, lelt *val);

lelt *cons(lelt *car, lelt *cdr);
lelt *car(lelt *e);
lelt *cdr(lelt *e);
lelt *list(lelt *args);

bool is_number(lelt *e);
bool is_string(lelt *e);
bool is_symbol(lelt *e);
bool is_pair(lelt *e);
bool is_primitive_procedure(lelt *e);

bool is_equal(lelt *a, lelt *b);
lelt *is_equal_primitive(lelt *a, lelt *b);
lelt *is_equal_numbers(lelt *a, lelt *b);
lelt *is_greater(lelt *a, lelt *b);
lelt *is_less(lelt *a, lelt *b);
lelt *is_greater_or_equal(lelt *a, lelt *b);
lelt *is_less_or_equal(lelt *a, lelt *b);

lelt *plus(lelt *rest);
lelt *minus(lelt *args);
lelt *multiply(lelt *rest);
lelt *square(lelt *e);
lelt *quotient(lelt *a, lelt *b);
lelt *remainder_primitive(lelt *a, lelt *b);
lelt *is_even(lelt *e);
lelt *is_odd(lelt *e);

lelt *make_hash_table(void);

// combinations.c

bool is_true(lelt *e);

lelt *cadr(lelt *e);
lelt *cddr(lelt *e);
lelt *caadr(lelt *e);
lelt *caddr(lelt *e);
lelt *cdadr(lelt *e);
lelt *cdddr(lelt *e);
lelt *cadddr(lelt *e);

lelt *make_inv_list(lelt *first, ...);

lelt *append(lelt *a, lelt *b);

// interpreter.c

extern lelt t_const;
extern lelt f_const;

bool is_self_evaluating(lelt *e);
bool is_variable(lelt *e);

bool is_false(lelt *e);

bool is_definition(lelt *e);
lelt *definition_variable(lelt *e);
lelt *definition_value(lelt *e);

bool is_quoted(lelt *e);
lelt *text_of_quotation(lelt *e);
lelt *make_quoted(lelt *e);

bool is_assignment(lelt *e);
lelt *assignment_value(lelt *e);
lelt *assignment_variable(lelt *e);

bool is_lambda(lelt *e);
lelt *lambda_parameters(lelt *e);
lelt *lambda_body(lelt *e);

bool is_application(lelt *e);
lelt *operator(lelt *e);
lelt *operands(lelt *e);
bool is_no_operands(lelt *e);
bool is_last_operand(lelt *e);
lelt *first_operand(lelt *e);
lelt *rest_operands(lelt *e);
lelt *adjoin_arg(lelt *arg, lelt *arglist);
lelt *make_procedure(lelt *parameters, lelt *body, lelt *env);

bool is_compound_procedure(lelt *e);
lelt *procedure_parameters(lelt *e);
lelt *procedure_body(lelt *e);
lelt *procedure_environment(lelt *e);

bool is_if(lelt *e);
lelt *if_predicate(lelt *e);
lelt *if_consequent(lelt *e);
lelt *if_alternative(lelt *e);

bool is_begin(lelt *e);
lelt *begin_actions(lelt *e);
bool is_last_exp(lelt *e);
lelt *first_exp(lelt *e);
lelt *rest_exps(lelt *e);

lelt *define_variable(lelt *var, lelt *val, lelt *env);
lelt *lookup_variable_value(lelt *var, lelt *env);
lelt *set_variable_value(lelt *var, lelt *val, lelt *env);

lelt *extend_environment(lelt *vars, lelt *vals, lelt *base_env);

bool is_cond(lelt *e);
lelt *cond_to_if(lelt *e);

void *setup_environment(void);

extern void *global_environment;

// runtime.c

void *gc_alloc(size_t size);

#define ensure(inv) do { if (!(inv)) { fatal(__FILE__, __LINE__, #inv); return NULL; } } while(0)
lelt *fatal(const char *file, int line, const char *inv);

void prompt_for_input(const char *str);
void announce_output(const char *str);
lelt *print(lelt *e);
lelt *read_input(void);

void initialize_stack(void);
lelt *push(lelt *e);
lelt *pop(void);

lelt *load(lelt *e);
