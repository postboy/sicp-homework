#include "common.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <libgen.h>
#include <unistd.h>
#include <fcntl.h>
#if defined __GLIBC__ && !defined __UCLIBC__
#include <execinfo.h>
#endif

bool interactive = true;
char *to_interpret = NULL;

// todo: garbage collector
void *gc_alloc(size_t size)
{
	void *result = malloc(size);
	ensure(result);
	return result;
}

// call this less often? better error handling
lelt *fatal(const char *file, int line, const char *inv)
{
	fprintf(stderr, "fatal error: check \"%s\" failed at %s:%i\n", inv, file, line);
#if defined __GLIBC__ && !defined __UCLIBC__
	void *bt_stack[50];
	int size = backtrace(bt_stack, sizeof(bt_stack)/sizeof(*bt_stack));
	backtrace_symbols_fd(bt_stack, size, STDERR_FILENO);
#endif
	exit(1); // todo
	return NULL;
}

void announce_output(const char *str)
{
	if (!interactive)
		return;
	printf("%s", str);
}

void prompt_for_input(const char *str)
{
	if (!interactive || (to_interpret && to_interpret[0]))
		return;
	printf("%s", str);
	fflush(stdout);
}

// return value -- does it need space after itself in general?
bool print_internal(lelt *e, bool needs_parens, bool needs_separator, bool is_cdr)
{
	// for printing lists
	if (!e)
		return false;

	if (needs_separator)
		printf(" ");
	
	if (is_cdr && e->type != pair)
		printf(". ");
	
	if (e->type == string) {
		printf("\"%s\"", e->str);
	}
	else if (e->type == symbol) {
		printf("%s", e->sym);
	}
	else if (e->type == number) {
		printf("%lli", e->num);
	}
	else if (e->type == pair) {
		if (needs_parens) printf("(");
		needs_separator = print_internal(car(e), true, false, false);
		print_internal(cdr(e), false, needs_separator, true);
		if (needs_parens) printf(")");
	}
	else {
		ensure(false); // error
	}
	return true;
}

lelt *print(lelt *e)
{
	if (!e)
		printf("()");
	else
		print_internal(e, true, false, false);
	printf("\n");
	return e;
}

lelt *to_lisp(char *str, char **next, bool in_list);

lelt *elt_or_sublist(lelt *elt, char **next, bool in_list)
{
	if (in_list) {
		ensure(next);
		return cons(elt, to_lisp(*next, next, true));
	}
	else {
		return elt;
	}
}

// beware of stack overflow!
lelt *to_lisp(char *str, char **next, bool in_list)
{
	ensure(str);
	//lelt *result = NULL;
	while (str[0]) {
		if (isspace(str[0])) {
			str++;
		}
		else if (isdigit(str[0]) || (str[0] == '-' && isdigit(str[1]))) {
			lelt *elt = gc_alloc(sizeof(lelt));
			elt->type = number;
			elt->num = strtol(str, next, 0);
			//str = str_end;
			//result = elt; // todo
			return elt_or_sublist(elt, next, in_list);
		}
		else if (str[0] == '\'') {
			str++;
			lelt *elt = to_lisp(str, next, false);
			if (!elt) {
				return elt_or_sublist(empty_list, next, in_list);
			}
			return make_quoted(elt);
		}
		else if (str[0] == '(') {
			str++;
			lelt *elt = to_lisp(str, next, true);
			//ensure(car_elt);
			//lelt *cdr_elt = to_lisp(str, &str, true);
			//ensure(cdr_elt); // no, end of list!
				   //lelt *elt = cons(car_elt, cdr_elt);
			//ensure(elt);
			//result = elt; // todo
			// empty list
			if (!elt)
				return empty_list;
			//return elt;
			return elt_or_sublist(elt, next, in_list);
		}
		else if (str[0] == ')') {
			ensure(next);
			*next = ++str;
			return empty_list;
		}
		else if (str[0] == '"') {
			char *start = ++str;
			while (str[0] && str[0] != '"') {
				// skip next symbol
				/*if (str[0] == "\\") {
				  str++;
				  ensure(str[0]);
				  }*/ // todo
				str++;
			}
			str[0] = '\0';
			//char *copy = strdup(start);
			//ensure(copy);
			*next = ++str;

			lelt *elt = gc_alloc(sizeof(lelt));
			elt->type = string;
			elt->str = start;
			//result = elt; // todo
			//return elt;
			return elt_or_sublist(elt, next, in_list);
		}
		else if (str[0] == ';') {
			do {
				str++;
			} while (str[0] && str[0] != '\n');
		} else {
			char *start = str;
			do {
				// skip next symbol
				/*if (str[0] == "\\") {
				  str++;
				  ensure(str[0]);
				  }*/ // todo
				str++;
			} while (str[0] && !isspace(str[0]) && str[0] != ')');
			char tmp = str[0];
			str[0] = '\0'; // end
			char *copy = strdup(start);
			ensure(copy);
			str[0] = tmp;
			*next = str;

			lelt *elt = gc_alloc(sizeof(lelt));
			elt->type = symbol;
			elt->sym = copy;
			//result = elt; // todo
			return elt_or_sublist(elt, next, in_list);
		}
	}
	*next = str;
	return &empty_input_signal;
}

// GNU readline? load function is must-have
lelt *read_input(void)
{
	char *line = NULL;
	if (to_interpret && to_interpret[0]) {
		line = to_interpret;
	}
	else if (interactive) {
		char *tmp_line = NULL;
		size_t len = 0;
		ensure(getline(&tmp_line, &len, stdin) != -1);
		// remove trailing newline
		len = strlen(tmp_line);
		tmp_line[len - 1] = '\0';
		line = gc_alloc(len);
		memcpy(line, tmp_line, len);
		free(tmp_line);
	}
	else {
		return &empty_input_signal;
	}
	//return user_print(to_lisp(line, NULL)); // debug
	return to_lisp(line, &to_interpret, false);
}

lelt *stack_mem[2048] = { NULL };
size_t stack_elts = 0;

void initialize_stack(void)
{
	stack_elts = 0;
}

lelt *push(lelt *e)
{
	ensure(stack_elts < (sizeof(stack_mem)/sizeof(*stack_mem)));
	stack_mem[stack_elts++] = e;
	return e;
}

lelt *pop(void)
{
	ensure(stack_elts > 0);
	return stack_mem[--stack_elts];
}

lelt *load(lelt *e)
{
	ensure(is_string(e));
	const char *path = e->str;
	// todo fix leaks on errors
	FILE *file = fopen(path, "r");
	ensure(file);
	ensure(!fseek(file, 0, SEEK_END));
	long size = ftell(file);
	ensure(size != -1);
	ensure(!fseek(file, 0, SEEK_SET));
	char *contents = malloc(size + 1);
	ensure(contents);
	size_t readed = fread(contents, 1, size, file);
	ensure(readed == (size_t)size);
	contents[size] = '\0';
	ensure(!fclose(file));

	int dir_to_return = open(".", O_RDONLY);
	ensure(dir_to_return != -1);
	char *newdir = dirname((char *)path);
	ensure(newdir);
	ensure(!chdir(newdir));

	char *prev_interpret = to_interpret;
	to_interpret = contents;
	bool prev_inside_load = is_inside_load;
	is_inside_load = true;
	size_t prev_stack_elts = stack_elts;
	lelt *prev_mem[stack_elts];
	memcpy(prev_mem, stack_mem, sizeof(prev_mem));
	do {
		run_evaluator();
	} while (to_interpret && to_interpret[0]);
	free(contents);
	to_interpret = prev_interpret;
	is_inside_load = prev_inside_load;
	stack_elts = prev_stack_elts;
	memcpy(stack_mem, prev_mem, sizeof(prev_mem));

	ensure(!fchdir(dir_to_return));
	ensure(!close(dir_to_return));
	return val_reg;
}

int main(int argc, char *argv[])
{
	global_environment = setup_environment();
	if (argc > 1) {
		interactive = false;
		to_interpret = argv[1];
	}
	do {
		run_evaluator();
	} while (interactive || (to_interpret && to_interpret[0]));
	return 0;
}
