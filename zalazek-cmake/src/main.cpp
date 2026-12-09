#include <iostream>
#include <fstream>
#include <memory>
#include <string>
//#include "AbstractInterp4Command.hh"
//#include "Set4LibInterfaces.hh"
#include "ProgramInterpreter.hh"
#include <functional>
#include <thread>

using namespace std;

#ifndef DEFAULT_CMD_DIR
#define DEFAULT_CMD_DIR "."
#endif

static const char *DefaultCmdFile_1 = DEFAULT_CMD_DIR "/opis_dzialan_1.cmd";
static const char *DefaultCmdFile_2 = DEFAULT_CMD_DIR "/opis_dzialan_2.cmd";

// --- funkcja do thread'a ---
static void RunProgram(ProgramInterpreter &Interp, const char* cmdfilename, bool &result){
    result = Interp.ExecProgram(cmdfilename);
}

int main(int argc, char **argv){
  if(argc != 2 && argc != 4){
    cerr << "Uzycie: " << argv[0]
         << " kartoteka_konf [plik_polecen_1 plik_polecen_2]" << endl
         << "  kartoteka_konf  - kartoteka zawierajaca pliki config.xml i config.xsd" << endl;
    return 1;
  }

  const char* ConfigDir = argv[1];
  const char* CmdFileName_1 = (argc == 4) ? argv[2] : DefaultCmdFile_1;
  const char* CmdFileName_2 = (argc == 4) ? argv[3] : DefaultCmdFile_2;

  ProgramInterpreter prog_interp;

  if(!prog_interp.Init(ConfigDir)){
    return 1;
  }

  bool prog_OK_1 = false;
  bool prog_OK_2 = false;

  thread Th_1(RunProgram, ref(prog_interp), CmdFileName_1, ref(prog_OK_1));
  thread Th_2(RunProgram, ref(prog_interp), CmdFileName_2, ref(prog_OK_2));

  Th_1.join();
  Th_2.join();

  cout << "Thread 1: " << prog_OK_1 << endl;
  cout << "Thread_2: " << prog_OK_2 << endl;

  bool final_result = (prog_OK_1 && prog_OK_2) ? 0 : 1;

  return final_result;
}
