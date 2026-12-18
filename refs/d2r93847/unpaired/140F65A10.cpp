// 0x0000000140F65A10  package_cache\RapidJSON\1.1.0.3\include\rapidjson\document.h
// rapidjson 1.1's GenericValue::Size: asserts the value is an array (document.h line 1563) and returns its size.
#include "D2Assert.h"

namespace rapidjson
{
typedef unsigned int SizeType;

enum
{
    kArrayFlag = 4,   // kArrayType
};

class GenericValue
{
public:
    bool IsArray() const
    {
        return data_.f.flags == kArrayFlag;
    }

    SizeType Size() const;

private:
    struct Flag
    {
        char payload[14];
        unsigned short flags;
    };

    struct ArrayData
    {
        SizeType size;
        SizeType capacity;
        GenericValue* elements;
    };

    union Data
    {
        Flag f;
        ArrayData a;
    };

    Data data_;
};

// 0x0000000140F65A10
SizeType GenericValue::Size() const
{
#line 1563 "package_cache\\RapidJSON\\1.1.0.3\\include\\rapidjson\\document.h"
    D2_ASSERT(IsArray());
    return data_.a.size;
}
}
