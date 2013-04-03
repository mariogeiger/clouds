#include "xml.hh"
#include <iostream>
#define _(l) #l

using namespace std;

int main()
{
	wxString str(_(
	<objets>
		<livre>
			<titre>Astérix chez les Belges</titre>
			<auteur>René Goscinny</auteur>
			<auteur>Albert Uderzo</auteur>
		</livre>
		<poupée_russe>
			<poupée_russe>
				<poupée_russe>
					C'est une poupée, qui dit non, non, noooooon
				</poupée_russe>
			</poupée_russe>
		</poupée_russe>
	</objets>)
    , wxConvUTF8);
	
	try {
		XmlNode root = XmlNode::fromFile(wxT("test.xml"));
		XmlNode node = root.nextNode(); // main node
		if (node.isValid()) {
			cout << "Main node name : " << node.fullName().mb_str(wxConvLocal) << endl << endl;
			XmlNode n = node.nextNode();
			while (n.isValid()) {
				cout << "Node name : " << n.fullName().mb_str(wxConvLocal) << endl;
				cout << "Node content : " << n.content().mb_str(wxConvLocal) << endl;
				cout << "Rest of content : " << node.content().mb_str(wxConvLocal) << endl << endl;
				n = node.nextNode();
			}
		} else {
			cout << "xml file empty" << endl;
		}
	} catch (const XmlExeption& e) {
		cout << "there is an exeption !" << endl;
		cout << e.message().mb_str(wxConvLocal) << endl;
	}
}
