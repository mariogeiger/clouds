#ifndef __XML_HH__
#define __XML_HH__

#include <wx/string.h>

/***********************************************************************
 * La classe XmlNode ne fournit qu'un parsage très limité du XML.
 * - le contenu n'est pas mélangeable (i.e. <text>On ne peut <b>pas</b> parser sa</text>)
 * - pas d'attributs                  (i.e. <text taille="50">Erreur !</text>)
 * - pas d'espaces dans les balises   (i.e. <text>Ceci fera une erreur</ text>)
 * - supporte ISO-8859-1 et UTF-8 seulement, par défaut UTF-8
 * 
 * Exemple d'un contenu XML supporté :
 * <?xml version="1.0" encoding="UTF-8"?>
 * <!-- on peut mettre des commentaires après l'entête -->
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
		EndTagExpected,
		OpenFile,
		BadComment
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
	
	// create a node with the content of the root node (NO header, NO comment)
	XmlNode(const wxString& content);
	XmlNode(const XmlNode &parent, const wxString& name, const wxString& content);
	
	// read the content of the current node to extract the next node
	// modify the current content
	// return an invalid node if the current content is empty
	XmlNode nextNode();

	inline bool isValid() const;

	inline const wxString& name() const;
	inline const wxString& fullName() const;
	inline const wxString& content() const;
	
	// open an XML file and try to read the header encoding to create a new root node
	static XmlNode fromFile(const wxString& fileName);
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
