// 0x0000000140149EA0  Source/D2Client/Game/ControllerManager.cpp
// D2R-only (controller targeting): reads a rapidjson value as a float: rapidjson 1.1's GenericValue::GetDouble
// (asserts IsNumber at document.h line 1746 and the uint64 flag at line 1751) narrowed to float. A member: the
// object in rcx is not used.
#include "D2Assert.h"

namespace rapidjson
{
enum
{
    kNumberFlag = 0x10,
    kIntFlag = 0x20,
    kUintFlag = 0x40,
    kInt64Flag = 0x80,
    kUint64Flag = 0x100,
    kDoubleFlag = 0x200,
};

class GenericValue
{
public:
    bool IsNumber() const
    {
        return (data_.f.flags & kNumberFlag) != 0;
    }

    double GetDouble() const
    {
#line 1746 "package_cache\\RapidJSON\\1.1.0.3\\include\\rapidjson\\document.h"
        D2_ASSERT(IsNumber());
        if ((data_.f.flags & kDoubleFlag) != 0) return data_.n.d;   // convert from double
        if ((data_.f.flags & kIntFlag) != 0) return data_.n.i.i;    // int -> double
        if ((data_.f.flags & kUintFlag) != 0) return data_.n.u.u;   // unsigned -> double
        if ((data_.f.flags & kInt64Flag) != 0) return static_cast<double>(data_.n.i64);   // int64_t -> double (may lose precision)
#line 1751 "package_cache\\RapidJSON\\1.1.0.3\\include\\rapidjson\\document.h"
        D2_ASSERT((data_.f.flags & kUint64Flag) != 0);
        return static_cast<double>(data_.n.u64);   // uint64_t -> double (may lose precision)
    }

    float GetFloat() const
    {
        return static_cast<float>(GetDouble());
    }

private:
    struct Flag
    {
        char payload[14];
        unsigned short flags;
    };

    union Number
    {
        struct I
        {
            int i;
            char padding[4];
        } i;
        struct U
        {
            unsigned u;
            char padding2[4];
        } u;
        long long i64;
        unsigned long long u64;
        double d;
    };

    union Data
    {
        Number n;
        Flag f;
    };

    Data data_;
};
}

// 0x0000000140149EA0
float sub_0000000140149EA0(void* pUnused, const rapidjson::GenericValue& tValue)
{
    return tValue.GetFloat();
}
