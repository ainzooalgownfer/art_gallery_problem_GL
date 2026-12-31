#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
#include "../Conversion.h"
#include "../GrapheSimple.h"
#include "../Generateurs.h"
#include "../algos/Couplage.h"
#include "../algos/GloutonDegreMax.h"
#include "../algos/PrimalDual.h"
#include "../algos/ArrondiPL.h"
#include "../algos/Opt.h"

// number of guards, or -1 if the cover is not valid
int compte(const GrapheSimple& g, const std::vector<bool>& inCover)
{
    if (!estCouverture(g, inCover)) return -1;
    int t = 0;
    for (int v = 1; v <= g.n; v++)
        if (inCover[v]) t++;
    return t;
}

// the names of the columns
void titre()
{
    std::cout << std::left << std::setw(18) << "graphe" << std::right
        << std::setw(6) << "n" << std::setw(6) << "m"
        << std::setw(9) << "glouton" << std::setw(10) << "couplage"
        << std::setw(9) << "arrondi" << std::setw(8) << "primal"
        << std::setw(6) << "OPT" << std::setw(8) << "PL"
        << "  verdict" << std::endl;
}

// run everything on one graph, and print one line
void ligne(const std::string& nom, const GrapheSimple& g)
{
    ResultatPL pl = ArrondiPL()(g);
    ResultatPrimalDual pd = PrimalDual()(g);

    int glouton = compte(g, GloutonDegreMax()(g));
    int couplage = compte(g, Couplage()(g));
    int arrondi = compte(g, pl.inCover);
    int primal = compte(g, pd.inCover);
    int opt = compte(g, Opt()(g));

    // what the theory says
    bool ok = glouton >= opt && opt >= 0
        && couplage >= opt && couplage <= 2 * opt
        && arrondi >= opt && arrondi <= 2 * opt
        && primal >= opt && primal <= 2 * opt
        && pd.borneInf <= opt && pl.valeurPL <= opt + 1e-6;

    std::cout << std::left << std::setw(18) << nom << std::right
        << std::setw(6) << g.n << std::setw(6) << g.aretes.size()
        << std::setw(9) << glouton << std::setw(10) << couplage
        << std::setw(9) << arrondi << std::setw(8) << primal
        << std::setw(6) << opt << std::setw(8) << pl.valeurPL
        << (ok ? "  OK" : "  ERREUR") << std::endl;
}

// one family of graphs: two sizes, two seeds
template <class GENERATEUR>
void famille(const std::string& nom, const GENERATEUR& gen)
{
    for (int n : {25, 100})
        for (unsigned graine : {1u, 2u})
            ligne(nom + " g" + std::to_string(graine), gen(n, graine));
}

// the graph of M. Michel's document, made with his Graphe class
GrapheSimple grapheDuCours()
{
    Graphe<std::string, std::string> g;
    auto* s0 = g.creeSommet("s0");
    auto* s1 = g.creeSommet("s1");
    auto* s2 = g.creeSommet("s2");
    auto* s3 = g.creeSommet("s3");
    g.creeArete("a0", s0, s1);
    g.creeArete("a1", s1, s2);
    g.creeArete("a2", s0, s2);
    g.creeArete("a3", s1, s3);
    g.creeArete("a4", s2, s3);
    return Conversion()(g);
}

int main()
{
    titre();
    ligne("Figure 1", figure1());
    ligne("Graphe du cours", grapheDuCours());
    famille("Arbre", GenerateurArbre());
    famille("Aleatoire d=3", GenerateurAleatoire(3));
    famille("Aleatoire d=6", GenerateurAleatoire(6));
    famille("Grille 0.8", GenerateurGrille(0.8));
}