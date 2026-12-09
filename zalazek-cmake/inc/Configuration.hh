#ifndef CONFIGURATION_HH
#define CONFIGURATION_HH

#include <string>
#include <vector>
#include "g3dVector.hh"

struct ObjectDesc {
  std::string Type;                              ///< Cuboid, Prism, ...
  std::string Name;                              ///< pelna nazwa (np. Podstawa.Ramie1)
  g3d::Vector Shift      = g3d::Vector(0.0, 0.0, 0.0);
  g3d::Vector Scale      = g3d::Vector(1.0, 1.0, 1.0);
  g3d::Vector RotXYZ_deg = g3d::Vector(0.0, 0.0, 0.0);
  g3d::Vector Trans_m    = g3d::Vector(0.0, 0.0, 0.0);
  g3d::Vector RGB        = g3d::Vector(128.0, 128.0, 128.0);
    // - powyżej umieszczone są defaultowe wartości dla każdego obiektu
};

class Configuration {
  std::vector<std::string> _LibNames;
  std::vector<ObjectDesc>  _Objects;

 public:
  void AddLibName(const std::string &LibName) { _LibNames.push_back(LibName); }
  void AddObject(const ObjectDesc &Obj)       { _Objects.push_back(Obj); }

  const std::vector<std::string> &GetLibNames() const { return _LibNames; }
  const std::vector<ObjectDesc>  &GetObjects()  const { return _Objects; }
};

#endif
