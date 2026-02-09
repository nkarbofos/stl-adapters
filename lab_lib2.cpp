#include <iostream>
#include <vector>
#include <set>
#include <iterator>
#include <functional>
#include <vector>
#include <concepts>
#include <variant>
#include <any>
#include <map>
#include <string>
#include <exception>


template<typename T>
constexpr void CheckRule3() {
    T obj1();
    T obj2(obj1);
    T obj3 = obj1;
}

template<typename T>
constexpr void CheckIteratorConstructors() {
    T obj();
    typename T::iterator it1 = obj.begin();
    typename T::iterator it2(it1);
    typename T::iterator it3 = it1;
}

template<typename T>
constexpr bool CheckNode() {
    T obj();
    typename T::iterator it1 = obj.begin();
    std::pair<typename T::key_type, typename T::value_type> node = *it1;
    return true;
}

template<class T>
concept HasRule3 = requires() {CheckRule3<T>();};
template<class T>
concept HasKeyType = requires(T::key_type) {true;};
template<class T>
concept HasValueType = requires(T::value_type) {true;};
// template<class T>
// concept HasNodeType = std::convertible_to<T, *std::pair<typename T::key_type, typename T::value_type>
template<class T>
concept HasBegin = requires(const T& obj) {obj.begin();};
template<class T>
concept HasEnd = requires(const T& obj) {obj.end();};
template<class T>
concept HasIterator = requires(T::iterator) {true;};
template<class T>
concept HasIteratorConstructors = requires() {CheckIteratorConstructors<T>();};
template<class T>
concept HasIteratorPlusPlus = requires(T::iterator it) {++it;};
template<class T>
concept HasIteratorMinusMinus = requires(T::iterator it) {--it;};
template<class T>
concept HasIteratorStar = requires(T::iterator it) {*it;};
template<class T>
concept HasIteratorEquality = requires(T::iterator it1, T::iterator it2) {it1 == it2;};
template<class T>
concept HasIteratorInequality = requires(T::iterator it1, T::iterator it2) {it1 != it2;};

template<HasRule3 T>
constexpr bool CheckHasRule3(const T& a) {return true;}
template<HasKeyType T>
constexpr bool CheckHasKeyType(const T& a) {return true;}
template<HasValueType T>
constexpr bool CheckHasValueType(const T& a) {return true;}
// template<class T>
// constexpr bool CheckHasNodeType(const T& a) {return true;}
template<HasBegin T>
constexpr bool CheckHasBegin(const T& a) {return true;}
template<HasEnd T>
constexpr bool CheckHasEnd(const T& a) {return true;}
template<HasIterator T>
constexpr bool CheckHasIterator(const T& a) {return true;}
template<HasIteratorConstructors T>
constexpr bool CheckHasIteratorConstructors(const T& a) {return true;}
template<HasIteratorPlusPlus T>
constexpr bool CheckHasIteratorPlusPlus(const T& a) {return true;}
template<HasIteratorMinusMinus T>
constexpr bool CheckHasIteratorMinusMinus(const T& a) {return true;}
template<HasIteratorStar T>
constexpr bool CheckHasIteratorStar(const T& a) {return true;}
template<HasIteratorEquality T>
constexpr bool CheckHasIteratorEquality(const T& a) {return true;}
template<HasIteratorInequality T>
constexpr bool CheckHasIteratorInequality(const T& a) {return true;}

template<class T>
constexpr bool CheckHasRule3(const T& a) {return false;}
template<class T>
constexpr bool CheckHasKeyType(const T& a) {return false;}
template<class T>
constexpr bool CheckHasValueType(const T& a) {return false;}
template<class T>
constexpr bool CheckHasNodeType(const T& a) {return false;}
template<class T>
constexpr bool CheckHasBegin(const T& a) {return false;}
template<class T>
constexpr bool CheckHasEnd(const T& a) {return false;}
template<class T>
constexpr bool CheckHasIterator(const T& a) {return false;}
template<class T>
constexpr bool CheckHasIteratorConstructors(const T& a) {return false;}
template<class T>
constexpr bool CheckHasIteratorPlusPlus(const T& a) {return false;}
template<class T>
constexpr bool CheckHasIteratorMinusMinus(const T& a) {return false;}
template<class T>
constexpr bool CheckHasIteratorStar(const T& a) {return false;}
template<class T>
constexpr bool CheckHasIteratorEquality(const T& a) {return false;}
template<class T>
constexpr bool CheckHasIteratorInequality(const T& a) {return false;}



template<typename FuncT>
class TransformDecl {
public:
    explicit TransformDecl(FuncT f) : func(f) {}
    FuncT func;
};

template<typename FuncT>
class FilterDecl {
public:
    explicit FilterDecl(FuncT f) : func(f) {}
    FuncT func;
};

class TakeDecl {
public:
    explicit TakeDecl(int n) : num(n) {}
    int num;
};

class DropDecl {
public:
    explicit DropDecl(int n) : num(n) {}
    int num;
};

class ReverseDecl {
public:
    ReverseDecl() = default;
};

class KeysDecl {
public:
    KeysDecl() = default;
};

class ValuesDecl {
public:
    ValuesDecl() = default;
};

//########################################################################################

template<class ContainerT, class TransformFuncT>
class TransformAdapter {
public:
    using value_type = typename ContainerT::value_type;
    using difference_type = std::ptrdiff_t;
    using pointer = value_type*;
    using reference = value_type&;
    using iterator_type = typename ContainerT::iterator;

    //using TransformFuncT = std::function<FuncReturnT(FuncReturnT)>;

    //###########################################################################################

    class iterator {
    public:
        using value_type = typename ContainerT::value_type;
        using difference_type = std::ptrdiff_t;
        using pointer = value_type*;
        using reference = value_type&;
        using iterator_category = std::forward_iterator_tag;

        using iterator_type = typename ContainerT::iterator;
        using transform_type = TransformFuncT;

        iterator() = default;

        iterator(iterator_type iterator, const transform_type* trans, const iterator_type* fi, const iterator_type* li) {
            it = iterator;
            transform_func_ptr = trans;
            first_iter_ptr = fi;
            last_iter_ptr = li;
        }

        iterator& operator=(const iterator& other) {
            it = other.it;
            transform_func_ptr = other.transform_func_ptr;
            first_iter_ptr = other.first_iter_ptr;
            last_iter_ptr = other.last_iter_ptr;

            return *this;
        }

        iterator(const iterator& other) {
            *this = other;
        }


        iterator& operator++() {
            ++it;
            return *this;
        }

        iterator& operator--() {
            --it;
            return *this;
        }

        auto operator*() {
            return (*transform_func_ptr)(*it);
        }

        bool operator==(const iterator& other) const {
            return it == other.it;
        }

        bool operator!=(const iterator& other) const {
            return it != other.it;
        }

    //#######################################
    //private:
        iterator_type it;
        const transform_type* transform_func_ptr;
        const iterator_type* first_iter_ptr;
        const iterator_type* last_iter_ptr;
    };

    //########################################################################################
    
    explicit TransformAdapter() {
        container_ptr = nullptr;
    }

    explicit TransformAdapter(ContainerT& c, TransformFuncT f) {
        container_ptr = &c;
        transform_func = f;
        CheckRequirements();
        
        first_iter_init = (*container_ptr).begin();
        last_iter_init = --(*container_ptr).end();

        first_iter = iterator(first_iter_init, &transform_func, &first_iter_init, &last_iter_init);
        last_iter = iterator(last_iter_init, &transform_func, &first_iter_init, &last_iter_init);
    }

    TransformAdapter& operator=(const ContainerT& other) {
        container_ptr = other.container_ptr;
        transform_func = other.transform_func;
        first_iter_init = other.first_iter_init;
        last_iter_init = other.last_iter_init;

        first_iter = other.first_iter;
        last_iter = other.last_iter;
    }

    void CheckRequirements() {
        ContainerT obj = *container_ptr;
        static_assert(CheckHasValueType(obj), "No value_type found");
        static_assert(CheckHasBegin(obj), "No begin() found");
        static_assert(CheckHasEnd(obj), "No end() found");
        static_assert(CheckHasIterator(obj), "No iterator found");
        static_assert(CheckHasIteratorPlusPlus(obj), "No operator++ for iterator found");
        static_assert(CheckHasIteratorMinusMinus(obj), "No operator-- for iterator found");
        static_assert(CheckHasIteratorStar(obj), "No operator* for iterator found");
        static_assert(CheckHasIteratorEquality(obj), "No operator== for iterator found");
        static_assert(CheckHasIteratorInequality(obj), "No operator!= for iterator found");
    }
    
    iterator begin() const {
        iterator output_first(first_iter.it, &transform_func, &first_iter.it, &last_iter.it);
        return output_first;
    }

    iterator end() const {
        iterator_type last_iter_end = last_iter.it;
        ++last_iter_end;
        iterator output_last(last_iter_end, &transform_func, &first_iter.it, &last_iter.it);

        return output_last;
    }

//###############################################################
//private:
    using transform_type = TransformFuncT;

    ContainerT* container_ptr;
    transform_type transform_func;

    iterator first_iter;
    iterator last_iter;
    iterator_type first_iter_init;
    iterator_type last_iter_init;

    friend auto operator|(TransformAdapter& adapter, TransformDecl<TransformFuncT>& tr);
};


//#########################################################################################################
//#########################################################################################################


template<class ContainerT, class FilterFuncT>
class FilterAdapter {
public:
    using value_type = typename ContainerT::value_type;
    using difference_type = std::ptrdiff_t;
    using pointer = value_type*;
    using reference = value_type&;
    using iterator_type = typename ContainerT::iterator;

    //###########################################################################################

    class iterator {
    public:
        using value_type = typename ContainerT::value_type;
        using difference_type = std::ptrdiff_t;
        using pointer = value_type*;
        using reference = value_type&;
        using iterator_category = std::forward_iterator_tag;

        using iterator_type = typename ContainerT::iterator;
        using filter_type = FilterFuncT;

        iterator() = default;

        iterator(iterator_type iterator, const filter_type* filt, const iterator_type* fi, const iterator_type* li) {
            it = iterator;
            filter_func_ptr = filt;
            first_iter_ptr = fi;
            last_iter_ptr = li;
        }

        iterator& operator=(const iterator& other) {
            it = other.it;
            filter_func_ptr = other.filter_func_ptr;
            first_iter_ptr = other.first_iter_ptr;
            last_iter_ptr = other.last_iter_ptr;

            return *this;
        }

        iterator(const iterator& other) {
            *this = other;
        }


        iterator& operator++() {
            ++it;

            iterator_type first_iter_end = *first_iter_ptr;
            iterator_type last_iter_end = *last_iter_ptr;
            --first_iter_end;
            ++last_iter_end;
            if(it == first_iter_end || it == last_iter_end) {
                return *this;
            }

            if(!checkFilter(*it)) {
                return ++(*this);
            } else {
                return *this;
            }
        }

        iterator& operator--() {
            --it;

            iterator_type first_iter_end = *first_iter_ptr;
            iterator_type last_iter_end = *last_iter_ptr;
            --first_iter_end;
            ++last_iter_end;
            if(it == first_iter_end || it == last_iter_end) {
                return *this;
            }

            if(!checkFilter(*it)) {
                return --(*this);
            } else {
                return *this;
            }
        }

        auto operator*() {
            operatorStarPrecautions();
            return *it;
        }

        void operatorStarPrecautions() {
            if(!checkFilter(*it)) {
                ++(*this);
            }
        }

        bool operator==(const iterator& other) const {
            return it == other.it;
        }

        bool operator!=(const iterator& other) const {
            return it != other.it;
        }

    //#######################################
    //private:
        iterator_type it;
        const filter_type* filter_func_ptr;
        const iterator_type* first_iter_ptr;
        const iterator_type* last_iter_ptr;

        bool checkFilter(auto val) {
            return (*filter_func_ptr)(val);
        }
    };

    //########################################################################################
    
    explicit FilterAdapter() {
        container_ptr = nullptr;
    }

    explicit FilterAdapter(ContainerT& c, FilterFuncT f) {
        container_ptr = &c;
        filter_func = f;
        CheckRequirements();
        
        first_iter_init = (*container_ptr).begin();
        last_iter_init = --(*container_ptr).end();

        first_iter = iterator(first_iter_init, &filter_func, &first_iter_init, &last_iter_init);
        last_iter = iterator(last_iter_init, &filter_func, &first_iter_init, &last_iter_init);
    }

    FilterAdapter& operator=(const ContainerT& other) {
        container_ptr = other.container_ptr;
        filter_func = other.filter_func;

        first_iter_init = other.first_iter_init;
        last_iter_init = other.last_iter_init;
        first_iter = other.first_iter;
        last_iter = other.last_iter;
    }

    void CheckRequirements() {
        ContainerT obj = *container_ptr;
        static_assert(CheckHasRule3(obj), "No Rule 3 constructors found");
        static_assert(CheckHasValueType(obj), "No value_type found");
        static_assert(CheckHasBegin(obj), "No begin() found");
        static_assert(CheckHasEnd(obj), "No end() found");
        static_assert(CheckHasIterator(obj), "No iterator found");
        static_assert(CheckHasIteratorConstructors(obj), "No Rule 3 constructors for iterator found");
        static_assert(CheckHasIteratorPlusPlus(obj), "No operator++ for iterator found");
        static_assert(CheckHasIteratorMinusMinus(obj), "No operator-- for iterator found");
        static_assert(CheckHasIteratorStar(obj), "No operator* for iterator found");
        static_assert(CheckHasIteratorEquality(obj), "No operator== for iterator found");
        static_assert(CheckHasIteratorInequality(obj), "No operator!= for iterator found");
    }
    
    iterator begin() const {
        iterator output_first(first_iter.it, &filter_func, &first_iter.it, &last_iter.it);
        return output_first;
    }

    iterator end() const {
        iterator_type last_iter_end = last_iter.it;
        ++last_iter_end;
        iterator output_last(last_iter_end, &filter_func, &first_iter.it, &last_iter.it);

        return output_last;
    }

//###############################################################
//private:
    using filter_type = FilterFuncT;

    ContainerT* container_ptr;
    filter_type filter_func;

    iterator first_iter;
    iterator last_iter;
    iterator_type first_iter_init;
    iterator_type last_iter_init;

    friend auto operator|(FilterAdapter& adapter, FilterDecl<FilterFuncT>& f);
};

//#########################################################################################################
//#########################################################################################################


template<class ContainerT>
class TakeDropAdapter {
public:
    using value_type = typename ContainerT::value_type;
    using difference_type = std::ptrdiff_t;
    using pointer = value_type*;
    using reference = value_type&;
    using iterator_type = typename ContainerT::iterator;

    //###########################################################################################

    class iterator {
    public:
        using value_type = typename ContainerT::value_type;
        using difference_type = std::ptrdiff_t;
        using pointer = value_type*;
        using reference = value_type&;
        using iterator_category = std::forward_iterator_tag;

        using iterator_type = typename ContainerT::iterator;

        iterator() = default;

        iterator(iterator_type iterator, const iterator_type* fi, const iterator_type* li) {
            it = iterator;
            first_iter_ptr = fi;
            last_iter_ptr = li;
        }

        iterator& operator=(const iterator& other) {
            it = other.it;
            first_iter_ptr = other.first_iter_ptr;
            last_iter_ptr = other.last_iter_ptr;
            
            return *this;
        }

        iterator(const iterator& other) {
            *this = other;
        }

        iterator& operator++() {
            ++it;
            return *this;
        }

        iterator& operator--() {
            --it;
            return *this;
        }

        auto operator*() {
            return *it;
        }

        bool operator==(const iterator& other) const {
            return it == other.it;
        }

        bool operator!=(const iterator& other) const {
            return it != other.it;
        }

    //#######################################
    //private:
        iterator_type it;
        const iterator_type* first_iter_ptr;
        const iterator_type* last_iter_ptr;
    };

    //########################################################################################
    
    explicit TakeDropAdapter() {
        container_ptr = nullptr;
    }

    explicit TakeDropAdapter(ContainerT& c) {
        CheckRequirements();

        container_ptr = &c;
        first_iter_init = (*container_ptr).begin();
        last_iter_init = --(*container_ptr).end();

        first_iter = iterator(first_iter_init, &first_iter_init, &last_iter_init);
        last_iter = iterator(last_iter_init, &first_iter_init, &last_iter_init);
    }

    TakeDropAdapter& operator=(const ContainerT& other) {
        container_ptr = other.container_ptr;

        first_iter = other.first_iter;
        last_iter = other.last_iter;
        first_iter_init = other.first_iter_init;
        last_iter_init = other.last_iter_init;
    }

    void CheckRequirements() {
        ContainerT obj;
        static_assert(CheckHasValueType(obj), "No value_type found");
        static_assert(CheckHasBegin(obj), "No begin() found");
        static_assert(CheckHasEnd(obj), "No end() found");
        static_assert(CheckHasIterator(obj), "No iterator found");
        static_assert(CheckHasIteratorPlusPlus(obj), "No operator++ for iterator found");
        static_assert(CheckHasIteratorMinusMinus(obj), "No operator-- for iterator found");
        static_assert(CheckHasIteratorStar(obj), "No operator* for iterator found");
        static_assert(CheckHasIteratorEquality(obj), "No operator== for iterator found");
        static_assert(CheckHasIteratorInequality(obj), "No operator!= for iterator found");
    }
    
    iterator begin() const {
        iterator output_first(first_iter.it, &first_iter.it, &last_iter.it);
        return output_first;
    }

    iterator end() const {
        iterator_type last_iter_end = last_iter.it;
        ++last_iter_end;
        iterator output_last(last_iter_end, &first_iter.it, &last_iter.it);

        return output_last;
    }

    TakeDropAdapter& take(int num) {
        iterator iter = first_iter;
        for(int i = 0; i < num - 1; ++i) {
            ++iter;
        }
        last_iter = iter;

        return *this;
    }

    TakeDropAdapter& drop(int num) {
        for(int i = 0; i < num; ++i) {
            --last_iter;
        }
        return *this;
    }

//###############################################################
//private:

    ContainerT* container_ptr;

    iterator first_iter;
    iterator last_iter;
    iterator_type first_iter_init;
    iterator_type last_iter_init;

    friend auto operator|(TakeDropAdapter& adapter, TakeDecl& t);
    friend auto operator|(TakeDropAdapter& adapter, DropDecl& t);
};


//#########################################################################################################
//#########################################################################################################


template<class ContainerT>
class KeysAdapter {
public:
    using value_type = typename ContainerT::value_type;
    using difference_type = std::ptrdiff_t;
    using pointer = value_type*;
    using reference = value_type&;
    using iterator_type = typename ContainerT::iterator;

    //###########################################################################################

    class iterator {
    public:
        using value_type = typename ContainerT::value_type;
        using difference_type = std::ptrdiff_t;
        using pointer = value_type*;
        using reference = value_type&;
        using iterator_category = std::forward_iterator_tag;

        using iterator_type = typename ContainerT::iterator;

        iterator() = default;

        iterator(iterator_type iterator, const iterator_type* fi, const iterator_type* li) {
            it = iterator;
            first_iter_ptr = fi;
            last_iter_ptr = li;
        }

        iterator& operator=(const iterator& other) {
            it = other.it;
            first_iter_ptr = other.first_iter_ptr;
            last_iter_ptr = other.last_iter_ptr;
            
            return *this;
        }

        iterator(const iterator& other) {
            *this = other;
        }

        iterator& operator++() {
            ++it;
            return *this;
        }

        iterator& operator--() {
            --it;
            return *this;
        }

        auto operator*() {
            return (*it).first;
        }

        bool operator==(const iterator& other) const {
            return it == other.it;
        }

        bool operator!=(const iterator& other) const {
            return it != other.it;
        }

    //#######################################
    //private:
        iterator_type it;
        const iterator_type* first_iter_ptr;
        const iterator_type* last_iter_ptr;
    };

    //########################################################################################
    
    explicit KeysAdapter() {
        container_ptr = nullptr;
    }

    explicit KeysAdapter(ContainerT& c) {
        CheckRequirements();

        container_ptr = &c;
        first_iter_init = (*container_ptr).begin();
        last_iter_init = --(*container_ptr).end();

        first_iter = iterator(first_iter_init, &first_iter_init, &last_iter_init);
        last_iter = iterator(last_iter_init, &first_iter_init, &last_iter_init);
    }

    KeysAdapter& operator=(const ContainerT& other) {
        container_ptr = other.container_ptr;

        first_iter = other.first_iter;
        last_iter = other.last_iter;
        first_iter_init = other.first_iter_init;
        last_iter_init = other.last_iter_init;
    }

    void CheckRequirements() {
        ContainerT obj;
        static_assert(CheckHasValueType(obj), "No value_type found");
        static_assert(CheckHasBegin(obj), "No begin() found");
        static_assert(CheckHasEnd(obj), "No end() found");
        static_assert(CheckHasIterator(obj), "No iterator found");
        static_assert(CheckHasIteratorPlusPlus(obj), "No operator++ for iterator found");
        static_assert(CheckHasIteratorMinusMinus(obj), "No operator-- for iterator found");
        static_assert(CheckHasIteratorStar(obj), "No operator* for iterator found");
        static_assert(CheckHasIteratorEquality(obj), "No operator== for iterator found");
        static_assert(CheckHasIteratorInequality(obj), "No operator!= for iterator found");
    }
    
    iterator begin() const {
        iterator output_first(first_iter.it, &first_iter.it, &last_iter.it);
        return output_first;
    }

    iterator end() const {
        iterator_type last_iter_end = last_iter.it;
        ++last_iter_end;
        iterator output_last(last_iter_end, &first_iter.it, &last_iter.it);

        return output_last;
    }

//###############################################################
//private:

    ContainerT* container_ptr;

    iterator first_iter;
    iterator last_iter;
    iterator_type first_iter_init;
    iterator_type last_iter_init;

    friend auto operator|(KeysAdapter& adapter, KeysDecl& t);
};


//#########################################################################################################
//#########################################################################################################


template<class ContainerT>
class ValuesAdapter {
public:
    using value_type = typename ContainerT::value_type;
    using difference_type = std::ptrdiff_t;
    using pointer = value_type*;
    using reference = value_type&;
    using iterator_type = typename ContainerT::iterator;

    //###########################################################################################

    class iterator {
    public:
        using value_type = typename ContainerT::value_type;
        using difference_type = std::ptrdiff_t;
        using pointer = value_type*;
        using reference = value_type&;
        using iterator_category = std::forward_iterator_tag;

        using iterator_type = typename ContainerT::iterator;

        iterator() = default;

        iterator(iterator_type iterator, const iterator_type* fi, const iterator_type* li) {
            it = iterator;
            first_iter_ptr = fi;
            last_iter_ptr = li;
        }

        iterator& operator=(const iterator& other) {
            it = other.it;
            first_iter_ptr = other.first_iter_ptr;
            last_iter_ptr = other.last_iter_ptr;
            
            return *this;
        }

        iterator(const iterator& other) {
            *this = other;
        }

        iterator& operator++() {
            ++it;
            return *this;
        }

        iterator& operator--() {
            --it;
            return *this;
        }

        auto operator*() {
            return (*it).second;
        }

        bool operator==(const iterator& other) const {
            return it == other.it;
        }

        bool operator!=(const iterator& other) const {
            return it != other.it;
        }

    //#######################################
    //private:
        iterator_type it;
        const iterator_type* first_iter_ptr;
        const iterator_type* last_iter_ptr;
    };

    //########################################################################################
    
    explicit ValuesAdapter() {
        container_ptr = nullptr;
    }

    explicit ValuesAdapter(ContainerT& c) {
        CheckRequirements();

        container_ptr = &c;
        first_iter_init = (*container_ptr).begin();
        last_iter_init = --(*container_ptr).end();

        first_iter = iterator(first_iter_init, &first_iter_init, &last_iter_init);
        last_iter = iterator(last_iter_init, &first_iter_init, &last_iter_init);
    }

    ValuesAdapter& operator=(const ContainerT& other) {
        container_ptr = other.container_ptr;

        first_iter = other.first_iter;
        last_iter = other.last_iter;
        first_iter_init = other.first_iter_init;
        last_iter_init = other.last_iter_init;
    }

    void CheckRequirements() {
        ContainerT obj;
        static_assert(CheckHasValueType(obj), "No value_type found");
        static_assert(CheckHasBegin(obj), "No begin() found");
        static_assert(CheckHasEnd(obj), "No end() found");
        static_assert(CheckHasIterator(obj), "No iterator found");
        static_assert(CheckHasIteratorPlusPlus(obj), "No operator++ for iterator found");
        static_assert(CheckHasIteratorMinusMinus(obj), "No operator-- for iterator found");
        static_assert(CheckHasIteratorStar(obj), "No operator* for iterator found");
        static_assert(CheckHasIteratorEquality(obj), "No operator== for iterator found");
        static_assert(CheckHasIteratorInequality(obj), "No operator!= for iterator found");
    }
    
    iterator begin() const {
        iterator output_first(first_iter.it, &first_iter.it, &last_iter.it);
        return output_first;
    }

    iterator end() const {
        iterator_type last_iter_end = last_iter.it;
        ++last_iter_end;
        iterator output_last(last_iter_end, &first_iter.it, &last_iter.it);

        return output_last;
    }

//###############################################################
//private:

    ContainerT* container_ptr;

    iterator first_iter;
    iterator last_iter;
    iterator_type first_iter_init;
    iterator_type last_iter_init;

    friend auto operator|(ValuesAdapter& adapter, KeysDecl& t);
};


//#########################################################################################################
//#########################################################################################################


template<class ContainerT>
class ReverseAdapter {
public:
    using value_type = typename ContainerT::value_type;
    using difference_type = std::ptrdiff_t;
    using pointer = value_type*;
    using reference = value_type&;
    using iterator_type = typename ContainerT::iterator;

    //###########################################################################################

    class iterator {
    public:
        using value_type = typename ContainerT::value_type;
        using difference_type = std::ptrdiff_t;
        using pointer = value_type*;
        using reference = value_type&;
        using iterator_category = std::forward_iterator_tag;

        using iterator_type = typename ContainerT::iterator;

        iterator() = default;

        iterator(iterator_type iterator, const iterator_type* fi, const iterator_type* li) {
            it = iterator;
            first_iter_ptr = fi;
            last_iter_ptr = li;
        }

        iterator& operator=(const iterator& other) {
            it = other.it;
            first_iter_ptr = other.first_iter_ptr;
            last_iter_ptr = other.last_iter_ptr;
            
            return *this;
        }

        iterator(const iterator& other) {
            *this = other;
        }

        iterator& operator++() {
            --it;
            return *this;
        }

        iterator& operator--() {
            ++it;
            return *this;
        }

        auto operator*() {
            return *it;
        }

        bool operator==(const iterator& other) const {
            return it == other.it;
        }

        bool operator!=(const iterator& other) const {
            return it != other.it;
        }

    //#######################################
    //private:
        iterator_type it;
        const iterator_type* first_iter_ptr;
        const iterator_type* last_iter_ptr;
    };

    //########################################################################################
    
    explicit ReverseAdapter() {
        container_ptr = nullptr;
    }

    explicit ReverseAdapter(ContainerT& c) {
        CheckRequirements();

        container_ptr = &c;
        first_iter_init = (*container_ptr).begin();
        last_iter_init = --(*container_ptr).end();

        first_iter = iterator(first_iter_init, &first_iter_init, &last_iter_init);
        last_iter = iterator(last_iter_init, &first_iter_init, &last_iter_init);
    }

    ReverseAdapter& operator=(const ContainerT& other) {
        container_ptr = other.container_ptr;

        first_iter = other.first_iter;
        last_iter = other.last_iter;
        first_iter_init = other.first_iter_init;
        last_iter_init = other.last_iter_init;
    }

    void CheckRequirements() {
        ContainerT obj;
        static_assert(CheckHasValueType(obj), "No value_type found");
        static_assert(CheckHasBegin(obj), "No begin() found");
        static_assert(CheckHasEnd(obj), "No end() found");
        static_assert(CheckHasIterator(obj), "No iterator found");
        static_assert(CheckHasIteratorPlusPlus(obj), "No operator++ for iterator found");
        static_assert(CheckHasIteratorMinusMinus(obj), "No operator-- for iterator found");
        static_assert(CheckHasIteratorStar(obj), "No operator* for iterator found");
        static_assert(CheckHasIteratorEquality(obj), "No operator== for iterator found");
        static_assert(CheckHasIteratorInequality(obj), "No operator!= for iterator found");
    }
    
    iterator begin() const {
        iterator output_last(last_iter.it, &first_iter.it, &last_iter.it);
        return output_last;
    }

    iterator end() const {
        iterator_type first_iter_begin = first_iter.it;
        --first_iter_begin;
        iterator output_first(first_iter_begin, &first_iter.it, &last_iter.it);

        return output_first;
    }

//###############################################################
//private:

    ContainerT* container_ptr;

    iterator first_iter;
    iterator last_iter;
    iterator_type first_iter_init;
    iterator_type last_iter_init;

    friend auto operator|(ReverseAdapter& adapter, ReverseDecl& t);
};

//#########################################################################################################
//#########################################################################################################



template<typename FuncT>
auto transform(FuncT f) {
    return TransformDecl<FuncT>(f);
}

template<typename FuncT>
auto filter(FuncT f) {
    return FilterDecl<FuncT>(f);
}

auto take(int num) {
    return TakeDecl(num);
}

auto drop(int num) {
    return DropDecl(num);
}

auto reverse() {
    return ReverseDecl();
}

auto keys() {
    return KeysDecl();
}

auto values() {
    return ValuesDecl();
}


//###################################################################################


template<typename ContainerT, typename Tr>
auto& operator|(ContainerT& container, const TransformDecl<Tr>& tr) {
    static TransformAdapter adapter(container, tr.func);
    return adapter;
}

template<typename ContainerT, typename Fi>
auto& operator|(ContainerT& container, const FilterDecl<Fi>& fi) {
    static FilterAdapter adapter(container, fi.func);
    return adapter;
}

template<typename ContainerT>
TakeDropAdapter<ContainerT> operator|(ContainerT& container, const TakeDecl& t) {
    static TakeDropAdapter<ContainerT> adapter(container);
    return adapter.take(t.num);
}

template<typename ContainerT>
TakeDropAdapter<ContainerT> operator|(ContainerT& container, const DropDecl& t) {
    static TakeDropAdapter<ContainerT> adapter(container);
    return adapter.drop(t.num);
}

template<typename ContainerT>
ReverseAdapter<ContainerT> operator|(ContainerT& container, const ReverseDecl& t) {
    static ReverseAdapter<ContainerT> adapter(container);
    return adapter;
}

template<typename ContainerT>
KeysAdapter<ContainerT> operator|(ContainerT& container, const KeysDecl& t) {
    static KeysAdapter<ContainerT> adapter(container);
    return adapter;
}

template<typename ContainerT>
ValuesAdapter<ContainerT> operator|(ContainerT& container, const ValuesDecl& t) {
    static ValuesAdapter<ContainerT> adapter(container);
    return adapter;
}

//################################################################

int main()
{
    std::map<std::string, int> v;
    v["aa"] = 1;
    v["bb"] = 2;
    v["cc"] = 3;
    v["dd"] = 4;
    v["ee"] = 5;

    // for(int i : v | transform([](std::pair<std::string, int> i){return std::make_pair(i.first, (i.second) * (i.second));}) | filter([](std::pair<std::string, int> i){return (i.second != 9);}) | reverse() | keys())
    //     std::cout << i << " ";

    for(int i : v | values())
        std::cout << i << " ";

    // std::vector<int> v = {1,2,3,4,5};
    // for(int i : v | transform([](int i){return i*i;}) | filter([](int i){return (i != 9);}) | reverse())
    //     std::cout << i << " ";

    //std::cout << CheckHasNodeType(v3) << "\n";
    //CheckNode<A>();
    // auto it1 = v2.begin();
    // std::pair<std::set<int>::key_type, std::set<int>::value_type> node = *it1;
    // std::cout << node.first << " " << node.second << "\n";
}