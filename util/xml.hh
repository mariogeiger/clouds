#ifndef __XML2_HH__
#define __XML2_HH__

#include <string>
#include <iostream>

/***********************************************************************
 * La classe XmlReader ne fournit qu'un parsage très limité du XML.
 * - pas d'attributs
 * - pas de PIs
 * - supporte que le ASCII
 * - les contenu doit commencer par une balise (i.e. pas de commentaire avant la balise)
 * 
 * Liste des choses supportées :
 * + empty-element tag
 * + comments
 * + entity &amp; &lt; &gl; &apos; &quot;
 * 
 * Exemple d'un contenu XML supporté :
 * <html>
 * L'Extensible Markup Language (XML, &quot;langage de balisage extensible&quot; en français)<br />
 * Voir sur <a>google</a> pour plus d&apos;infos.
 * </html>
 **********************************************************************/
 
class XmlReader
{
public:
	virtual bool startTagParsed(const std::string& tagname) = 0;
	virtual bool emptyTagParsed(const std::string& tagname) = 0;
	virtual bool endTagParsed(const std::string& tagname) = 0;
	virtual bool contentParsed(const std::string& content) = 0;
	virtual bool commentParsed(const std::string& comment) = 0;
	
	bool parse(std::istream* input);
	
	int line() const;
	int column() const;
	
	const std::string& errorString() const;
private:
	bool parseElement();
	bool parseContent();
	bool parseComment(); // a appeler si on tombe sur "<!"
	bool parseEntity(); // a appeler si on tombe sur '&'
	
	void getNext();
	
	std::istream* _input;
	char _c; // current char
	int _line, _column; // current line, column
	std::string _errorString; // last error
	char _ent; // last entity parsed
};

#endif
