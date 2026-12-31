#pragma once
#include <vector>
#include "interfaces/highs_c_api.h"
#include "../GrapheSimple.h"


// exact optimum: the smallest cover, with x_v = 0 or 1
class Opt
{
public:
    std::vector<bool> operator()(const GrapheSimple& g) const
    {
   
        std::vector<bool> inCover(g.n + 1, false);

       //create problem
        void* h = Highs_create();
        Highs_setBoolOptionValue(h, "output_flag", 0);
        double inf = Highs_getInfinity(h);

        // one variable per vertex: between 0 and 1, and it costs 1
        for (int v = 1; v <= g.n; v++)
        {
            Highs_addVar(h, 0.0, 1.0);
            Highs_changeColCost(h, v - 1, 1.0);
            // x_v must be a whole number: 0 or 1
            Highs_changeColIntegrality(h, v - 1, kHighsVarTypeInteger);
        }

        // one constraint per edge: x_u + x_v >= 1
        double val[2] = { 1.0, 1.0 };
        for (const auto& [u, v] : g.aretes)
        {
            int ind[2] = { u - 1, v - 1 }; // HiGHS counts from 0
            Highs_addRow(h, 1.0, inf, 2, ind, val);
        }

       
        Highs_run(h);

        // read the values: 1 means guard
        std::vector<double> x(g.n);
        Highs_getSolution(h, x.data(), nullptr, nullptr, nullptr);
        for (int v = 1; v <= g.n; v++)
            if (x[v - 1] > 0.5)
                inCover[v] = true;

        // free the memory and return the guards
        Highs_destroy(h);
        return inCover;
    }
};