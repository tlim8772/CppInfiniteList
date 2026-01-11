#include <bits/stdc++.h>
#include "Option.cpp"
using namespace std;

// infinite list with optional 

template <typename T>
class InfiniteList {
private:
    static InfiniteList<T>* sentinal;

public:
    Option<T>* h;
    function<InfiniteList<T>*()> t;


    virtual bool isSentinal() {
        return false;
    }

    T head() {
        return h->orElseGet([=] () -> T {return t()->head();});
    }

    InfiniteList<T>* tail() {
        // if a templated function appears after -> must have template keyword
        return h->template transform<InfiniteList<T>*>([=] (T val) -> InfiniteList<T>* {return t();})
            ->orElseGet([=] () -> InfiniteList<T>* {return t()->tail();});
    }

    InfiniteList(T head, function<InfiniteList<T>*()> tail) {
        h = new Option(head);
        t = tail;
    }

    InfiniteList(Option<T>* head, function<InfiniteList<T>*()> tail) {
        h = head;
        t = tail;
    }

    template<typename S>
    static InfiniteList<S>* generate(S seed, function<S(S)> f) {
        return new InfiniteList<S>(seed, [=] () -> InfiniteList<S>* {return generate(f(seed), f);});
    }

    template <typename U>
    U fold(U init, function<U(U, T)> f) {
        if (isSentinal()) return init;
        else {
            return tail()->fold(f(init, head()), f);
        }
    }

    InfiniteList<T>* filter(function<bool(T)> f) {
        if (isSentinal()) return sentinal;
        else {
            return new InfiniteList(h->filter(f), [=] () -> InfiniteList<T>* {return t()->filter(f);});
        }
    }

    template <typename S>
    InfiniteList<S>* transform(function<S(T)> f) {
        if (isSentinal()) return (InfiniteList<S>*) sentinal;
        else {
            return new InfiniteList<S>(h->transform(f), [=] () -> InfiniteList<S>* {return t()->transform(f);});
        }
    }

    template <typename S>
    InfiniteList<S>* flatTransform(function<InfiniteList<S>*(T)> f) {
        if (isSentinal()) return (InfiniteList<S>*) sentinal;
        else {
            InfiniteList<S>* lst = f(head());
            return lst->appendPickle([=] () -> InfiniteList<S>* {return tail()->flatTransform(f);}); 
            // if use append
            // lst->append(tail()->flatTransform(f))
            // resulting in infinite recursion
        }
    }

    InfiniteList<T>* appendPickle(function<InfiniteList<T>*()> f) {
        if (isSentinal()) return f();
        else {
            return new InfiniteList<T>(h, [=] () -> InfiniteList<T>* {return t()->appendPickle(f);});
        }
    }

    InfiniteList<T>* append(InfiniteList<T>* lst) {
        return (isSentinal()) ? lst : new InfiniteList<T>(h, [=] () -> InfiniteList<T>* {return t()->append(lst);});
    }

    //template <typename S>

    InfiniteList<T>* limit (int n) {
        return (n == 0 || isSentinal()) ? sentinal : new InfiniteList<T>(head(), [=] () -> InfiniteList<T>* {return tail()->limit(n - 1);});
    }
    
    void print(int n) {
        if (n == 0 || isSentinal()) cout << "end" << endl;
        else {
            cout << head() << " ";
            tail()->print(n - 1);
        }
    }
};

template <typename T>
class Sentinal : public InfiniteList<T> {
public:
    bool isSentinal() {
        return true;
    }

    Sentinal() : InfiniteList<T>(T(), nullptr) {}
};

template <typename T>
InfiniteList<T>* InfiniteList<T>::sentinal = new Sentinal<T>();




int main() {
    InfiniteList<int>* ints = InfiniteList<int>::generate<int>(0, [] (int x) -> int {return x + 1;});
    ints->filter([] (int x) -> bool {return x % 2 == 0;})->limit(10)->append(ints->filter([] (int x) -> bool {return x % 2 == 1;})->limit(10))
        ->print(20);

    function<InfiniteList<string>*(int)> f = [] (int x) -> InfiniteList<string>* {
        return InfiniteList<string>::generate<string>("a" + to_string(x), [] (string s) -> string {return s;})->limit(3);
    };

    //ints->filter([] (int x) -> bool {return x % 2 == 0;})->flatTransform<string>(f)->limit(27)->print(100);
    //cout << ints->filter([] (int x) -> bool {return x % 2 == 0;})->limit(10)->fold<int>(0, [](int a, int b) -> int {return a + b;});
    //ints->limit(10)->transform<int>([] (int x) -> int {return 2 * x;})->print(100);
}




