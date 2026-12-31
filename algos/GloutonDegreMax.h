#ifndef GLOUTONDEGREMAX_H_
#define GLOUTONDEGREMAX_H_


#include <vector>
#include "../GrapheSimple.h"

// Greedy algorithm: always choose the vertex with the most uncovered edges
class GloutonDegreMax
{
public:
    std::vector<bool> operator()(const GrapheSimple& g) const
    {
      
        std::vector<bool> inCover(g.n + 1, false);
        std::vector<std::vector<int>> voisins(g.n + 1);
        // the number of uncovered edges of each vertex
        std::vector<int> degre(g.n + 1, 0);

     
        for (const auto& [u, v] : g.aretes)
        {
            
            voisins[u].push_back(v);
            voisins[v].push_back(u);
            degre[u]++;
            degre[v]++;
        }

     
        while (true)
        {
            
            int best = 1;
            for (int x = 2; x <= g.n; x++)
                if (degre[x] > degre[best])
                    best = x;

            if (degre[best] == 0) break;

            inCover[best] = true;

            for (int w : voisins[best])
                if (!inCover[w])
                    degre[w]--;
           
            degre[best] = 0;
        }
        return inCover;
    }
};

#endif /* GLOUTONDEGREMAX_H_ */