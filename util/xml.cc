#include "xml.hh"

XmlExeption::XmlExeption(Types type, const wxString& message) :
	_type(type), _message(message)
{
}

XmlNode::XmlNode()
{
}

XmlNode::XmlNode(const wxString& content) :
	_name(wxT("/")), _fullName(wxT("")), _content(content)
{
}

XmlNode::XmlNode(const XmlNode &parent, const wxString& name, const wxString& content) :
	_name(name), _fullName(parent._fullName + wxT("/") + name), _content(content)
{
}

XmlNode XmlNode::nextNode()
{
	_content.Trim(false);
	if (_content.IsEmpty())
		return XmlNode(); // return an invalid node
		
	// get next start-tag
	if (_content[0] != '<')
		throw XmlExeption(XmlExeption::StartTagExpected, wxT("expected start-tag in the content when call nextNode, this is not a tag : ") + _content.Left(10) + wxT("..."));
	if (_content[1] == '/')
		throw XmlExeption(XmlExeption::StartTagExpected, wxT("expected start-tag in the content when call nextNode, this is an end-tag : ") + _content.Left(10) + wxT("..."));
	
	wxString tagName = _content.BeforeFirst('>');
	_content = _content.Mid(tagName.Len() + 1); // remove the start-tag from content
	
	tagName = tagName.Mid(1); // remove the '<'
	// if <TAG/>  =>  create an empty content node
	if (tagName.Last() == '/') {
		return XmlNode(*this, tagName.Left(tagName.Len() - 1), wxT(""));
	}

	// get tag content while
	// reaching the end-tag coresponding
	wxString startTag = wxT("<") + tagName + wxT(">");
	wxString endTag = wxT("</") + tagName + wxT(">");
	size_t startTagPosition; // position of the next start-tag
	size_t endTagPosition; // position of the next end-tag
	size_t startTagStart = 0, endTagStart = 0;
	do {
		startTagPosition = _content.find(startTag, startTagStart);
		endTagPosition = _content.find(endTag, endTagStart);
		if (endTagPosition == std::string::npos) // if no close token found
			throw XmlExeption(XmlExeption::EndTagExpected, wxT("cannot found the coresponding end-tag :") + endTag);
		startTagStart = startTagPosition + 1;
		endTagStart = endTagPosition + 1;
	} while (startTagPosition < endTagPosition); // redo if there is a start-tag before the next end-tag
	
	wxString tagContent = _content.Left(endTagPosition);

	_content = _content.Mid(endTagPosition + endTag.Len());
	
	// create a node with the name and the content
	return XmlNode(*this, tagName, tagContent);
}
