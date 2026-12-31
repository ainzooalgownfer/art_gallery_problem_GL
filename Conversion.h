#pragma once
#include <algorithm>
#include <map>
#include "Graphe.h"
#include "GrapheSimple.h"

// turn M. Michel's Graphe into a GrapheSimple
class Conversion
{
public:
    template <class S, class T>
    GrapheSimple operator()(const Graphe<S, T>& graphe) const
    {
        GrapheSimple g;
        g.n = 0;

        // read the key of each vertex (the map sorts them)
        std::map<int, int> numero; // key -> number
        for (PElement<Sommet<T>>* p = graphe.lSommets; p; p = p->s)
            numero[p->v->clef] = 0;

        // give the numbers 1 to n
        for (auto& [clef, num] : numero)
            num = ++g.n;

        // copy each edge, with the new numbers
        for (PElement<Arete<S, T>>* p = graphe.lAretes; p; p = p->s)
        {
            int clefU = p->v->debut()->clef;
            int clefV = p->v->fin()->clef;
            g.aretes.push_back({ numero[clefU], numero[clefV] });
        }

        // the prof's list is in reverse order: put it back in order
        std::reverse(g.aretes.begin(), g.aretes.end());
        return g;
    }
};