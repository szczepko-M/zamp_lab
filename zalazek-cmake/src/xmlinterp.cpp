#include "xmlinterp.hh"

#include <xercesc/sax2/SAX2XMLReader.hpp>
#include <xercesc/sax2/XMLReaderFactory.hpp>

#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>

using namespace std;
using namespace xercesc;

namespace {

string ToStd(const XMLCh *pStr)
{
  char *pTmp = XMLString::transcode(pStr);
  string Res(pTmp);
  XMLString::release(&pTmp);
  return Res;
}

/*! Pobiera wartosc atrybutu o podanej nazwie; false, gdy go nie ma. */
bool GetAttr(const Attributes &rAttrs, const char *AttrName, string &rValue)
{
  XMLCh *pName = XMLString::transcode(AttrName);
  const XMLCh *pVal = rAttrs.getValue(pName);
  XMLString::release(&pName);
  if (!pVal) return false;
  rValue = ToStd(pVal);
  return true;
}

/*! Czyta dokladnie trzy liczby (i nic wiecej) z napisu. */
bool ParseVec3(const string &Text, g3d::Vector &rVec)
{
  istringstream IStrm(Text);
  double x, y, z;

  if (!(IStrm >> x >> y >> z)) return false;
  IStrm >> ws;
  if (!IStrm.eof()) return false;

  rVec = g3d::Vector(x, y, z);
  return true;
}

/*! Czyta dokladnie trzy liczby calkowite z zakresu [0,255]. */
bool ParseRGB(const string &Text, g3d::Vector &rVec)
{
  istringstream IStrm(Text);
  int r, g, b;

  if (!(IStrm >> r >> g >> b)) return false;
  IStrm >> ws;
  if (!IStrm.eof()) return false;
  for (int c : {r, g, b}) {
    if (c < 0 || c > 255) return false;
  }

  rVec = g3d::Vector(r, g, b);
  return true;
}

}  // namespace


void XMLInterp4Config::Fail(const string &Msg)
{
  if (_Failed) return;
  _Failed = true;

  cerr << "!!! Plik konfiguracyjny";
  if (_pLocator) cerr << ", linia " << _pLocator->getLineNumber();
  cerr << ": " << Msg << endl;
}


/*!
 * Analizuje atrybuty elementu \p Lib i zapisuje nazwe biblioteki
 * w konfiguracji.
 */
void XMLInterp4Config::ProcessLibAttrs(const Attributes &rAttrs)
{
  string LibName;

  if (!GetAttr(rAttrs, "Name", LibName) || LibName.empty()) {
    Fail("element Lib wymaga niepustego atrybutu Name");
    return;
  }

  _rConfig.AddLibName(LibName);
}


/*!
 * Analizuje atrybuty elementu opisujacego bryle (Cuboid, Prism, Pyramid,
 * Sphere, Hemisphere). Brakujace atrybuty otrzymuja wartosci domyslne
 * (zdefiniowane w ObjectDesc).
 */
void XMLInterp4Config::ProcessObjectAttrs(const string &rType,
                                          const Attributes &rAttrs)
{
  ObjectDesc Obj;
  string     Val;

  Obj.Type = rType;

  if (!GetAttr(rAttrs, "Name", Obj.Name) || Obj.Name.empty()) {
    Fail("element " + rType + " wymaga niepustego atrybutu Name");
    return;
  }

  const string Where = rType + " \"" + Obj.Name + "\": ";

  if (GetAttr(rAttrs, "Shift", Val) && !ParseVec3(Val, Obj.Shift)) {
    Fail(Where + "niepoprawna wartosc atrybutu Shift (\"" + Val + "\")");
    return;
  }
  if (GetAttr(rAttrs, "Scale", Val)) {
    if (!ParseVec3(Val, Obj.Scale)) {
      Fail(Where + "niepoprawna wartosc atrybutu Scale (\"" + Val + "\")");
      return;
    }
    if (Obj.Scale[0] < 0 || Obj.Scale[1] < 0 || Obj.Scale[2] < 0) {
      Fail(Where + "wspolczynniki skali nie moga byc ujemne");
      return;
    }
  }
  if (GetAttr(rAttrs, "RotXYZ_deg", Val) && !ParseVec3(Val, Obj.RotXYZ_deg)) {
    Fail(Where + "niepoprawna wartosc atrybutu RotXYZ_deg (\"" + Val + "\")");
    return;
  }
  if (GetAttr(rAttrs, "Trans_m", Val) && !ParseVec3(Val, Obj.Trans_m)) {
    Fail(Where + "niepoprawna wartosc atrybutu Trans_m (\"" + Val + "\")");
    return;
  }
  if (GetAttr(rAttrs, "RGB", Val) && !ParseRGB(Val, Obj.RGB)) {
    Fail(Where + "RGB wymaga trzech liczb calkowitych z zakresu [0,255] (\""
         + Val + "\")");
    return;
  }

  _rConfig.AddObject(Obj);
}


void XMLInterp4Config::WhenStartElement(const string &rElemName,
                                        const Attributes &rAttrs)
{
  if (rElemName == "Lib") {
    ProcessLibAttrs(rAttrs);
    return;
  }

  if (rElemName == "Cuboid" || rElemName == "Prism" ||
      rElemName == "Pyramid" || rElemName == "Sphere" ||
      rElemName == "Hemisphere") {
    ProcessObjectAttrs(rElemName, rAttrs);
    return;
  }
  // Config, Plugins i Objects nie niosa informacji do zapamietania.
}


void XMLInterp4Config::startElement(const XMLCh *const /*pURI*/,
                                    const XMLCh *const pLocalName,
                                    const XMLCh *const /*pQName*/,
                                    const Attributes &rAttrs)
{
  if (_Failed) return;
  WhenStartElement(ToStd(pLocalName), rAttrs);
}


static void PrintParseException(const char *Title, const SAXParseException &rEx)
{
  cerr << "!!! " << Title << " (plik: " << ToStd(rEx.getSystemId())
       << ", linia: " << rEx.getLineNumber()
       << ", kolumna: " << rEx.getColumnNumber() << "): "
       << ToStd(rEx.getMessage()) << endl;
}

void XMLInterp4Config::fatalError(const SAXParseException &rException)
{
  _Failed = true;
  PrintParseException("Blad fatalny XML", rException);
}

/*! Bledy zgodnosci z gramatyka (XSD) traktowane sa jak bledy krytyczne. */
void XMLInterp4Config::error(const SAXParseException &rException)
{
  _Failed = true;
  PrintParseException("Blad w pliku XML", rException);
}

void XMLInterp4Config::warning(const SAXParseException &rException)
{
  PrintParseException("Ostrzezenie XML", rException);
}


bool ReadConfigFile(const string &XmlFile, const string &XsdFile,
                    Configuration &rConfig)
{
  for (const string *pFile : {&XmlFile, &XsdFile}) {
    if (!ifstream(*pFile).good()) {
      cerr << "!!! Nie mozna otworzyc pliku: " << *pFile << endl;
      return false;
    }
  }

  try {
    XMLPlatformUtils::Initialize();
  }
  catch (const XMLException &rEx) {
    cerr << "!!! Blad inicjalizacji parsera XML: "
         << ToStd(rEx.getMessage()) << endl;
    return false;
  }

  bool Ok = false;
  {
    // Handler musi zyc dluzej niz parser, dlatego jest zadeklarowany pierwszy.
    XMLInterp4Config Handler(rConfig);
    unique_ptr<SAX2XMLReader> pParser(XMLReaderFactory::createXMLReader());

    pParser->setFeature(XMLUni::fgSAX2CoreNameSpaces, true);
    pParser->setFeature(XMLUni::fgSAX2CoreValidation, true);
    pParser->setFeature(XMLUni::fgXercesDynamic, false);
    pParser->setFeature(XMLUni::fgXercesSchema, true);
    pParser->setFeature(XMLUni::fgXercesSchemaFullChecking, true);
    pParser->setFeature(XMLUni::fgXercesValidationErrorAsFatal, true);

    pParser->setContentHandler(&Handler);
    pParser->setErrorHandler(&Handler);

    try {
      if (!pParser->loadGrammar(XsdFile.c_str(),
                                Grammar::SchemaGrammarType, true)) {
        cerr << "!!! Plik \"" << XsdFile << "\", ktory zawiera opis gramatyki, "
             << "nie moze zostac wczytany." << endl;
      } else {
        pParser->setFeature(XMLUni::fgXercesUseCachedGrammarInParse, true);
        pParser->parse(XmlFile.c_str());
        Ok = !Handler.Failed();
      }
    }
    catch (const XMLException &rEx) {
      cerr << "!!! Wyjatek parsera XML: " << ToStd(rEx.getMessage()) << endl;
    }
    catch (const SAXParseException &rEx) {
      PrintParseException("Blad parsowania", rEx);
    }
    catch (...) {
      cerr << "!!! Nieoczekiwany wyjatek podczas czytania pliku XML." << endl;
    }
  }

  XMLPlatformUtils::Terminate();
  return Ok;
}
