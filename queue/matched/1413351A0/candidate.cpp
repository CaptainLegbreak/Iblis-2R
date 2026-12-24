// iblis: std:c++17
#include <string.h>
#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
struct DefaultAllocator
{
    const void* pVtbl;
};
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator_415AEB00* g_pAllocator;   // 0x0000000141F2E780
// iblis: differs the others declare it as IAllocator*, this function needs the members
inline IAllocator_415AEB00* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator_415AEB00*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
inline void* operator new(size_t nSize) { return GetAllocator()->Allocate(nSize, 16); }
struct Map_1413351A0
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    Map_1413351A0() : nBuckets(8) { nCount = 0; ppBuckets = nullptr; fMaxLoad = 1.0f; }
};
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_140035890() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    String_140035890(const String_140035890& t) { sub_000000014005CDA0(this, t.pData, t.nSize); }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
    static void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    String_140035890& append(const char* pText, unsigned long long nLength);   // 0x000000014005F130
    void reserve(unsigned long long nRequired);   // 0x000000014005CEC0
};
extern const char g_00000001417320F0[];   // 0x00000001417320F0
extern const char g_00000001417F8B08[];   // 0x00000001417F8B08
extern const char g_00000001417F89B8[];   // 0x00000001417F89B8
extern const char g_00000001417F8A10[];   // 0x00000001417F8A10
struct D2Message1414229D0Strc;
void* sub_00000001414229D0(D2Message1414229D0Strc* pObject);   // 0x00000001414229D0
struct Object_1414237E0
{
    char a00[0x70];                         // 0x00

    Object_1414237E0();   // 0x00000001414237E0
};
struct Object_1414229D0_1413351A0
{
    char a00[0x88];                         // 0x00

    __forceinline Object_1414229D0_1413351A0() { sub_00000001414229D0(reinterpret_cast<D2Message1414229D0Strc*>(this)); }
};
struct Array_1413351A0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    Array_1413351A0() : pData(nullptr), nCount(0), nCapacity(0) {}
};
struct Table_1413351A0
{
    Array_1413351A0 tOrder;                         // 0x00
    Map_1413351A0 tMap;                             // 0x18
};
struct First_1413351A0
{
    const void* pVtbl;                      // 0x00
    Object_1414229D0_1413351A0 tMessage;            // 0x08
    Table_1413351A0 t90;                            // 0x90
    Table_1413351A0 tC8;                            // 0xC8

    First_1413351A0() : pVtbl(g_00000001417F89B8) {}
};
struct Second_1413351A0
{
    const void* pVtbl;                      // 0x00
    Object_1414237E0 tMessage;              // 0x08
    Table_1413351A0 t78;                            // 0x78
    Table_1413351A0 tB0;                            // 0xB0

    Second_1413351A0() : pVtbl(g_00000001417F8A10) {}
};
struct Pointer_1413351A0
{
    void* p;

    Pointer_1413351A0() : p(nullptr) {}
};
struct Tail_1413351A0
{
    int n0;                                 // 0x00
    short n4;                               // 0x04

    Tail_1413351A0() : n0(0), n4(0) {}
};
struct State_1413351A0   // vtable 0x00000001417F8B08
{
    virtual void Slot0();   // 0x0000000141335550

    Pointer_1413351A0 t08;                 // 0x08
    String_140035890 t10;                   // 0x10
    String_140035890 t38;                   // 0x38
    Tail_1413351A0 t60;                     // 0x60
    Table_1413351A0 t68;                            // 0x68
    First_1413351A0 tA0;                            // 0xA0
    Second_1413351A0 t1A0;                          // 0x1A0
};
struct Counts_1413351A0
{
    const void* pVtbl;                      // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C

    Counts_1413351A0() : nUses(1), nWeaks(1) {}
};
struct BlockBase_1413351A0 : Counts_1413351A0
{
    BlockBase_1413351A0() { pVtbl = g_00000001417320F0; }
};
struct StateBlock_1413351A0 : BlockBase_1413351A0
{
    State_1413351A0 tState;                         // 0x10

    StateBlock_1413351A0() : tState() {}
};
struct Shared_1413351A0
{
    State_1413351A0* pObject;                       // 0x00
    Counts_1413351A0* pRep;                         // 0x08
};

// A new, empty lobby state with its counts in the same block.
// 0x00000001413351A0
Shared_1413351A0 sub_00000001413351A0()
{
    StateBlock_1413351A0* const pBlock = new StateBlock_1413351A0;
    Shared_1413351A0 t;
    t.pObject = &pBlock->tState;
    t.pRep = pBlock;
    return t;
}
