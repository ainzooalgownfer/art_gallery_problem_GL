#ifndef PRIMALDUAL_H_
#define PRIMALDUAL_H_


#include <vector>
#include <algorithm>
#include "../GrapheSimple.h" 

//  cover & LB on OPT
struct ResultatPrimalDual
{
    std::vector<bool> inCover;
    int borneInf;
};

// Primal-dual: raise the price of an edge until a vertex has no budget left
class PrimalDual
{
public:
    ResultatPrimalDual operator()(const GrapheSimple& g) const
    {
        ResultatPrimalDual r{ std::vector<bool>(g.n + 1, false), 0 };
        std::vector<int> reste(g.n + 1, 1);

        
        for (const auto& [u, v] : g.aretes)
        {
           
            if (r.inCover[u] || r.inCover[v]) continue;

            // the price: the smaller of the two budgets
            int y = std::min(reste[u], reste[v]);

            // both ends pay the price
            reste[u] -= y;
            reste[v] -= y;

           // LB
            r.borneInf += y;

            // no budget left: the vertex becomes a guard
            if (reste[u] == 0) r.inCover[u] = true;
            if (reste[v] == 0) r.inCover[v] = true;
        }

        return r;
    }
};



#endif 