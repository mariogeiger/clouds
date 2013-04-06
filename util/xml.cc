#include "xml.hh"
#include <cstring>

using namespace std;

bool XmlReader::parse(std::istream* input)
{
	// init states
	_input = input;
	_column = 0;
	_line = 1;
	_errorString.clear();

	//TODO ignore <? ... ?>
	//TODO parse comment if any
	
	do {
		getNext();
	} while (_c == ' ' || _c == '\t' || _c == '\r' || _c == '\n');
	
	if (_c != '<') {
		_errorString = "the content need to begin by a start tag";
		return false;
	}
	getNext();
	if (!parseElement())
		return false;
	
	//TODO parseMisc
	return true;
}

int XmlReader::line() const
{
	return _line;
}

int XmlReader::column() const
{
	return _column;
}

const std::string& XmlReader::errorString() const
{
	return _errorString;
}

// commence apres un "<" finit apres un ">"
bool XmlReader::parseElement()
{
	const int statInit   = 0; // lit le permier char
	const int statSTag   = 1; // lit le start tag
	const int statWs1    = 2; // espace apres le tag
	const int statEmpty  = 3; // balise vide
	const int statSTagGt = 4; // lance parseContent, quand c fini on a _c == '/' et on fait getnext
	const int statETag   = 5; // lit le end tag
	const int statWs2    = 6; // espaces apres le end tag
	const int statETagGt = 7; // verifie le tag
	const int statDone   = 8;

	const int inpBeg   = 0; 
	const int inpNBe   = 1;
	const int inpSlash = 2;
	const int inpGt    = 3;
	const int inpWs    = 4;
	const int inpUnk   = 5;
	
	static const int table[9][6] = {
	//    inpBeg    inpNBe   inpSlash     inpGt        inpWs    inpUnk
		{ statSTag,  -1,       -1,        -1,          -1,      -1 }, // statInit
		{ statSTag,  statSTag, statEmpty, statSTagGt,  statWs1, -1 }, // statSTag
		{ -1,        -1,       statEmpty, statSTagGt,  statWs1, -1 }, // statWs1
		{ -1,        -1,       -1,        statDone,    -1,      -1 }, // statEmpty
		{ statETag,  -1,       -1,        -1,          -1,      -1 }, // statSTagGt
		{ statETag,  statETag, -1,        statETagGt,  statWs2, -1 }, // statETag
		{ -1,        -1,       -1,        statETagGt,  statWs2, -1 }, // statWs2
		{ -1,        -1,       -1,        -1,          -1,      -1 }, // statETagGt
		{ -1,        -1,       -1,        -1,          -1,      -1 }, // statDone
	};
	
	int state = statInit;
	int input = 0;
	
	string sTag, eTag;
	
	for (;;) {
		if (_input->eof()) {
			_errorString = "unexpected end";
			return false;
		}
				
		if ((_c >= 'a' && _c <= 'z') || (_c >= 'A' && _c <= 'Z'))
			input = inpBeg;
		else if (_c >= '0' && _c <= '9')
			input = inpNBe;
		else if (_c == '/')
			input = inpSlash;
		else if (_c == '>')
			input = inpGt;
		else if (_c == ' ' || _c == '\t' || _c == '\r' || _c == '\n')
			input = inpWs;
		else 
			input = inpUnk;
			
		state = table[state][input];
		
		switch (state) {
			case -1:
				_errorString = "unexpected character when parsing element";
				return false;
			case statSTag:
				sTag += _c;
				getNext();
				break;
			case statETag:
				eTag += _c;
				getNext();
				break;
			case statWs1:
			case statWs2:
				getNext();
				break;
			case statEmpty:
				if (!emptyTagParsed(sTag))
					return false;
				getNext();
				break;
			case statSTagGt:
				getNext();
				if (!startTagParsed(sTag) || !parseContent())
					return false;
				// ici on est après un "</"
				break;
			case statETagGt:
				if (sTag != eTag) {
					_errorString = "starttag endtag not matching";
					return false;
				}
				if (!endTagParsed(eTag))
					return false;
			case statDone:
				// ici on est sur le ">" du endtag ou du emptytag
				getNext();
				return true;
		}
	}
	return false;
}

// commence apres un ">" fini apres un "</"
bool XmlReader::parseContent()
{
	const int statInit   = 0; // lit le permier char
	const int statCont   = 1; // lit le contenu
	const int statLt     = 2; // on a lut un '<'
	const int statCom    = 3; // on est dans un commentaire
	const int statEnt    = 4; // on a lut un '&'
	const int statElem   = 5; // on a un Start Tag
	const int statDone   = 6; // on est au End Tag

	const int inpAmp   = 0; // &
	const int inpLt    = 1; // <
	const int inpSlash = 2; // /
	const int inpEm    = 3; // !
	const int inpUnk   = 4;

	static const int table[7][5] = {
	//    inpAmp    inpLt      inpSlash     inpEm        inpUnk
		{ statEnt,  statLt,    statCont,    statCont,    statCont }, // statInit
		{ statEnt,  statLt,    statCont,    statCont,    statCont }, // statCont
		{ -1,       -1,        statDone,    statCom,     statElem }, // statLt
		{ statEnt,  statLt,    statCont,    statCont,    statCont }, // statCom
		{ statEnt,  statLt,    statCont,    statCont,    statCont }, // statEnt
		{ statEnt,  statLt,    statCont,    statCont,    statCont }, // statElem
		{ -1,       -1,        -1,          -1,          -1       }, // statDone
	};

	int state = statInit;
	int input = 0;

	string con;
	
	for (;;) {
		if (_input->eof()) {
			_errorString = "unexpected end";
			return false;
		}
				
		if (_c == '&')
			input = inpAmp;
		else if (_c == '<')
			input = inpLt;
		else if (_c == '/')
			input = inpSlash;
		else if (_c == '!')
			input = inpEm;
		else 
			input = inpUnk;
			
		state = table[state][input];
		
		switch (state) {
			case -1:
				_errorString = "unexpected character when parsing content";
				return false;
			case statCont:
				con += _c;
				getNext();
				break;
			case statLt:
				if (!con.empty() && !contentParsed(con))
					return false;
				con.clear();
				getNext();
				break;
			case statCom:
				getNext();
				if (!parseComment())
					return false;
				// ici on est apres un "-->"
				break;
			case statEnt:
				getNext();
				if (!parseEntity())
					return false;
				con += _ent;
				break;
			case statElem:
				// ici on est deja apres le '<'
				if (!parseElement())
					return false;
				// ici on est apres '>'
				break;
			case statDone:
				// _c == '/'
				getNext();
				return true;
		}
	}
	return false;
}

// commence apres un "<!" finit apres un "-->"
bool XmlReader::parseComment()
{
	const int statInit  = 0; 
	const int statDash1 = 1; // lire '-'
	const int statDash2 = 2; // lire '-'
	const int statCom   = 3; // lit commentaire
	const int statComD  = 4; // on a lu un '-' dans le commentaire
	const int statComE  = 5; // on a lu deux '-'
	const int statDone  = 6;
	
	const int inpDash = 0; // -
	const int inpGt   = 1; // >
	const int inpUnk  = 2;
	
	static const int table[7][3] = {
	//    inpDash    inpGt      inpUnk    
		{ statDash1,  -1,        -1      }, // statInit
		{ statDash2,  -1,        -1      }, // statDash1
		{ statComD,   statCom,   statCom }, // statDash2
		{ statComD,   statCom,   statCom }, // statCom
		{ statComE,   statCom,   statCom }, // statComD
		{ -1,         statDone,  -1      }, // statComE
		{ -1,         -1,        -1      }, // statDone
	};
	
	int state = statInit;
	int input = 0;
	
	string com;

	for (;;) {
		if (_input->eof()) {
			_errorString = "unexpected end";
			return false;
		}

		if (_c == '-')
			input = inpDash;
		else if (_c == '>')
			input = inpGt;
		else
			input = inpUnk;
			
		state = table[state][input];

		switch (state) {
			case -1:
				_errorString = "unexpected character when parsing comment";				
				return false;
			case statCom:
			case statComD:
				com += _c;
			case statDash1:
			case statDash2:
				getNext();
				break;
			case statComE:
				com.pop_back(); // enleve le '-' qu'a mit statComD
				if (!commentParsed(com))
					return false;
				getNext();
				break;
			case statDone:
				getNext();
				return true;
		}
	}
	return false;
}

// commence apres un "&" finit apres un ";"
bool XmlReader::parseEntity()
{
	/*
	 * &lt;     <   less than
	 * &gt;     >   greater than
	 * &amp;    &   ampersand 
	 * &apos;   '   apostrophe
	 * &quot;   "   quotation mark
	 * */
	
	const int statInit = 0;
	const int statRead = 1;
	const int statDone = 2;
	
	const int inpOk   = 0; // ltgamposqu
	const int inpSemi = 1; // ;
	const int inpUnk  = 2; 

	static const int table[3][3] = {
	//    inpOk    inpSemi      inpUnk    
		{ statRead,  -1,        -1      }, // statInit
		{ statRead,  statDone,  -1      }, // statRead
		{ -1,        -1,        -1      }, // statDone
	};

	int state = statInit;
	int input = 0;
	
	char str[5];
	int pos = 0;
	
	for (;;) {
		if (_input->eof()) {
			_errorString = "unexpected end";
			return false;
		}

		if (_c == ';')
			input = inpSemi;
		else if (strchr("ltgamposqu", _c) != nullptr)
			input = inpOk;
		else
			input = inpUnk;
			
		state = table[state][input];

		switch (state) {
			case -1:
				_errorString = "unexpected character when parsing entity";				
				return false;
			case statRead:
				if (pos >= 4) {
					_errorString = "bad entity";
					return false;
				}
				str[pos++] = _c;
				getNext();
				break;
			case statDone:
				str[pos] = '\0';
				if (strcmp(str, "lt") == 0)
					_ent = '<';
				else if (strcmp(str, "gt") == 0)
					_ent = '>';
				else if (strcmp(str, "amp") == 0)
					_ent = '&';
				else if (strcmp(str, "apos") == 0)
					_ent = '\'';
				else if (strcmp(str, "quot") == 0)
					_ent = '\"';
				else {
					_errorString = "bad entity";
					return false;
				}
				getNext();
				return true;
		}
	}
}

void XmlReader::getNext()
{
	_c = _input->get();
	
	if (_c == '\n') {
		_line++;
		_column = -1;
	}
	_column++; // 1st char of a line => column = 1
}
