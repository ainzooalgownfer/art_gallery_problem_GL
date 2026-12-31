#ifndef ARRONDIPL_H_
#define ARRONDIPL_H_


#include <vector>
#include <chrono>
#include "interfaces/highs_c_api.h"
#include "../GrapheSimple.h"


struct ResultatPL
{
    std::vector<bool> inCover;
    double valeurPL;
    double tempsPL;
};

class ArrondiPL
{
public:
    ResultatPL operator()(const GrapheSimple& g) const
    {
        //init
        ResultatPL r{ std::vector<bool>(g.n + 1, false), 0.0, 0.0 };

        // create an empty problem, without messages
        void* h = Highs_create();
        Highs_setBoolOptionValue(h, "output_flag", 0);
        double inf = Highs_getInfinity(h);

        // one variable per vertex: x_v >= 0, and it costs 1
        for (int v = 1; v <= g.n; v++)
        {
            Highs_addVar(h, 0.0, inf);
            Highs_changeColCost(h, v - 1, 1.0);
        }

        // one constraint per edge: x_u + x_v >= 1
        double val[2] = { 1.0, 1.0 };
        for (const auto& [u, v] : g.aretes)
        {
            // HiGHS counts from 0, so vertex u is number u - 1
            int ind[2] = { u - 1, v - 1 };
            Highs_addRow(h, 1.0, inf, 2, ind, val);
        }

        // solve, and measure the time
        auto debut = std::chrono::steady_clock::now();
        Highs_run(h);
        auto fin = std::chrono::steady_clock::now();
        r.tempsPL = std::chrono::duration<double>(fin - debut).count();

        // the smallest total: a lower bound on OPT
        r.valeurPL = Highs_getObjectiveValue(h);

        // read the values: x[0] is vertex 1, x[1] is vertex 2...
        std::vector<double> x(g.n);
        Highs_getSolution(h, x.data(), nullptr, nullptr, nullptr);

        // rounding: at least 0.5 means guard (1e-6 is a safety margin)
        for (int v = 1; v <= g.n; v++)
            if (x[v - 1] >= 0.5 - 1e-6)
                r.inCover[v] = true;

        // free the memory and return the result
        Highs_destroy(h);
        return r;
    }
};


#endif 