#include <bits/stdc++.h>
using namespace std;

template <typename T> 
class Option {
   
public:
    T val;
    static Option<T>* none;

    virtual bool isNone() {
        return false;
    }

 
    Option(T val) {
        this->val = val;
    }

    template <typename S>
    Option<S>* transform(function<S(T)> f) {
        return (isNone()) ? (Option<S>*) none : new Option<S>(f(val));
    }

    Option<T>* filter(function<bool(T)> f) {
        return (isNone() || !f(val)) ? none : this; 
    }

    T orElseGet(function<T()> f) {
        return (isNone()) ? f() : val;
    }
};

template <typename U>
class None : public Option<U> {
public:

    None() : Option<U>(U()) {}

    bool isNone() {
        return true;
    }
};




template <typename T>
Option<T>* Option<T>::none = new None<T>();

