/*
 * AElement.h
 *
 * Ancêtre de GElement. 
 *  Created on: 14 août 2012
 *      Author: Dominique
 */

#ifndef AELEMENT_H_
#define AELEMENT_H_

using namespace std;

class AElement
{
public:

int occ; // nombre d'objets de niveau supérieur s'appuyant sur cet élément (arcs ou arêtes)
int clef;       // identifiant unique de cet élément

AElement(const int clef): occ(0), clef(clef) {}

virtual ~AElement(){}

virtual operator string() const
{
ostringstream s;

s << "occ = " << this->occ << endl;
s << "clef = " << this->clef;

return s.str();
}

//--------------------------- AElement -------------------------------------------------

};

inline ostream & operator << (ostream & os, const AElement & a) { return os << (string)a; }

inline ostream & operator << (ostream & os, const AElement * a) { return os << (a ? (string)(*a) : "NULL"); }

//----------------------------------------------------------------------------------------------


#endif /* AELEMENT_H_ */
