#!/bin/sh

assert () {
	arg=$1
	expect=$2
	result=`./lisp "$arg"`
	if [ "$result" != "$expect" ]; then
		echo "error: $arg: $expect != $result"
	fi
}

# test of this test:
#assert 0 1
#assert '"a"' '"b"'
# are multiline reference values possible here?

# tests that pass

# loading files from this repository
assert '(load "../common.scm")' '"ok"'

# todo
assert '(load "../11/ch11_common.scm")' '"ok"'
#assert '(load "../11/1.scm")' '#t'
assert '(load "../11/2.scm")' '#t'
#assert '(load "../11/3.scm")' '#t'
assert '(load "../11/4.scm")' '"ok"'
assert '(load "../11/5.scm")' '"ok"'
#assert '(load "../11/6.scm")' '"ok"'
#assert '(load "../11/7.scm")' '"ok"'
#assert '(load "../11/8.scm")' '"ok"'

assert '(load "../12/ch12_common.scm")' '"ok"'
assert '(load "../12/9.scm")' '"ok"'
assert '(load "../12/13.scm")' '"../12"' # ugly but ok for now
assert '(load "../12/15.scm")' '"ok"'
assert '(load "../12/20.scm")' '"../12"' # ugly but ok for now
assert '(load "../12/25.scm")' '"ok"'
assert '(load "../12/26.scm")' '"ok"'

assert '(load "../41/14.scm")' '"../41"' # ugly but ok for now

# several arguments at once
assert 0 0
assert 123 123
assert '' ''
assert ';' ''
assert ';1' ''
assert '""' '""'
assert '"abc"' '"abc"'
assert "'6" 6
assert "'x" 'x'
assert "'()" "()"
assert "'(1)" "(1)"
assert "'(1 2)" "(1 2)"
assert "'(1 \"aaa\")" "(1 \"aaa\")"
assert "''a" "(quote a)"
assert "'''a" "(quote (quote a))"
assert "'(1 2)" "(1 2)"
assert "'(1 2 3)" "(1 2 3)"
assert "'(car cdr cons)" "(car cdr cons)"
assert "'(\"a\" \"b\" \"c\")" '("a" "b" "c")'
assert "(quote a)" "a"
assert "(quote 1)" "1"
assert "(quote (quote a))" "(quote a)"
assert '#t' '#t'
assert '#f' '#f'
assert 'true' '#t'
assert 'false' '#f'
assert '(equal? 1 1)' '#t'
assert '(equal? 1 2)' '#f'
assert '(equal? "ah" "ah")' '#t'
assert '(equal? "ah" "an")' '#f'
assert '(equal? car car)' '#t'
assert '(equal? car cdr)' '#f'
assert '(equal? 1 car)' '#f'
assert '(equal? 1 "on")' '#f'
assert '(equal? cdr "on")' '#f'
assert "(equal? cdr '())" '#f'
assert "(cons 1 2)" "(1 . 2)"
assert "(cons 1 (cons 2 3))" "(1 2 . 3)"
assert "(cons 1 (cons 2 '()))" "(1 2)"
assert "(car (cons 1 2))" "1"
assert "(cdr (cons 1 2))" "2"
assert "(list)" "()"
assert "(list 1)" "(1)"
assert "(list 1 2)" "(1 2)"
assert "(list 1 2 3)" "(1 2 3)"
assert "(+)" "0"
assert "(+ 1)" "1"
assert "(+ 1 2 3)" "6"
assert "(*)" "1"
assert "(* 2)" "2"
assert "(* 2 3 4)" "24"
assert "(- 2)" "-2"
assert "(- 2 3 4)" "-5"
assert "(+ 1 (+ 2 3))" "6"
assert "(- 10 (- 3 2))" "9"
assert "(* 6 3)" "18"
assert "(* -6 3)" "-18"
assert "(/ 18 5)" "3"
assert "(quotient 18 5)" "3"
assert "(= 18 5)" "#f"
assert "(= 5 18)" "#f"
assert "(= 18 18)" "#t"
assert "(> 18 5)" "#t"
assert "(> 5 18)" "#f"
assert "(> 18 18)" "#f"
assert "(< 18 5)" "#f"
assert "(< 5 18)" "#t"
assert "(< 18 18)" "#f"
assert "(>= 18 5)" "#t"
assert "(>= 5 18)" "#f"
assert "(>= 18 18)" "#t"
assert "(<= 18 5)" "#f"
assert "(<= 5 18)" "#t"
assert "(<= 18 18)" "#t"
assert '(make-hash-table)' '()' # ugly but ok for now
assert "(define a 1)" '"ok"'
assert "(define a_a 1)" '"ok"'
assert "(define a-a 1)" '"ok"'

# tests that don't pass yet. provide extra arguments to this script to run them
if [ "$#" -ne 0 ]; then
assert "(quote a a)" "a a"
assert "(quote 1 1)" "1 1"
assert "'(1 '\"aaa\")" "(1 (quote \"aaa\"))"

assert "1 1" "multiline"
assert '"aa" "aa"' "multiline"

# space at the end of the string
# unpaired brackets, other incomplete and incorrect constructions

assert if error
assert x error
assert "" error
fi
