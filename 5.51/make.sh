#!/bin/sh

# -rdynamic for stacktraces, -g for debugging
gcc -Werror -Wall -Wextra -g -rdynamic runtime.c primitives.c interpreter.c evaluator.c -o lisp
