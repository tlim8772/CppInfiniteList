#include <bits/stdc++.h>
#include <string>
using namespace std;

template <typename T> 
class InfiniteList {
public:
    static InfiniteList<T>* sentinal;

    virtual bool isSentinal() {
        return false;
    } 

    T h;
    function<InfiniteList<T>*()> t;

    T head() {
        if (this == sentinal) throw runtime_error("End of list");
        return h;
    }

    InfiniteList<T>* tail() {
        if (this == sentinal) throw runtime_error("End of list");
        return t();
    }

    InfiniteList(T head, function<InfiniteList*()> tail) {
        this->h = head;
        this->t = tail;
    }

    template <typename S> 
    static InfiniteList<S>* generate(S seed, function<S(S)> func) {
        function<InfiniteList<S>*()> tail = [=] () -> InfiniteList<S>* {return generate(func(seed), func);};
        return new InfiniteList(seed, tail);
    }

    static InfiniteList<T>* allSame(T head) {
        return new InfiniteList<T>(head, [head] () -> InfiniteList<T>* {return allSame(head);});
    }


    InfiniteList<T>* limit(int n) {
        if (n == 0 || this->isSentinal()) return sentinal;
        else {
            return new InfiniteList(head(), [this, n] () -> InfiniteList<T>* {return tail()->limit(n - 1);});
        }
    }

    InfiniteList<T>* append(InfiniteList<T>* lst) {
        if (this->isSentinal()) return lst;
        return new InfiniteList<T>(head(), [this, lst] () -> InfiniteList<T>* {return tail()->append(lst);});
    }

    InfiniteList<T>* append_pickle(function<InfiniteList<T>*()> f) {
        if (this->isSentinal()) return f();
        return new InfiniteList<T>(head(), [this, f] () -> InfiniteList<T>* {return tail()->append_pickle(f);});
    }

    template<typename S>
    InfiniteList<S>* map(function<S(T)> mapper) {
        if (this->isSentinal()) return (InfiniteList<S>*) sentinal;
        else return new InfiniteList<S>(mapper(head()), [this, mapper] () -> InfiniteList<S>* {return tail()->map(mapper);});
    }

    template <typename S>
    InfiniteList<S>* flatMap(function<InfiniteList<S>*(T)> f) {
        if (this->isSentinal()) return (InfiniteList<S>*) sentinal;
        return f(head())->append_pickle([this, f] () -> InfiniteList<S>* {return tail()->flatMap(f);});
        
    }

    void print(int n) {
        if (n == 0 || this->isSentinal()) {
            //cout << "op0" << endl;
            cout << "end" << endl;
        }
        else {
            //cout << "op1" << endl;
            cout << head() << " ";
            tail()->print(n - 1);
        }
    }
};

template <typename T>
class Sentinal : public InfiniteList<T> {
public:
    Sentinal() : InfiniteList<T>(T(), nullptr) {
        
    }

    bool isSentinal() {
        return true;
    }
};

// for each S, will run this code, so InfLst<int>, InfLst<string> all have different sentinals !!
template <typename S>
InfiniteList<S>* InfiniteList<S>::sentinal = new Sentinal<S>();

int main() {
    InfiniteList<int>* ints = InfiniteList<int>::generate<int>(0, [](int x) -> int {return x + 1;});
    InfiniteList<int>* ints2 = InfiniteList<int>::generate<int>(0, [](int x) -> int {return x + 1;})->limit(100);
    
    //InfiniteList<string>* test = InfiniteList<string>::allSame("hello")->limit(2);
    //test->print(10);

    function<InfiniteList<string>*(int)> f = [] (int x) -> InfiniteList<string>* {
        return InfiniteList<string>::allSame("a" + to_string(x))->limit(3);
    };
    
    ints->flatMap(f)->print(9);
    
   
}