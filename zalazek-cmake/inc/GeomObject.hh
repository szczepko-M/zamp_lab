#ifndef GEOMOBJECT_HH
#define GEOMOBJECT_HH

#include <string>
#include <mutex>
#include "g3dVector.hh"

class GeomObject {
    private:
        std::string _Name;
        std::string _Type;
        g3d::Vector _Pos_m;
        g3d::Vector _RotAng_deg;
        g3d::Vector _Scale;
        g3d::Vector _Shift;
        g3d::Vector _RGB;
        std::mutex _Guard;

    public:
        GeomObject() = default;
        explicit GeomObject(const std::string& Name,
                            const std::string& Type = "Cuboid",
                            const g3d::Vector& Pos_m = g3d::Vector(0.0, 0.0, 0.0),
                            const g3d::Vector& RotAng_deg = g3d::Vector(0.0, 0.0, 0.0),
                            const g3d::Vector& Scale = g3d::Vector(1.0, 1.0, 1.0),
                            const g3d::Vector& Shift = g3d::Vector(0.0, 0.0, 0.0),
                            const g3d::Vector& RGB = g3d::Vector(128.0, 128.0, 128.0)
                        );
        
        const std::string& GetName() const {return _Name;};
        void SetName(const std::string& Name) {_Name = Name;};
        const g3d::Vector& GetPos_m() const {return _Pos_m;};
        const g3d::Vector& GetRotAng_deg() const {return _RotAng_deg;};
        const g3d::Vector& GetScale() const {return _Scale;};
        const g3d::Vector& GetShift() const {return _Shift;};
        const g3d::Vector& GetRGB() const {return _RGB;};
        g3d::Vector& UsePos_m() {return _Pos_m;};
        g3d::Vector& UseRotAng_deg() {return _RotAng_deg;};
        g3d::Vector& UseScale() {return _Scale;};
        g3d::Vector& UseShift() {return _Shift;};
        g3d::Vector& UseRGB() {return _RGB;};

        std::string InfoString() const;
        
        void lock(){_Guard.lock();};
        void unlock(){_Guard.unlock();};
};

#endif