#ifndef CONFIGURATION_HH
#define CONFIGURATION_HH

#include "GeomObj.hh"
#include <list>

class Configuration {
  std::list<GeomObj> lObjects;
  std::list<std::string> lLibs;

public:
  void AddObj(const GeomObj& geom_obj) {lObjects.pushback(geom_obj);}
  void AddLib(const std::string& lib_name) {lLibs.pushback(lib_name);}

  const std::list<std::string> & GetLibs() const {return lLibs;}
  const std::list<GeomObj> & GetObjs() const {return lObjects;}

};


#endif
