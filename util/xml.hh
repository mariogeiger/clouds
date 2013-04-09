#ifndef __XML2_HH__
#define __XML2_HH__

#include <string>
#include <list>
#include <iostream>

/***********************************************************************
 * La classe XmlReader ne fournit qu'un parsage très limité du XML.
 * - supporte que le ASCII
 * - ne supporte pas les CDSect
 * - ne supporte pas les doctypedecl
 * - ne supporte pas les CharRef
 * - ne supporte pas les PEReference
 * - ne supporte pas les elementdecl
 * - ne supporte pas les AttlistDecl
 * - ne supporte pas les EntityDecl
 * - parse XMLDecl comme un PI
 * - et sans doute d'autres choses
 * 
 * Liste des choses supportées :
 * + EmptyElemTag
 * + Attribute
 * + Comment
 * + General EntityRef &amp; &lt; &gl; &apos; &quot;
 * + PI
 * 
 * Exemple d'un contenu XML supporté :
 * <html>
 * L'Extensible Markup Language (XML, &quot;langage de balisage extensible&quot; en français)<br />
 * Voir sur <a href="google.ch">google</a> pour plus d&apos;infos.
 * </html>
 * 
 * ref:  http://www.w3.org/TR/2008/REC-xml-20081126/
 **********************************************************************/
 
class XmlReader
{
public:
	virtual bool startTagParsed(const std::string& tagname, const std::list<std::pair<std::string, std::string>>& attribs) = 0;
	virtual bool emptyTagParsed(const std::string& tagname, const std::list<std::pair<std::string, std::string>>& attribs) = 0;
	virtual bool endTagParsed(const std::string& tagname) = 0;
	
	// supprime les éspaces superflux dus par exemple a l'incrémentation
	// appelle contentParsed que si le contenu est non vide
	// exemples:
	//   <tag>   </tag>  n'envera aucun contenu
	//   <tag> lien : <a>...</a> .</tag>  envera "lien : ", "..." puis " ."
	// seuls les éspace du début et de la fin sont supprimés
	virtual bool contentParsed(const std::string& content) = 0;
	virtual bool commentParsed(const std::string& comment) = 0;
	virtual bool processingInstructionParsed(const std::string& target, const std::string& data) = 0;
	virtual bool cdataSectionParsed(const std::string& data) = 0;
	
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
	bool parseCDSect();
	bool parseEntity(); // a appeler si on tombe sur '&'
	bool parseAttribute();
	bool parseName();
	void eatWs();
	void read(char *str, int n); // lit les n prochain caractères
	
	void getNext();
	void getCharType();
	
	std::istream* _input;
	char _c; // current char
	int _ctype; // last type of _c
	int _line, _column; // current line, column
	std::string _errorString; // last error
	char _ent; // last entity parsed
	std::string _string; // last name parsed
	std::list<std::pair<std::string, std::string>> _attList;
};

#endif
