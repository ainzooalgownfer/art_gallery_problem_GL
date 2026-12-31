#pragma once
#include <cmath>
#include <random>
#include "GrapheSimple.h"

// family 1: random tree
class GenerateurArbre
{
public:
    GrapheSimple operator()(int n, unsigned graine) const
    {
        // same seed = same graph
        std::mt19937 alea(graine);
        GrapheSimple g;
        g.n = n;

        // connect each vertex to a random vertex before it
        for (int i = 2; i <= n; i++)
        {
            std::uniform_int_distribution<int> choix(1, i - 1);
            g.aretes.push_back({ choix(alea), i });
        }
        return g;
    }
};

// family 2: random graph with a chosen average degree
class GenerateurAleatoire
{
    double degre; // average degree we want
public:
    explicit GenerateurAleatoire(double degre) : degre(degre) {}

    GrapheSimple operator()(int n, unsigned graine) const
    {
        std::mt19937 alea(graine);
        // a random number between 0 and 1
        std::uniform_real_distribution<double> hasard(0.0, 1.0);
        // probability of each edge
        double p = degre / (n - 1);
        GrapheSimple g;
        g.n = n;

        // for each pair u < v, add the edge with probability p
        for (int u = 1; u <= n; u++)
            for (int v = u + 1; v <= n; v++)
                if (hasard(alea) < p)
                    g.aretes.push_back({ u, v });
        return g;
    }
};

// family 3: grid, like the corridors of a gallery
class GenerateurGrille
{
    double garde; // part of the edges we keep (1.0 = all)
public:
    explicit GenerateurGrille(double garde) : garde(garde) {}

    GrapheSimple operator()(int n, unsigned graine) const
    {
        std::mt19937 alea(graine);
        std::uniform_real_distribution<double> hasard(0.0, 1.0);
        // c rows and c columns
        int c = std::sqrt(n);
        GrapheSimple g;
        g.n = c * c;

        for (int i = 0; i < c; i++)
            for (int j = 0; j < c; j++)
            {
                // number of this vertex
                int v = i * c + j + 1;
                // right neighbour, if we are not in the last column
                if (j + 1 < c && hasard(alea) < garde)
                    g.aretes.push_back({ v, v + 1 });
                // neighbour below, if we are not in the last row
                if (i + 1 < c && hasard(alea) < garde)
                    g.aretes.push_back({ v, v + c });
            }
        return g;
    }
};