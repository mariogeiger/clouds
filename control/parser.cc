#include "parser.hh"
#include "mountsimple.hh"
#include "mountraw.hh"
#include "mountrange.hh"
#include "stringutil.hh"
#include <iostream>
#include <fstream>
using namespace std;

Parser::Parser(System* sys) :
	m_sys(sys)
{
}

bool Parser::parse(std::string fileName)
{
	while (!m_current.empty()) m_current.pop();
	m_current.push(XmlElement());
	
	fstream file(fileName, fstream::in);
	if (!file.is_open()) {
		cerr << "error : cannot open the file : " << fileName << endl;
		return false;
	}
	if (!XmlReader::parse(&file)) {
		cerr << "error : " << line() << ":" << column() << " " << errorString() << endl;
		return false;
	}
	file.close();
	XmlElement e = m_current.top();
	if (e.childrenCount() != 1) {
		cerr << "error : no root element in document" << endl;
		return false;
	}
	e = e.child(0);
	if (e.tagname() != "system") {
		cerr << "error : the root element need to be \"system\"" << endl;
		return false;
	}
	double d1;
	if (e.attributeValue("lambda", &d1)) {
		//m_sys->set_lambda(d1);
	} else {
		cerr << "warning : no lambda attribute given" << endl;
	}
	int i1, i2, i3;
	if (e.attributeValue("size", &i1, &i2, &i3)) {
		//m_sys->set_size(i1, i2, i3);
	} else {
		cerr << "warning : no size attribute given" << endl;
	}
	if (e.attributeValue("plainWindSpeed", &d1)) {
		//m_sys->set_plain_wind_speed(d1);
	} else {
		cerr << "warning : no plainWindSpeed attribute given" << endl;
	}
	if (e.attributeValue("plainTemperature", &d1)) {
		//m_sys->set_plain_temperature(d1);
	} else {
		cerr << "warning : no plainTemperature attribute given" << endl;
	}
	if (e.attributeValue("plainPressure", &d1)) {
		//m_sys->set_plain_pressure(d1);
	} else {
		cerr << "warning : no plainPressure attribute given" << endl;
	}
	if (e.attributeValue("humidity", &d1)) {
		//m_sys->set_humidity(d1);
	} else {
		cerr << "warning : no humidity attribute given" << endl;
	}
	if (e.attributeValue("epsilon", &d1)) {
		//m_sys->set_epsilon(d1);
	} else {
		cerr << "warning : no epsilon attribute given" << endl;
	}
	if (e.attributeValue("precision", &d1)) {
		//m_sys->set_plain_precision(d1);
	} else {
		cerr << "warning : no precision attribute given" << endl;
	}
	if (e.attributeValue("maxiter", &i1)) {
		//m_sys->set_plain_maxiter(i1);
	} else {
		cerr << "warning : no maxiter attribute given" << endl;
	}
	
	
	
	if (e.childrenCount() == 0) {
		cerr << "error : nothing in the system element" << endl;
		return false;
	}
	XmlElement m = e.child(0);
	if (m.tagname() == "mountrange" || m.tagname() == "mountsimple" || m.tagname() == "mountraw")
		if (!parseMount(m, nullptr))
			return false;

	return true;
}

bool Parser::parseMount(const XmlElement& m, MountRange *range)
{
	if (m.tagname() == "mountsimple") {
		double positionx, positiony, alt, spreadx, spready;
		if (m.attributeValue("position", &positionx, &positiony) &&
		    m.attributeValue("alt", &alt) &&
		    m.attributeValue("spread", &spreadx, &spready)) {
			MountSimple simple(positionx, positiony, alt, spreadx, spready);
			if (range == nullptr)
				m_sys->set_mount(simple);
			else
				range->addMount(simple);
			return true;
		} else {
			cerr << "error : cannot create a simple mountain without position, alt and spread" << endl;
			return false;
		}
	}
	
	if (m.tagname() == "mountraw" && m.cdsectCount() == 1) {
		int nx, ny;
		if (m.attributeValue("size", &nx, &ny)) {
			MountRaw raw(nx, ny);
			vector<string> lines = split(m.cdsect(0), '\n');
			for (auto l : lines) {
				vector<string> t = splitws(l);
				if (t.size() == 0) continue;
				if (t.size() != 3) {
					cerr << "error : wrong format, <x> <y> <alt> needed \"" << l << "\"" << endl;
					return false;
				}
				bool ok1, ok2, ok3;
				int x = stringtointeger(t[0], &ok1);
				int y = stringtointeger(t[1], &ok2);
				double alt = stringtonumber(t[2], &ok3);
				if (!ok1 || !ok2 || !ok3) {
					cerr << "error : this are not numbers \"" << l << "\"" << endl;
					return false;
				}
				if (x < 0 || x >= nx || y < 0 || y >= ny) {
					cerr << "error : data out of range" << endl;
					return false;
				}
				raw.setAlt(x, y, alt);
			}
			if (range == nullptr)
				m_sys->set_mount(raw);
			else
				range->addMount(raw);
			return true;
		} else {
			cerr << "error : cannot create a mountraw without size" << endl;
			return false;
		}
	}
	
	if (m.tagname() == "mountrange") {
		MountRange range2;
		for (size_t i = 0; i < m.childrenCount(); ++i) {
			parseMount(m.child(i), &range2);
		}
		if (range == nullptr)
			m_sys->set_mount(range2);
		else
			range->addMount(range2);
		return true;
	}
	
	cerr << "error : wrong tagname mountain expected" << endl;
	return false;
}

bool Parser::startTagParsed(const std::string& tagname, const std::map<std::string, std::string>& attribs)
{
	XmlElement elem;
	elem.setTagName(tagname);
	elem.setAttribs(attribs);
	m_current.push(elem);
	return true;
}

bool Parser::emptyTagParsed(const std::string& tagname, const std::map<std::string, std::string>& attribs) 
{
	XmlElement elem;
	elem.setTagName(tagname);
	elem.setAttribs(attribs);
	m_current.top().addChild(elem);
	return true;
}

bool Parser::endTagParsed(const std::string& tagname) 
{
	XmlElement elem = m_current.top();
	m_current.pop();
	m_current.top().addChild(elem);
	return true;
}

bool Parser::contentParsed(const std::string& content) 
{
	return true;
}

bool Parser::commentParsed(const std::string& comment) 
{
	return true;
}

bool Parser::processingInstructionParsed(const std::string& target, const std::string& data) 
{
	return true;
}

bool Parser::cdataSectionParsed(const std::string& data) 
{
	m_current.top().addCDSect(data);
	return true;
}





/***********************************************************************
 * 
 **********************************************************************/

XmlElement::XmlElement()
{
}

XmlElement::XmlElement(const XmlElement& other) :
	m_tagname(other.m_tagname),
	m_attribs(other.m_attribs),
	m_CDSect(other.m_CDSect)
{
	for (auto ptr : other.m_children)
		m_children.push_back(new XmlElement(*ptr));
}

XmlElement::XmlElement(XmlElement&& other) :
	m_tagname(other.m_tagname),
	m_attribs(other.m_attribs),
	m_children(other.m_children),
	m_CDSect(other.m_CDSect)
{
	other.m_children.clear();
}

XmlElement::~XmlElement()
{
	for (auto ptr : m_children)
		delete ptr;
}

XmlElement& XmlElement::operator =(XmlElement other)
{
	//using std::swap; // eable ADL
	swap(m_tagname, other.m_tagname);
	swap(m_attribs, other.m_attribs);
	swap(m_children, other.m_children);
	swap(m_CDSect, other.m_CDSect);
	return *this;
}

const std::string& XmlElement::tagname() const
{
	return m_tagname;
}

void XmlElement::setTagName(const std::string& tagname)
{
	m_tagname = tagname;
}

void XmlElement::setAttribs(const std::map<std::string, std::string>& attribs)
{
	m_attribs = attribs;
}

std::string XmlElement::attribute(const std::string& name, bool* ok) const
{
	if (ok) *ok = true;
	auto it = m_attribs.find(name);
	if (it != m_attribs.end())
		return it->second;
	if (ok) *ok = false;
	return "";
}

bool XmlElement::attributeValue(const std::string& name, double* val1) const
{
	bool ok;
	string a = attribute(name, &ok);
	if (!ok) return false;
	*val1 = stringtonumber(a, &ok);
	return ok;
}

bool XmlElement::attributeValue(const std::string& name, double* val1, double* val2) const
{
	bool ok;
	vector<string> v = split(attribute(name, &ok), ',');
	if (!ok) return false;
	if (v.size() != 2) return false;
	*val1 = stringtonumber(v[0], &ok);
	if (!ok) return false;
	*val2 = stringtonumber(v[1], &ok);
	return ok;
}

bool XmlElement::attributeValue(const std::string& name, double* val1, double* val2, double* val3) const
{
	bool ok;
	vector<string> v = split(attribute(name, &ok), ',');
	if (!ok) return false;
	if (v.size() != 3) return false;
	*val1 = stringtonumber(v[0], &ok);
	if (!ok) return false;
	*val2 = stringtonumber(v[1], &ok);
	if (!ok) return false;
	*val3 = stringtonumber(v[2], &ok);
	return ok;
}

bool XmlElement::attributeValue(const std::string& name, int* val1) const
{
	bool ok;
	string a = attribute(name, &ok);
	if (!ok) return false;
	*val1 = stringtointeger(a, &ok);
	return ok;
}

bool XmlElement::attributeValue(const std::string& name, int* val1, int* val2) const
{
	bool ok;
	vector<string> v = split(attribute(name, &ok), ',');
	if (!ok) return false;
	if (v.size() != 2) return false;
	*val1 = stringtointeger(v[0], &ok);
	if (!ok) return false;
	*val2 = stringtointeger(v[1], &ok);
	return ok;
}

bool XmlElement::attributeValue(const std::string& name, int* val1, int* val2, int* val3) const
{
	bool ok;
	vector<string> v = split(attribute(name, &ok), ',');
	if (!ok) return false;
	if (v.size() != 3) return false;
	*val1 = stringtointeger(v[0], &ok);
	if (!ok) return false;
	*val2 = stringtointeger(v[1], &ok);
	if (!ok) return false;
	*val3 = stringtointeger(v[2], &ok);
	return ok;
}

const XmlElement& XmlElement::child(size_t i) const
{
	return *m_children[i];
}

size_t XmlElement::childrenCount() const
{
	return m_children.size();
}

const std::string& XmlElement::cdsect(size_t i) const
{
	return m_CDSect[i];
}

size_t XmlElement::cdsectCount() const
{
	return m_CDSect.size();
}

void XmlElement::addChild(const XmlElement& elem)
{
	m_children.push_back(new XmlElement(elem));
}

void XmlElement::addChild(XmlElement&& elem)
{
	m_children.push_back(new XmlElement(std::move(elem)));
}

void XmlElement::addCDSect(const std::string& data)
{
	m_CDSect.push_back(data);
}
