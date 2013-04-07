#include "xml.hh"
#include <iostream>
#include <sstream>
#include <fstream>

using namespace std;

class Test : public XmlReader {
public:
	virtual bool startTagParsed(const std::string& tagname, const std::list<std::pair<std::string, std::string>>& attrib) {
		cout << "start tag : \"" << tagname << "\"" << endl;
		for (auto att : attrib) {
			cout << "attrib    : \"" << att.first << "\" -> \"" << att.second << "\"" << endl; 
		}
		return true;
	}
	virtual bool emptyTagParsed(const std::string& tagname, const std::list<std::pair<std::string, std::string>>& attrib) {
		cout << "empty tag : \"" << tagname << "\"" << endl;
		for (auto att : attrib) {
			cout << "attrib    : \"" << att.first << "\" -> \"" << att.second << "\"" << endl; 
		}
		return true;
	}
	virtual bool endTagParsed(const std::string& tagname) {
		cout << "end tag   : \"" << tagname << "\"" << endl;
		return true;
	}
	virtual bool contentParsed(const std::string& content) {
		cout << "content   : \"" << content << "\"" << endl;
		return true;
	}
	virtual bool commentParsed(const std::string& comment) {
		cout << "comment   : \"" << comment << "\"" << endl;
		return true;
	}
	virtual bool processingInstructionParsed(const std::string& target, const std::string& attrib) {
		cout << "PI        : \"" << target << "\"" << " with \"" << attrib << "\"" << endl;
		return true;
	}
};

int main()
{
	ifstream file("test.xml");
	if (!file.is_open()) {
		cout << "ouvrir pas pouvoir" << endl;
		return 1;
	}
		
	Test t;
	if (!t.parse(&file)) {
		cout << "return false" << endl;
		cout << t.line() << ":" << t.column() << " " << t.errorString() << endl;
	}
}
