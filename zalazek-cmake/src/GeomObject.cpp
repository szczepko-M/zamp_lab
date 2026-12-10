#include "GeomObject.hh"
//#include "g3dVector.hh"

#include <cmath>
#include <sstream>

using namespace std;

GeomObject::GeomObject(const string& Name,
                       const string& Type,
                       const g3d::Vector& Pos_m,
                       const g3d::Vector& RotAng_deg,
                       const g3d::Vector& Scale,
                       const g3d::Vector& Shift,
                       const g3d::Vector& RGB) :
                       _Name(Name),
                       _Type(Type),
                       _Pos_m(Pos_m),
                       _RotAng_deg(RotAng_deg),
                       _Scale(Scale),
                       _Shift(Shift),
                       _RGB(RGB){}

static string Fmt(const g3d::Vector& V, bool AsInt = false)
{
    ostringstream S;
    S << "(";
    for (unsigned i = 0; i < 3; ++i) {
        if (i) S << ",";
        if (AsInt) S << std::lround(V[i]);
        else       S << V[i];
    }
    S << ")";
    return S.str();
}

string GeomObject::InfoString() const
{
    ostringstream S;
    S << "Name=" << _Name << " Typ=" << _Type << "\n"
      << "RotXYZ_deg=" << Fmt(_RotAng_deg)
      << " Scale="     << Fmt(_Scale)
      << " Shift="     << Fmt(_Shift)
      << " Trans_m="   << Fmt(_Pos_m) << "\n"
      << "RGB="        << Fmt(_RGB, true);
    return S.str();
}