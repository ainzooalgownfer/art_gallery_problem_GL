#ifndef PELEMENT_H_
#define PELEMENT_H_

#include <sstream>
#include <string>

template <class T>
class PElement
{
public:
    T* v;             // valeur
    PElement<T>* s;   // suivant, NULL à la fin

    PElement(T* v, PElement<T>* s) : v(v), s(s) {}

    // number of links
    static int taille(const PElement<T>* l)
    {
        int n = 0;
        for (; l; l = l->s) n++;
        return n;
    }

   
    static const std::string toString(const PElement<T>* l,
        const std::string& start,
        const std::string& separator,
        const std::string& end)
    {
        std::ostringstream o;
        o << start;
        for (; l; l = l->s)
        {
            o << *(l->v);
            if (l->s) o << separator;
        }
        o << end;
        return o.str();
    }

    // first value that satisfies the functor "condition", NULL if there is none
    template <class CONDITION>
    static T* premier(const PElement<T>* l, const CONDITION& condition)
    {
        for (; l; l = l->s)
            if (condition(l->v)) return l->v;
        return NULL;
    }

   
        static void effaceMaillons(PElement<T>* & l)
        {
            while (l)
            {
                PElement<T>* suivant = l->s;
                delete l;
                l = suivant;
            }
        }
};

#endif /* PELEMENT_H_ */        