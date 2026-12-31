//Des données simples, lisibles par tous. pas besoin de classe

#ifndef GRAPHESIMPLE_H_
#define GRAPHESIMPLE_H_

#include <utility>
#include <vector>

struct GrapheSimple
{
    int n;                                      
    std::vector<std::pair<int, int>> aretes;     
};

// Figure 1  pdf.
inline GrapheSimple figure1()
{
    return { 11,{
        { 1,2 },{ 1,5 },             
        { 2,3 },{ 2,6 },             
        { 3,4 },{ 3,6 },{ 3,7 },      
        { 4,8 },                    
        { 5,6 },{ 5,9 },             
        { 6,7 },{ 6,10 },            
        { 7,8 },{ 7,10 },{ 7,11 },    
        { 8,11 },                   
        { 9,10 },                   
        { 10,11 }                   
    } };
}

inline bool estCouverture(const GrapheSimple& g, const std::vector<bool>& inCover)
{
    for (const auto& [u, v] : g.aretes)
        if (!inCover[u] && !inCover[v])
            return false;
    return true;
}

#endif /* GRAPHESIMPLE_H_ */