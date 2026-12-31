/*
 * Graphe.h
 *
 *  Created on: 30 juil. 2012
 *      Author: Dominique
 */

#ifndef GRAPHE_H_
#define GRAPHE_H_

#include <math.h>
#include <functional>
#include "PElement.h"
#include "Erreur.h"
#include "GElement.h"
#include "Sommet.h"
#include "Arete.h"


 // template <class S, class T>
 // class Fenetre
 // {
 // ...
 // public:
 // ...
 //
 // bool dessine(const  Sommet<T> * sommet)
 // {
 //  /* dessine sommet sur *this */
 // }
 //
 // bool dessine(const  Arete<S,T>  * arete)
 // {
 //  /* dessine arête sur *this */
 // }
 //
 // };

//-------------------------------------------------------------------------------------------

/**
 * TACHE : dessine la liste d'éléments "liste" sur la fenêtre
 *
 * RESULTATS : fenêtre (modifiée) et
 *             par return, un booléen indiquant si la liste a été dessinée avec succès.
 *             Si retourne true alors la liste a été complètement dessinée
 *             Si retourne false alors certains élements (au moins un et peut être tous) de "liste" n'ont pas été dessinés
 *
 * CONCRETEMENT, on a soit GELEMENT = Sommet<T> ou GELEMENT = Arete<S,T> ou encore GELEMENT = Face<R,S,T>
 *
 * HYPOTHESES : On suppose que GELEMENT dispose de la méthode :
 *
 *  bool dessine(FENETRE & fenetre) const;
 *
 *  qui dessine le GELEMENT sur la fenêtre. Elle retourne un booléen qui indique le succès de l'opération.
 *   Si retourne true alors le GELEMENT a été  dessiné
 *   Si retourne false alors le GELEMENT n'a pas été dessiné
 *
  * */
template < class GELEMENT, class FENETRE>
bool dessineListe(const PElement<GELEMENT> * liste, FENETRE & fenetre)
{
bool ok;

for (  ok = true; liste ; liste = liste->s) ok = ok && liste->v->dessine(fenetre);

//for (  ok = true; liste ; liste = liste->s) ok &&= liste->v->dessine(fenetre);

return ok;
}

//-------------------------------------------------------------------

/**
 * Utilisée par les classes Graphe<S,T> et BRep<R,S,T> pour écrire les listes de sommets, d'arêtes ou de faces
 *
 * */
template <class T>
const string toStringGElements(const PElement<T> * liste)
{
ostringstream o;

o<<"";

if (liste)
  {
  o << PElement<T>::toString( liste, "", "\n", "");
  o << endl;
  }
return o.str();
}


//-----------------------------------------------------------------------------------------------------------------



//-------------------------------------------------------------------

template <class S, class T>
class Graphe
{
protected:
int prochaineClef; // l'identifiant du prochain élément ajouté (que ce soit une arête ou un sommet)
void majProchaineClef(const int clef);

public:
PElement< Arete<S,T> > * lAretes; // liste d'arêtes
PElement< Sommet<T> > * lSommets; // liste de sommets

void initAVide(){prochaineClef = 0; lSommets = NULL; lAretes = NULL;}

/**
 * crée un graphe vide
 *
 * */
Graphe();

Graphe(const Graphe<S,T> & graphe) { /* à écrire */}

~Graphe() { /* à écrire */ }

const Graphe<S,T> & operator = ( const Graphe<S,T> & graphe) { /* à écrire */ }

//---------------------------------------------------------------------------------------------------------------
//                        méthodes  "move"
//---------------------------------------------------------------------------------------------------------------

/**
 * constructeur move
 *
 * */
Graphe( Graphe<S,T> && graphe)
{
/* à écrire */
}

//-----------------------------------------------------------------------------------------------------------------------

/**
 * opérateur d'affectation = move
 * */
const Graphe<S,T> & operator = ( Graphe<S,T> && graphe)
{
/* à écrire */
}

//--------------------------------------------------------------------------------------------------------------------------


int nombreSommets() const;

int nombreAretes() const;

int getProchaineClef() const {return prochaineClef;}

/**
 * crée un sommet isolé
 *
 * gère prochaineClef de telle sorte que prochaineClef soit strictement plus grande que  toute clef déjà assignée
 *
 * */

inline Sommet<T> * creeSommet( const T & info);

/**
 * crée une arête joignant les 2 sommets debut et fin
 *
 * met à jour les champs occ de debut et de fin
 *
 *  gère prochaineClef de telle sorte que prochaineClef soit strictement plus grande que  toute clef déjà assignée
 *
 * */

inline Arete<S,T> * creeArete( const S & info, Sommet<T> * debut, Sommet<T> * fin);

//------------------------------------------------------------------------------------------------------------------------

/**
 * Efface un sommet isolé.
 * Lance une Erreur si :
 * 1) sommet == NULL à l'appel
 * ou si
 * 2) sommet n'est pas isolé
 * ou si
 * 3) sommet n'appartient pas au graphe
 *
 * En sortie : sommet == NULL
 *
 * modifie le graphe (*this)
 *
 *
 * DONNEES : *this, sommet
 * RESULTATS : *this, sommet
 * */

void effaceSommetIsole( Sommet<T> * & sommet);

/**
 * Efface tous les sommets isolés, maillons et sommets évidemment
 *
 * */
void effaceTousSommetsIsoles() { /* à écrire */ }



/**
 * Efface une arête isolée
 * Lance une Erreur si :
 * 1) arete == NULL à l'appel
 * ou si
 * 2) arete n'est pas isolée
 * ou si
 * 3) arete n'appartient pas au graphe
 *
 * En sortie : arete == NULL
 *
 * modifie le graphe (*this)
 *
 *  met à jour les champs occ de debut et de fin
 *
 * DONNEES : *this, arete
 * RESULTATS : *this, arete
 *
 * */

void effaceAreteIsolee( Arete<S,T> * & arete);


PElement< Arete<S,T> > *  aretesAdjacentes(const Sommet<T> * sommet) const;
PElement< Sommet<T> > *  voisins(const Sommet<T> * sommet) const;

operator string() const;

/**
 * cherche l'arête s1 - s2 ou l'arête s2 - s1 si elle existe
 *
 * DONNEES : s1 et s2 deux sommets quelconques du graphe
 * RESULTATS : l'arête s'appuyant sur s1 et s2 si elle existe, NULL sinon
 *
 * */
Arete<S,T> * getAreteParSommets( const Sommet<T> * s1, const Sommet<T> * s2) const;

/**
 * renvoie un pointeur sur le sommet dont la clef est "clef"
 *
 * renvoie NULL en cas d'échec
 *
 * cf. classe FoncteurGetSommetParClef<S,T> ci-après dans ce même fichier
 * */
inline Sommet<T> * getSommetParClef(const int clef);

/**
 * renvoie un pointeur sur l'arête dont la clef est "clef"
 *
 * renvoie NULL en cas d'échec
 *
 * */
inline Arete<S,T>  * getAreteParClef(const int clef);


//--------------------------------------------------------------------------------------------------------

/**
 * TACHE : dessine le graphe *this sur la fenêtre
 *
 * RESULTATS : fenêtre (modifiée) et
 *             par return, un booléen indiquant si le graphe a été dessiné avec succès.
 *             Si retourne true alors le graphe a été dessiné
 *             Si retourne false alors le graphe n'a pas été dessiné
 *
 * */
template <class FENETRE>
bool dessine(FENETRE & fenetre) const
{
bool okA = dessineListe<Arete<S,T>,FENETRE>(this->lAretes,fenetre);

bool okS = dessineListe<Sommet<T>,FENETRE>(this->lSommets,fenetre);

return okA && okS;
}

//-------------------------------------------------------------------------------------------

/**
 *
 * calcule les 2 points extrèmes d'un pavé englobant du graphe
 *
 * DONNEES : this, f, englobant
 *
 * Hypothèses : on suppose que le graphe contient au moins un sommet, Notons So, S1, ..., Sm les sommets du graphe
 * On suppose que f a la signature suivante :
 *
 * const Q FONCTEUR :: operator ()( const Sommet<T> * x ) const
 *
 * RESULTATS : le plus petit hyper-intervalle [min, max] contenant f(So),...,f(Sm)
 *
 * Les comparaisons sont réalisées à l'aide de la fct englobant( a, min, max) qui modifie éventuellement
 * min et max en fct de a. On suppose que min et max sont les deux points à coordonnées extrèmes
 * de l'hyper intervalle
 *
 * Dans la plupart des applications, si le graphe est planaire, on a Q = Vecteur2D
 * */
template <class Q, class FONCTEUR>
void minMaxBoite(Q & min, Q & max, const FONCTEUR & f,
                 const function<void ( const Q &, Q&, Q&)> & englobant) const
{
PElement<Sommet<T>>::template minMaxBoite<Q,FONCTEUR>( this->lSommets, min, max, f, englobant);
}

//---------------------- Graphe ----------------------------------
};

template <class S, class T>
ostream & operator << (ostream & os, const Graphe<S,T> & gr)
{
return os << (string)gr;
}

/**
 * crée un graphe vide
 *
 * */
template <class S, class T>
Graphe<S,T>::Graphe():prochaineClef(0),lAretes(NULL),lSommets(NULL){}

template <class S, class T>
int Graphe<S,T>::nombreSommets() const
{
return PElement< Sommet<T> >::taille(lSommets);
}

template <class S, class T>
int Graphe<S,T>::nombreAretes() const
{
return PElement< Arete<S,T> >::taille(lAretes);
}


/**
 * utilisée par les méthodes qui créent des éléments (Sommet, Arête ou Face) en utilisant une clef imposée à l'appel
 * */
template <class S, class T>
void Graphe<S,T>::majProchaineClef(const int clef){prochaineClef = max(clef+1,prochaineClef);}

/**
 * crée un sommet isolé
 *
 * gère prochaineClef de telle sorte que prochaineClef soit strictement plus grande que  toute clef déjà assignée
 *
 * */
template <class S, class T>
Sommet<T> * Graphe<S,T>::creeSommet( const T & info)
{
Sommet<T> * s = new Sommet<T>(this->prochaineClef++,info);
this->lSommets = new PElement<Sommet<T>>(s,this->lSommets);
return s;
}

/**
 * crée une arête joignant les 2 sommets debut et fin
 *
 * met à jour les champs occ de debut et de fin
 *
 *  gère prochaineClef de telle sorte que prochaineClef soit strictement plus grande que  toute clef déjà assignée
 *
 * */
template <class S, class T>
Arete<S,T> * Graphe<S,T>::creeArete( const S & info, Sommet<T> * debut, Sommet<T> * fin)
{
Arete<S,T> * a = new Arete<S,T>(this->prochaineClef++,info,debut,fin);
this->lAretes = new PElement<Arete<S,T>>(a,this->lAretes);
return a;
}


/**
 * Efface un sommet isolé.
 * Lance une Erreur si :
 * 1) sommet == NULL à l'appel
 * ou si
 * 2) sommet n'est pas isolé
 * ou si
 * 3) sommet n'appartient pas au graphe
 *
 * En sortie : sommet == NULL
 *
 * modifie le graphe (*this)
 *
 *
 * DONNEES : *this, sommet
 * RESULTATS : *this, sommet
 * */
template <class S, class T>
void Graphe<S,T> :: effaceSommetIsole( Sommet<T> * & sommet)
{
/* à écrire */
}


/**
 * Efface une arête isolée
 * Lance une Erreur si :
 * 1) arete == NULL à l'appel
 * ou si
 * 2) arete n'est pas isolée
 * ou si
 * 3) arete n'appartient pas au graphe
 *
 * En sortie : arete == NULL
 *
 * modifie le graphe (*this)
 *
 *  met à jour les champs occ de debut et de fin
 *
 * DONNEES : *this, arete
 * RESULTATS : *this, arete
 *
 * */

template <class S, class T>
void Graphe<S,T> :: effaceAreteIsolee( Arete<S,T> * & arete)
{
/* à écrire */
}


template <class S, class T>
PElement< Arete<S,T> > *  Graphe<S,T>::aretesAdjacentes(const Sommet<T> * sommet) const
{
/* à écrire */
}

template <class S, class T>
PElement< Sommet<T> > *  Graphe<S,T>::voisins(const Sommet<T> * sommet) const
{
/* à écrire */
}

//-----------------------------------------------------------------------------------------

template <class S, class T>
Graphe<S,T>::operator string() const
{
ostringstream  s;

s << "graphe\n";

s << "prochaine clef = ";
s << this->prochaineClef << endl;

s << "nombre de sommets = ";
s << this->nombreSommets() << endl;
s << toStringGElements<Sommet<T>>(this->lSommets);

s << "nombre d'arêtes = ";
s << this->nombreAretes() << endl;
s << toStringGElements<Arete<S,T>>(this->lAretes);

return s.str();
}




/**
 * cherche l'arête s1 - s2 ou l'arête s2 - s1 si elle existe
 *
 * DONNEES : s1 et s2 deux sommets quelconques du graphe
 * RESULTATS : l'arête s'appuyant sur s1 et s2 si elle existe, NULL sinon
 *
 * */
template <class S, class T>
Arete<S,T> * Graphe<S,T>::getAreteParSommets( const Sommet<T> * s1, const Sommet<T> * s2) const
{
/* à écrire */
}

/**
 * renvoie un pointeur sur le sommet dont la clef est "clef"
 *
 * renvoie NULL en cas d'échec
 *
 * */
template <class S, class T>
inline Sommet<T> * Graphe<S,T>::getSommetParClef(const int clef)
{
/* à écrire */
}


/**
 * renvoie un pointeur sur l'arête dont la clef est "clef"
 *
 * renvoie NULL en cas d'échec
 *
 * */
template <class S, class T>
inline Arete<S,T>  * Graphe<S,T>::getAreteParClef(const int clef)
{
/* à écrire */
}

#endif /* GRAPHE_H_ */
