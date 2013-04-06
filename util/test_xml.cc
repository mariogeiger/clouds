#include "xml.hh"
#include <iostream>
#include <sstream>

using namespace std;

class Test : public XmlReader {
public:
	virtual bool startTagParsed(const std::string& tagname) {
		cout << "start tag : \"" << tagname << "\"" << endl;
		return true;
	}
	virtual bool emptyTagParsed(const std::string& tagname) {
		cout << "empty tag : \"" << tagname << "\"" << endl;
		return true;
	}
	virtual bool endTagParsed(const std::string& tagname) {
		cout << "end tag : \"" << tagname << "\"" << endl;
		return true;
	}
	virtual bool contentParsed(const std::string& content) {
		cout << "content : \"" << content << "\"" << endl;
		return true;
	}
	virtual bool commentParsed(const std::string& comment) {
		cout << "comment : \"" << comment << "\"" << endl;
		return true;
	}
};

int main()
{
	string xml(
"<xml >con1<a1>con11<b1></b1></a1 \n"
">con2 &apos;&apos; &lt;&gt; &apos;<!--com1 &apos;-->con3</xml>");
	istringstream is(xml);
	Test t;
	if (!t.parse(&is)) {
		cout << "return false" << endl;
		cout << t.line() << ":" << t.column() << " " << t.errorString() << endl;
	}
}
