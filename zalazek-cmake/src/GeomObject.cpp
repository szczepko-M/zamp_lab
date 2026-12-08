#include "GeomObject.hh"
//#include "g3dVector.hh"

//using namespace std;

GeomObject::GeomObject(const std::string& Name,
                            const g3d::Vector& Pos_m = g3d::Vector(),
                            const g3d::Vector& RotAng_deg = g3d::Vector(),
                            const g3d::Vector& Scale = g3d::Vector(),
                            const g3d::Vector& Shift = g3d::Vector(),
                            const g3d::Vector& RGB = g3d::Vector()) : 
                            _Pos_m(Pos_m), 
                            _RotAng_deg(RotAng_deg), 
                            _Name(Name),
                            _Scale(Scale),
                            _Shift(Shift),
                            _RGB(RGB){}