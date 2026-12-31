/*
 * GElement.h
 *
 *
 * Classe de base des sommets et des arêtes d'un graphe
 *
 *  Created on: 28 juil. 2012
 *      Author: Dominique
 */

#ifndef GELEMENT_H_
#define GELEMENT_H_

#include <string.h>
#include <string>
#include <iostream>
#include <sstream>
#include "AElement.h"

using namespace std; // pour que string soit reconnu

template <class T>
class GElement : public AElement
{
public:

T info; // information notée dans cet élement

GElement( const int clef, const T & info):AElement(clef), info(info){}

static const  string toString(const GElement<T> & e);

virtual operator string() const;
};

template <class T>
ostream & operator << (ostream & os, const GElement<T> & e)
{
return os << (string)e;
}

template <class T>
GElement<T>::operator string() const
{
ostringstream oss;

oss << this->AElement::operator string() <<"\n";

oss << "info = \n"<< this->info;
return oss.str();
}

#endif /* GELEMENT_H_ */
