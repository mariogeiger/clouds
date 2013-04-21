#ifndef __PARSER_HH__
#define __PARSER_HH__

#include "xml.hh"
#include "system.hh"
#include "mountrange.hh"
#include <stack>
#include <vector>

//!TODO complèter et mettre dans xml.hh
class XmlElement
{
public:
	XmlElement();
	XmlElement(const XmlElement& other);
	XmlElement(XmlElement&& other);
	~XmlElement();
	XmlElement& operator =(XmlElement other);

	const std::string& tagname() const;
	void setTagName(const std::string& tagname);
	void setAttribs(const std::map<std::string, std::string>& attribs);
	
	std::string attribute(const std::string& name, bool* ok = nullptr) const;
	bool attributeValue(const std::string& name, double* val1) const;
	bool attributeValue(const std::string& name, double* val1, double* val2) const;
	bool attributeValue(const std::string& name, double* val1, double* val2, double* val3) const;
	bool attributeValue(const std::string& name, int* val1) const;
	bool attributeValue(const std::string& name, int* val1, int* val2) const;
	bool attributeValue(const std::string& name, int* val1, int* val2, int* val3) const;
	
	const XmlElement& child(size_t i) const;
	size_t childrenCount() const;
	
	const std::string& cdsect(size_t i) const;
	size_t cdsectCount() const;
	
	void addChild(const XmlElement& elem);
	void addChild(XmlElement&& elem);
	void addCDSect(const std::string& data);
private:
	std::string m_tagname;
	std::map<std::string, std::string> m_attribs;
	std::vector<XmlElement*> m_children;
	std::vector<std::string> m_CDSect;
};

class Parser : public XmlReader
{
public:
	Parser(System* sys);
	bool parse(std::string fileName);
	
private:
	bool startTagParsed(const std::string& tagname, const std::map<std::string, std::string>& attribs) override;
	bool emptyTagParsed(const std::string& tagname, const std::map<std::string, std::string>& attribs) override;
	bool endTagParsed(const std::string& tagname) override;
	bool contentParsed(const std::string& content) override;
	bool commentParsed(const std::string& comment) override;
	bool processingInstructionParsed(const std::string& target, const std::string& data) override;
	bool cdataSectionParsed(const std::string& data) override;
	
	bool parseMount(const XmlElement& m, MountRange *range);
	
	System* m_sys;
	std::stack<XmlElement> m_current;
};

#endif
