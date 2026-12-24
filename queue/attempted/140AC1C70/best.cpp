#include <new>
// Appends a default entry (named "default", everything else empty or zero) to the owner's entry array, growing it
// first when full. Always true.

extern const char g_0000000141568C30[];   // 0x0000000141568C30

struct IAllocator_140AC2290
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Element_140AC1C70
{
    const char* pName;                      // 0x00
    const char* pKind;                      // 0x08
    bool b10;                               // 0x10
    char aText[0x57];                       // 0x11
    const char* pText68;                    // 0x68
    unsigned long long n70;                 // 0x70
    unsigned long long n78;                 // 0x78
    unsigned long long n80;                 // 0x80
    unsigned long long n88;                 // 0x88
    const char* pText90;                    // 0x90
    const char* pText98;                    // 0x98
    const char* pTextA0;                    // 0xA0
    const char* pTextA8;                    // 0xA8

    Element_140AC1C70()
        : pName(g_0000000141568C30), pKind("default"), b10(), aText(),
          pText68(g_0000000141568C30), n70(), n78(), n80(), n88(), pText90(g_0000000141568C30),
          pText98(g_0000000141568C30), pTextA0(g_0000000141568C30), pTextA8(g_0000000141568C30)
    {
    }
};


struct Array_140AC1C70
{
    IAllocator_140AC2290* pAllocator;       // 0x00
    Element_140AC1C70* pData;               // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14

    bool AddDefault();
};

void sub_0000000140AC2290(Array_140AC1C70* pArray, unsigned int nMinCapacity);   // 0x0000000140AC2290
// iblis: differs the grow function is verified on an array of opaque 0xB0-byte elements; this is that array typed

// Appends a default-constructed entry, growing the storage first when it is full.
inline bool Array_140AC1C70::AddDefault()
{
    if (nSize == nCapacity)
        sub_0000000140AC2290(this, nSize + 1);
    new (&pData[nSize]) Element_140AC1C70();
    nSize++;
    return true;
}

struct Owner_140AC1C70
{
    char _unk0x00[0x60];
    Array_140AC1C70 tEntries;               // 0x60

    bool AddDefault();
};

// 0x0000000140AC1C70
bool Owner_140AC1C70::AddDefault()
{
    return tEntries.AddDefault();
}
