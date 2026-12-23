#include <new>
#include <string.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
inline void* operator new(size_t nSize) { return GetAllocator()->Allocate(nSize, 16); }

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_140035890() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    String_140035890(const char* pText) { sub_000000014005CDA0(this, pText, *pText ? strlen(pText) : 0); }
    String_140035890(const String_140035890& t) { sub_000000014005CDA0(this, t.pData, t.nSize); }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
    String_140035890& operator=(const char* pText) { return assign(pText, *pText ? strlen(pText) : 0); }
};
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct Table_141391E20
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    Table_141391E20() { nBuckets = 8; nCount = 0; ppBuckets = nullptr; fMaxLoad = 1.0f; }
};
struct State_141391E20
{
    int nId;                                // 0x00
    String_140035890 tName;                 // 0x08
    Table_141391E20 tFirst;                // 0x30
    bool b50;                               // 0x50
    bool b51;                               // 0x51
    Table_141391E20 tSecond;               // 0x58

    State_141391E20() : nId(0), b50(false), b51(false) {}
};
struct Service_141391E20
{
    State_141391E20 tState;                // 0x00
    String_140035890 tName;                 // 0x78
    String_140035890 tText;                 // 0xA0
    void* pOwner;                           // 0xC8
    struct Ptr { void* p; void* pRep; Ptr() : p(nullptr), pRep(nullptr) {} } aD0[3]; // 0xD0

    Service_141391E20(void* p, const String_140035890& t) : tName(t), pOwner(p) { tState.tName.assign(tName.pData, tName.nSize); }
};
struct RefBase_141391E20
{
    virtual void Destroy();   // 0x00000001400784A0

    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    RefBase_141391E20() : nUses(1), nWeaks(1) {}
};
struct Block_141391E20 : RefBase_141391E20
{
    Service_141391E20 tObject;             // 0x10

    Block_141391E20(void* p, const char* const& szName) : tObject(p, String_140035890(szName)) {}
    void Destroy() override;   // 0x00000001400784A0
};
struct Shared_141391E20
{
    Service_141391E20* pObject;            // 0x00
    RefBase_141391E20* pRep;               // 0x08

    Shared_141391E20(Service_141391E20* p, RefBase_141391E20* pR) { pObject = p; pRep = pR; }
};

// make_shared of the service with its owner and name.
// 0x0000000141391E20
Shared_141391E20 sub_0000000141391E20(void* pOwner, const char* const& szName)
{
    Block_141391E20* pBlock = new Block_141391E20(pOwner, szName);
    return Shared_141391E20(&pBlock->tObject, pBlock);
}
