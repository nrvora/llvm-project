// RUN: %clang_cc1 %s -triple=x86_64 -std=c++03 -fsyntax-only -verify
// RUN: %clang_cc1 %s -triple=x86_64 -std=c++03 -fsyntax-only -verify -fexperimental-new-constant-interpreter
// RUN: %clang_cc1 %s -triple=x86_64 -std=c++11 -fsyntax-only -verify
// RUN: %clang_cc1 %s -triple=x86_64 -std=c++11 -fsyntax-only -verify -fexperimental-new-constant-interpreter

// In C++03, integer constant expressions are checked by CheckICE, which treats
// every non-dependent type trait as a constant. When
// __builtin_structured_binding_size was applied to a type that cannot be
// decomposed, Clang emitted an error but still built a TypeTraitExpr without a
// value, and then crashed when it tried to evaluate it.

// GH161082
template <typename Ty, int N = __builtin_structured_binding_size(Ty)> // expected-error {{type 'int' cannot be decomposed}}
struct T {
  static const int value = N;
};

T<int> t1; // expected-note {{in instantiation of default argument for 'T<int>' required here}}

// GH203434
double foo = __builtin_structured_binding_size(double); // expected-error {{type 'double' cannot be decomposed}}

// A type that can be decomposed still yields an integer constant expression.
struct S2 { int a, b; };
typedef int check_direct[__builtin_structured_binding_size(S2) == 2 ? 1 : -1];
T<S2> t2;
typedef int check_default_arg[T<S2>::value == 2 ? 1 : -1];
