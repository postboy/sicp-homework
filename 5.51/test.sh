#!/bin/sh

# assert
A () {
	arg=$1
	expect=$2
	result=`./lisp "$arg"`
	if [ "$result" != "$expect" ]; then
		echo "error: $arg: $expect != $result"
	fi
}

# test of this test:
#A 0 1
#A '"a"' '"b"'
# are multiline reference values possible here?

# loading files from this repository
A '(load "../common.scm")' '"ok"'

A '(load "../11/ch11_common.scm")' '"ok"'
#A '(load "../11/1.scm")' '#t'
A '(load "../11/2.scm")' '#t'
#A '(load "../11/3.scm")' '#t'
A '(load "../11/4.scm")' '"ok"'
A '(load "../11/5.scm")' '"ok"'
#A '(load "../11/6.scm")' '"ok"'
#A '(load "../11/7.scm")' '"ok"'
#A '(load "../11/8.scm")' '"ok"'

A '(load "../12/ch12_common.scm")' '"ok"'
A '(load "../12/9.scm")' '"ok"'
A '(load "../12/10.scm")' '#t'
A '(load "../12/11.scm")' '#t'
#A '(load "../12/12.scm")' '#t'
A '(load "../12/13.scm")' '"../12"' # ugly but ok for now
#A '(load "../12/14.scm")' '#t'
A '(load "../12/15.scm")' '"ok"'
A '(load "../12/16.scm")' '#t'
A '(load "../12/17.scm")' '#t'
A '(load "../12/18.scm")' '#t'
A '(load "../12/19.scm")' '#t'
A '(load "../12/20.scm")' '"../12"' # ugly but ok for now
A '(load "../12/21.scm")' '#t'
#A '(load "../12/22.scm")' '#t'
#A '(load "../12/23.scm")' '#t'
#A '(load "../12/24.scm")' '#t'
A '(load "../12/25.scm")' '"ok"'
A '(load "../12/26.scm")' '"ok"'
#A '(load "../12/27.scm")' '#t'
#A '(load "../12/28.scm")' '#t'

A '(load "../41/14.scm")' '"../41"' # ugly but ok for now

# several arguments at once
A 0 0
A 123 123
A '' ''
A ';' ''
A ';1' ''
A '""' '""'
A '"abc"' '"abc"'
A "'6" 6
A "'x" 'x'
A "'()" '()'
A "'(1)" '(1)'
A "'(1 2)" '(1 2)'
A "'(1 \"aaa\")" '(1 "aaa")'
A "''a" '(quote a)'
A "'''a" '(quote (quote a))'
A "'(1 2)" '(1 2)'
A "'(1 2 3)" '(1 2 3)'
A "'(car cdr cons)" '(car cdr cons)'
A "'(\"a\" \"b\" \"c\")" '("a" "b" "c")'
A '(quote a)' 'a'
A '(quote 1)' '1'
A '(quote (quote a))' '(quote a)'
A '#t' '#t'
A '#f' '#f'
A 'true' '#t'
A 'false' '#f'
A '(equal? #t true)' '#t'
A '(equal? false #f)' '#t'
A '(equal? 1 1)' '#t'
A '(equal? 1 2)' '#f'
A '(equal? "ah" "ah")' '#t'
A '(equal? "ah" "an")' '#f'
A '(equal? car car)' '#t'
A '(equal? car cdr)' '#f'
A '(equal? 1 car)' '#f'
A '(equal? 1 "on")' '#f'
A '(equal? cdr "on")' '#f'
A "(equal? cdr '())" '#f'
A '(cons 1 2)' '(1 . 2)'
A '(cons 1 (cons 2 3))' '(1 2 . 3)'
A "(cons 1 (cons 2 '()))" '(1 2)'
A '(car (cons 1 2))' '1'
A '(cdr (cons 1 2))' '2'
A '(list)' '()'
A '(list 1)' '(1)'
A '(list 1 2)' '(1 2)'
A '(list 1 2 3)' '(1 2 3)'
A '(+)' '0'
A '(+ 1)' '1'
A '(+ 1 2 3)' '6'
A '(*)' '1'
A '(* 2)' '2'
A '(* 2 3 4)' '24'
A '(- 2)' '-2'
A '(- 2 3 4)' '-5'
A '(+ 1 (+ 2 3))' '6'
A '(- 10 (- 3 2))' '9'
A '(* 6 3)' '18'
A '(* -6 3)' '-18'
A '(square 6)' '36'
A '(square -6)' '36'
A '(square 0)' '0'
A '(/ 18 5)' '3'
A '(quotient 21 5)' '4'
A '(remainder 7 3)' '1'
A '(remainder -7 3)' '-1'
A '(abs 0)' '0'
A '(abs 1)' '1'
A '(abs -1)' '1'
A '(even? 0)' '#t'
A '(even? -10)' '#t'
A '(even? 10)' '#t'
A '(even? -1)' '#f'
A '(even? 1)' '#f'
A '(odd? 0)' '#f'
A '(odd? -10)' '#f'
A '(odd? 10)' '#f'
A '(odd? -1)' '#t'
A '(odd? 1)' '#t'
A '(= 18 5)' '#f'
A '(= 5 18)' '#f'
A '(= 18 18)' '#t'
A '(> 18 5)' '#t'
A '(> 5 18)' '#f'
A '(> 18 18)' '#f'
A '(< 18 5)' '#f'
A '(< 5 18)' '#t'
A '(< 18 18)' '#f'
A '(>= 18 5)' '#t'
A '(>= 5 18)' '#f'
A '(>= 18 18)' '#t'
A '(<= 18 5)' '#f'
A '(<= 5 18)' '#t'
A '(<= 18 18)' '#t'
A '(make-hash-table)' '()' # ugly but ok for now
A '(define a 1)' '"ok"'
A '(define a_a 1)' '"ok"'
A '(define a-a 1)' '"ok"'
A '(cond)' '#f' # not exactly right but ok for now
A '(cond (else 1))' '1'
A '(cond ((= 2 2) 4) (else 1))' '4'
A '(cond ((= 2 3) 4) (else 1))' '1'
A '(cond ((= 2 3) 4) ((= 5 5) 6) (else 1))' '6'
A '(cond ((= 2 3) 4) ((= 5 5) 6))' '6'
A '(cond ((= 2 3) 4) ((= 5 6) 7))' '#f'

#A '(quote a a)' 'a a'
#A '(quote 1 1)' '1 1'
#A "'(1 '\"aaa\")" '(1 (quote "aaa"))'

#A '1 1' 'multiline'
#A '"aa" "aa"' 'multiline'

# space at the end of the string
# unpaired brackets, other incomplete and incorrect constructions
#A if error
#A x error
#A '' error
