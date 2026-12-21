// Move constructor of an object of optional fields (each value moved only when present: two inline-buffer
// strings, a qword, two bytes, a word and an int) plus a qword and a nested object that has its own move
// constructor (sub_0000000140C0FBC0).
#include <new>

struct String_1404D4C60
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x3D];                         // 0x18

    String_1404D4C60(String_1404D4C60&& other);   // 0x00000001404D4C60
};

struct String_1407B9370
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x32];                         // 0x18

    String_1407B9370(String_1407B9370&& other);   // 0x00000001407B9370
};

struct Object_140C0FBC0
{
    char aData[0xCB0];

    Object_140C0FBC0(Object_140C0FBC0&& tOther);   // 0x0000000140C0FBC0
};

template <typename T> struct Optional_140C0FAB0
{
    union
    {
        T tValue;
    };
    bool bHasValue;

    Optional_140C0FAB0(Optional_140C0FAB0&& tOther) : bHasValue(tOther.bHasValue)
    {
        if (bHasValue)
            new (&tValue) T(static_cast<T&&>(tOther.tValue));
    }
    ~Optional_140C0FAB0() {}
};

struct Object_140C0FAB0
{
    unsigned long long n00;                                 // 0x00
    unsigned char n08;                                      // 0x08
    Optional_140C0FAB0<String_1404D4C60> tString10;         // 0x10
    Optional_140C0FAB0<unsigned long long> t70;             // 0x70
    Optional_140C0FAB0<unsigned char> t80;                  // 0x80
    Optional_140C0FAB0<unsigned short> t82;                 // 0x82
    Optional_140C0FAB0<String_1407B9370> tString88;         // 0x88
    Optional_140C0FAB0<int> tE0;                            // 0xE0
    Optional_140C0FAB0<unsigned char> tE8;                  // 0xE8
    unsigned long long nF0;                                 // 0xF0
    Object_140C0FBC0 tF8;                                   // 0xF8

    Object_140C0FAB0(Object_140C0FAB0&& tOther);
};

// 0x0000000140C0FAB0
Object_140C0FAB0::Object_140C0FAB0(Object_140C0FAB0&& tOther) = default;
