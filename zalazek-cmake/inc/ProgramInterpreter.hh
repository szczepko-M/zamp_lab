#ifndef PROGRAMINTERPRETER_HH
#define PROGRAMINTERPRETER_HH

#include "Set4LibInterfaces.hh"
#include "Set4GeomObjects.hh"
#include "ComChannel.hh"
#include "Configuration.hh"

class ProgramInterpreter{
    Set4LibInterfaces _LibManager;
    Set4GeomObjects _Scn;
    ComChannel _ComChannel;

    bool LoadScene(const Configuration &Config);
    bool LoadPlugins(const Configuration &Config);

    public:
        bool Init(const std::string &ConfigDir);
        bool ExecProgram(const char* FileName_Prog);
};



#endif