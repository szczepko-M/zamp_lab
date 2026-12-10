#ifndef SET4GEOMOBJECTS_HH
#define SET4GEOMOBJECTS_HH

#include <map>
#include <GeomObject.hh>
#include <string>
#include <memory>
#include <mutex>

#include "ComChannel.hh"

class Set4GeomObjects : public std::map<std::string, std::shared_ptr<GeomObject>> {
    mutable std::mutex _MapGuard;

    public:
        bool AddGeomObj(const std::string &ObjName);
        std::shared_ptr<GeomObject> FindGeomObj(const std::string &ObjName) const;

        bool AddGeomObj(std::shared_ptr<GeomObject> pObj);

        bool CheckKinematicChains() const;

        void PrintAll(ComChannel &Channel) const;
};



#endif