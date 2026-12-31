/*
 * Sommet.h
 *
 * représente un sommet dans un graphe
 *
 *  Created on: 29 juil. 2012
 *      Author: Dominique
 */

#ifndef SOMMET_H_
#define SOMMET_H_

#include "GElement.h"

template <class T>
class Sommet : public GElement<T>
{
public:

/**
 * un sommet est toujours créé isolé donc le nombre d'occurences à la création vaut 0
 *
 *
 * */
Sommet(const int clef, const T & info);

virtual operator string() const;

//--------------------------------------------------------------------------------------------------------

/**
 * TACHE : dessine le sommet *this sur la fenêtre
 *
 * RESULTATS : fenêtre (modifiée) et
 *             par return, un booléen indiquant si le sommet a été dessiné avec succès.
 *             Si retourne true alors le sommet a été dessiné
 *             Si retourne false alors le sommet n'a pas été dessiné
 *
 * */
template <class FENETRE>
bool dessine(FENETRE & fenetre) const { return fenetre.dessine(this); }

//--------------------------------------------------------------------------------------------------------

};

template <class T>
ostream & operator << (ostream & os, const Sommet<T> & s)
{
return os << (string)s;
}

//--------------------------------------------------------------------------------------------------------

template <class T>
Sommet<T>::Sommet(const int clef, const T & info):GElement<T>( clef, info){}

//--------------------------------------------------------------------------------------------------------

template <class T>
Sommet<T>::operator string() const
{
string str = "sommet : \n"+this->GElement<T>::operator string();

return str;
}

#endif /* SOMMET_H_ */
