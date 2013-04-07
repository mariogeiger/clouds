#ifndef __XML2_HH__
#define __XML2_HH__

#include <string>
#include <list>
#include <iostream>

/***********************************************************************
 * La classe XmlReader ne fournit qu'un parsage très limité du XML.
 * - pas d'attributs
 * - supporte que le ASCII
 * 
 * Liste des choses supportées :
 * + empty-element tag
 * + comments
 * + general entities &amp; &lt; &gl; &apos; &quot;
 * 
 * Exemple d'un contenu XML supporté :
 * <test:html>
 * L'Extensible Markup Language (XML, &quot;langage de balisage extensible&quot; en français)<br />
 * Voir sur <a>google</a> pour plus d&apos;infos.
 * </test:html>
 * 
 * Reference ; http://www.w3.org/TR/2000/REC-xml-20001006
 **********************************************************************/
 
class XmlReader
{
public:
	virtual bool startTagParsed(const std::string& tagname, const std::list<std::pair<std::string, std::string>>& attrib) = 0;
	virtual bool emptyTagParsed(const std::string& tagname, const std::list<std::pair<std::string, std::string>>& attrib) = 0;
	virtual bool endTagParsed(const std::string& tagname) = 0;
	
	// supprime les éspaces superflux dus par exemple a l'incrémentation
	// appelle contentParsed que si le contenu est non vide
	// exemples:
	//   <tag>   </tag>  n'envera aucun contenu
	//   <tag> lien : <a>...</a> .</tag>  envera "lien : ", "..." puis " ."
	// seuls les éspace du début et de la fin sont supprimés
	virtual bool contentParsed(const std::string& content) = 0;
	virtual bool commentParsed(const std::string& comment) = 0;
	virtual bool processingInstructionParsed(const std::string& target, const std::string& attrib) = 0;
	
	bool parse(std::istream* input);
	
	int line() const;
	int column() const;
	
	const std::string& errorString() const;
private:
	bool parseMisc();
	bool parsePInstr();
	bool parseElement();
	bool parseContent();
	bool parseComment(); // a appeler si on tombe sur "<!"
	bool parseEntity(); // a appeler si on tombe sur '&'
	bool parseAttribute();
	bool parseName();
	void eatWs();
	
	void getNext();
	
	std::istream* _input;
	char _c; // current char
	int _line, _column; // current line, column
	std::string _errorString; // last error
	char _ent; // last entity parsed
	std::string _name; // last name parsed
	std::list<std::pair<std::string, std::string>> _attList;
};

#endif
