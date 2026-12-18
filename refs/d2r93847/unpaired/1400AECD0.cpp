// rapidjson 1.1's GenericValue::Begin (document.h line 1597): asserts IsArray and returns the elements pointer
// with the 48-bit pointer optimisation (RAPIDJSON_GETPOINTER masks the top 16 bits, where the flags live).
// Written as the placeholder function on the value; the member is out of line in the image.
#include "D2Assert.h"

namespace rapidjson
{
enum
{
    kArrayFlag = 4,
};

class GenericValue
{
public:
    bool IsArray() const
    {
        return data_.f.flags == kArrayFlag;
    }

    GenericValue* GetElementsPointer() const
    {
        return reinterpret_cast<GenericValue*>(reinterpret_cast<unsigned long long>(data_.a.elements) & 0x0000FFFFFFFFFFFF);
    }

    GenericValue* Begin()
    {
#line 1597 "package_cache\\RapidJSON\\1.1.0.3\\include\\rapidjson\\document.h"
        D2_ASSERT(IsArray());
        return GetElementsPointer();
    }

private:
    struct Flag
    {
        char payload[14];
        unsigned short flags;
    };

    struct ArrayData
    {
        unsigned int size;
        unsigned int capacity;
        GenericValue* elements;
    };

    union Data
    {
        ArrayData a;
        Flag f;
    };

    Data data_;
};
}

// 0x00000001400AECD0
rapidjson::GenericValue* sub_00000001400AECD0(rapidjson::GenericValue* pValue)
{
    return pValue->Begin();
}
