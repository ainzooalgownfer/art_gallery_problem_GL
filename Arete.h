	/*
 * Arete.h
 *
 *représente une arête non orientée dans un graphe
 *
 *  Created on: 29 juil. 2012
 *      Author: Dominique
 */

#ifndef ARETE_H_
#define ARETE_H_

#include <algorithm>
#include "GElement.h"
#include "Sommet.h"

template <class S,class T>
class Arete : public GElement<S>
{
public:

Sommet<T> * (extremites[2]);
Sommet<T> * debut() const {return extremites[0];}
Sommet<T> * fin() const {return extremites[1];}

//----------------------------------------------------------------------------------------------------

void changeFin( Sommet<T> * nouvelleFin)
{
this->extremites[1]->occ--;
this->extremites[1] = nouvelleFin;
nouvelleFin->occ++;
}

//-----------------------------------------------------------------------------------------------------

/**
 * une arête est toujours créée isolée donc le nombre d'occurences à la création vaut 0
 *
 *
 * */
Arete(const int clef, const S & info, Sommet<T> * debut, Sommet<T> * fin);

~Arete(){debut()->occ--;fin()->occ--;}


//----------------------------------------------------------------------------------------------------------

/**
 * HYPOTHESES : s est une des 2 extrémités de *this
 *
 * DONNEES : *this et s
 * RESULTATS : l'autre extrémité de *this
 *
 * ATTENTION : ne fait aucune vérification que s est bien une extrémité de *this !!!!!!!
 * */
Sommet<T> * autreExtremite( const Sommet<T> * s) { return s == debut() ? fin() : debut() ; }

//----------------------------------------------------------------------------------------------------------

static const  string toString(const Arete<S,T> & ar);

virtual operator string() const;

virtual const string ecrit() const;

/**
 * définit une relation d'ordre pour le tri par z (algo du peintre)
 *
 * */
// virtual const double niveau() const;

/**
 * vérifie si *this s'appuie sur s1 et s2
 *
 * DONNEES : *this, s1, s2
 *
 * RESULTATS : true si *this s'appuie sur s1 et s2 c'est-à-dire si (début == s1 et fin == s2) ou (début == s2 et fin == s1), false sinon
 *
 * */
bool estEgal( const Sommet<T> * s1, const Sommet<T> * s2) const;

//--------------------------------------------------------------------------------------------------------

/**
 * TACHE : dessine l'arête *this sur la fenêtre
 *
 * RESULTATS : fenêtre (modifiée) et
 *             par return, un booléen indiquant si l'arête a été dessinée avec succès.
 *             Si retourne true alors l'arête a été dessinée
 *             Si retourne false alors l'arête n'a pas été dessinée
 *
 * */
template <class FENETRE>
bool dessine(FENETRE & fenetre) const { return fenetre.dessine(this); }

//--------------------------------------------------------------------------------------------------------

};

template <class S, class T>
ostream & operator << (ostream & os, const Arete<S,T> & a)
{
return os << (string)a;
}

/**
 * une arête est toujours créée isolée donc le nombre d'occurences à la création vaut 0
 *
 *
 * */
template <class S,class T>
Arete<S,T>::
Arete(const int clef, const S & info, Sommet<T> * debut, Sommet<T> * fin):
GElement<S>( clef, info)
{
extremites[0] = debut; extremites[1] = fin; debut->occ++; fin->occ++;
}

template <class S,class T>
/* static */ const  string Arete<S,T>::toString(const Arete<S,T> & ar)
{
return (string) ar;
}

template <class S,class T>
Arete<S,T>::operator string() const
{
ostringstream o;

o << "arête : \n" <<  this->GElement<S>::operator string() << "\n";
o << "clef debut = " <<  this->debut()->clef  <<  "\n";
o << "clef fin = " <<  this->fin()->clef;

return o.str();
}
/*
{
string str = "arête : \n"+ this->GElement<S>::operator string()+"\n";
str += "clef debut = "+ Entiers::toString(this->debut()->clef) + "\n";
str += "clef fin = "+ Entiers::toString(this->fin()->clef);

return str;
}
*/

template <class S,class T>
const string Arete<S,T>::ecrit() const
{
return (string)(*this);
}

/**
 * définit une relation d'ordre pour le tri par z (algo du peintre)
 *
 * */
//template <class S,class T>
//const double Arete<S,T>::niveau() const
//{
//return min(debut()->niveau(),fin()->niveau());
//}

/**
 * vérifie si *this s'appuie sur s1 et s2
 *
 * DONNEES : *this, s1, s2
 *
 * RESULTATS : true si *this s'appuie sur s1 et s2 c'est-à-dire si (début == s1 et fin == s2) ou (début == s2 et fin == s1), false sinon
 *
 * */
template <class S, class T>
bool Arete<S,T>::estEgal( const Sommet<T> * s1, const Sommet<T> * s2) const
{
return (s1 == debut() && s2 == fin()) || (s1 == fin() && s2 == debut());
}


#endif /* ARETE_H_ */
