#ifndef XMLINTERP4CONFIG_HH
#define XMLINTERP4CONFIG_HH

#include <string>
#include <xercesc/util/XMLString.hpp>
#include <xercesc/util/PlatformUtils.hpp>
#include <xercesc/sax/Locator.hpp>
#include <xercesc/sax/SAXParseException.hpp>
#include <xercesc/sax2/Attributes.hpp>
#include <xercesc/sax2/DefaultHandler.hpp>

#include "Configuration.hh"

/*!
 * \brief Czyta plik konfiguracyjny XML i wypelnia obiekt Configuration
 *
 * Plik jest walidowany wzgledem gramatyki z pliku XSD.
 * \param[in]  XmlFile - sciezka do pliku config.xml,
 * \param[in]  XsdFile - sciezka do pliku config.xsd,
 * \param[out] rConfig - wczytana konfiguracja.
 * \retval true  - wczytanie zakonczone powodzeniem,
 * \retval false - blad (komunikat zostaje wypisany na cerr).
 */
bool ReadConfigFile(const std::string &XmlFile,
                    const std::string &XsdFile,
                    Configuration &rConfig);

/*!
 * \brief Reakcje na elementy napotkane podczas czytania pliku XML (SAX2)
 *
 * Pierwszy napotkany blad zatrzymuje dalsze przetwarzanie elementow
 * i jest sygnalizowany przez metode Failed().
 */
class XMLInterp4Config : public xercesc::DefaultHandler {
 public:
  explicit XMLInterp4Config(Configuration &rConfig) : _rConfig(rConfig) {}

  bool Failed() const { return _Failed; }

  void setDocumentLocator(const xercesc::Locator *const pLocator) override
  { _pLocator = pLocator; }

  void startElement(const XMLCh *const pURI,
                    const XMLCh *const pLocalName,
                    const XMLCh *const pQName,
                    const xercesc::Attributes &rAttrs) override;

  void fatalError(const xercesc::SAXParseException &rException) override;
  void error(const xercesc::SAXParseException &rException) override;
  void warning(const xercesc::SAXParseException &rException) override;

 private:
  void WhenStartElement(const std::string &rElemName,
                        const xercesc::Attributes &rAttrs);
  void ProcessLibAttrs(const xercesc::Attributes &rAttrs);
  void ProcessObjectAttrs(const std::string &rType,
                          const xercesc::Attributes &rAttrs);

  /*! Zapamietuje blad (tylko pierwszy) i wypisuje go razem z numerem linii. */
  void Fail(const std::string &Msg);

  Configuration          &_rConfig;
  const xercesc::Locator *_pLocator = nullptr;
  bool                    _Failed = false;
};

#endif
