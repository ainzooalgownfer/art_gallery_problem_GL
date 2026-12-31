
#ifndef COUPLAGE_H
#define COUPLAGE_H

#include <vector>
#include "../GrapheSimple.h"

class Couplage
{
public:
    std::vector<bool> operator()(const GrapheSimple& g) const
    {
        std::vector<bool> inCover(g.n + 1, false);
        for (const auto& [u, v] : g.aretes)
        {
            if (!inCover[u] && !inCover[v]) 
            {
                inCover[u] = true;
                inCover[v] = true;
            }
        }
        return inCover;
    }
};


#endif