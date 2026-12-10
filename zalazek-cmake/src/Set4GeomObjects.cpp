#include "Set4GeomObjects.hh"

#include <iostream>
#include <stdexcept>

using namespace std;

bool Set4GeomObjects::AddGeomObj(const std::string &ObjName){
    shared_ptr<GeomObject> pObj;

    //lock_guard<mutex> Lock(_MapGuard);

    try {
        pObj = make_shared<GeomObject>(ObjName);
    }
    catch (const exception &e){
        cerr << "!!!" << e.what() << endl;
        return false;
    }

    return AddGeomObj(pObj);
}

bool Set4GeomObjects::AddGeomObj(std::shared_ptr<GeomObject> pObj){

    if(!pObj){
        return false;
    }

    lock_guard<mutex> Lock(_MapGuard);

    if(find(pObj->GetName()) != end()){
        cerr << "!!! Obiekt \"" << pObj->GetName()
            << "\" już istnieje" << endl;
        return false;
    }

    (*this)[pObj->GetName()] = pObj;
    return true;
}

std::shared_ptr<GeomObject> Set4GeomObjects::FindGeomObj(const std::string &ObjName) const {
    lock_guard<mutex> Lock(_MapGuard);

    const_iterator it = find(ObjName);

    if(it == end()){
        return shared_ptr<GeomObject>();
    }

    return it->second;
}

bool Set4GeomObjects::CheckKinematicChains() const {
    lock_guard<mutex> Lock(_MapGuard);
    bool Ok = true;

    for(const_iterator Item = begin(); Item != end(); ++Item){
        const string &Name = Item->first;

        if(Name.empty() || Name.front() == '.' || Name.back() == '.' ||
           Name.find("..") != string::npos){
            cerr << "!!! Niepoprawna nazwa obiektu \"" << Name
                 << "\" (pusta nazwa lub pusty element lancucha)" << endl;
            Ok = false;
            continue;
        }

        size_t Pos = Name.rfind('.');
        if(Pos == string::npos) continue;

        string Parent = Name.substr(0, Pos);
        if(find(Parent) == end()){
            cerr << "!!! Obiekt \"" << Name << "\" jest następnikiem obiektu \""
                 << Parent << "\", którego nie ma na scenie" << endl;
            Ok = false;
        }
    }

    return Ok;
}

void Set4GeomObjects::PrintAll(ComChannel &Channel) const {
    lock_guard<mutex> Lock(_MapGuard);

    for(const_iterator Item = begin(); Item != end(); ++Item){
        lock_guard<GeomObject> ObjLock(*Item->second);
        Channel.print(Item->second->InfoString());
    }
}