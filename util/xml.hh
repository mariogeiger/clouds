#ifndef __XML_HH__
#define __XML_HH__

#include <wx/string.h>

/***********************************************************************
 * La classe XmlNode ne fournit qu'un parsage très limité du XML.
 * - le contenu n'est pas mélangeable (i.e. <text>On ne peut <b>pas</b> écrire sa</text>)
 * - pas d'attributs                  (i.e. <text taille="50">Erreur !</text>)
 * - pas d'espaces dans les balises   (i.e. <text>Ceci fera une erreur</ text>)
 * - pas de commentaires
 * - pas d'entête
 * 
 * Exemple d'un contenu XML supporté
 * <objets>
 *   <livre>
 *     <titre>Astérix chez les Belges</titre>
 *     <auteur>René Goscinny</auteur>
 *     <auteur>Albert Uderzo</auteur>
 *   </livre>
 *   <poupée_russe>
 *     <poupée_russe>
 *       <poupée_russe>
 *         C'est une poupée, qui dit non, non, noooooon
 *       </poupée_russe>
 *     </poupée_russe>
 *   </poupée_russe>
 * </objets>
 **********************************************************************/

class XmlExeption
{
public:
	typedef enum Type {
		StartTagExpected,
		EndTagExpected
	} Types;

	XmlExeption(Types type, const wxString& message);
	
	inline Types type() const;
	inline const wxString& message() const;
private:
	Types _type;
	wxString _message;
};

class XmlNode
{
public:
	XmlNode();
	XmlNode(const wxString& content);
	XmlNode(const XmlNode &parent, const wxString& name, const wxString& content);
	
	XmlNode nextNode();

	inline bool isValid() const;

	inline const wxString& name() const;
	inline const wxString& fullName() const;
	inline const wxString& content() const;
private:
	wxString _name;
	wxString _fullName;
	wxString _content;
};




XmlExeption::Types XmlExeption::type() const {
	return _type;
}

const wxString& XmlExeption::message() const {
	return _message;
}

bool XmlNode::isValid() const {
	return !_name.IsEmpty(); 
}

const wxString& XmlNode::name() const {
	return _name; 
}

const wxString& XmlNode::fullName() const {
	return _fullName;
}

const wxString& XmlNode::content() const { 
	return _content; 
}

#endif
