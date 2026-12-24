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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern const char g_000000014169B820[];   // 0x000000014169B820
struct DefaultAllocator
{
    const void* pVtbl;
};
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator_415AEB00* g_pAllocator;   // 0x0000000141E3F510
// iblis: differs the others declare it as IAllocator*, this function needs the members
inline IAllocator_415AEB00* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator_415AEB00*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
inline void* operator new(size_t nSize) { return GetAllocator()->Allocate(nSize, 16); }
struct Map_1412AE720
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    Map_1412AE720() : nBuckets(8) { nCount = 0; ppBuckets = nullptr; fMaxLoad = 1.0f; }
};
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    static void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};
extern const char g_0000000141645AF8[];   // 0x0000000141645AF8
extern const char g_000000014170B530[];   // 0x000000014170B530
extern const char g_000000014170B408[];   // 0x000000014170B408
extern const char g_000000014170B4E0[];   // 0x000000014170B4E0
struct D2Message1414229D0Strc;
void* sub_0000000141393BB0(D2Message1414229D0Strc* pObject);   // 0x0000000141393BB0
struct Object_1413949C0
{
    char a00[0x70];                         // 0x00

    Object_1413949C0();   // 0x00000001413949C0
};
struct Object_141393BB0_1412AE720
{
    char a00[0x88];                         // 0x00

    __forceinline Object_141393BB0_1412AE720() { sub_0000000141393BB0(reinterpret_cast<D2Message1414229D0Strc*>(this)); }
};
struct Array_1412AE720
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    Array_1412AE720() : pData(nullptr), nCount(0), nCapacity(0) {}
};
struct Table_1412AE720
{
    Array_1412AE720 tOrder;                         // 0x00
    Map_1412AE720 tMap;                             // 0x18
};
struct First_1412AE720
{
    const void* pVtbl;                      // 0x00
    Object_141393BB0_1412AE720 tMessage;            // 0x08
    Table_1412AE720 t90;                            // 0x90
    Table_1412AE720 tC8;                            // 0xC8

    First_1412AE720() : pVtbl(g_000000014170B408) {}
};
struct Second_1412AE720
{
    const void* pVtbl;                      // 0x00
    Object_1413949C0 tMessage;              // 0x08
    Table_1412AE720 t78;                            // 0x78
    Table_1412AE720 tB0;                            // 0xB0

    Second_1412AE720() : pVtbl(g_000000014170B4E0) {}
};
struct Pointer_1412AE720
{
    void* p;

    Pointer_1412AE720() : p(nullptr) {}
};
struct Tail_1412AE720
{
    int n0;                                 // 0x00
    short n4;                               // 0x04

    Tail_1412AE720() : n0(0), n4(0) {}
};
struct State_1412AE720   // vtable 0x000000014170B530
{
    virtual void Slot0();   // 0x00000001412AEAD0

    Pointer_1412AE720 t08;                 // 0x08
    String_1400357E0 t10;                   // 0x10
    String_1400357E0 t38;                   // 0x38
    Tail_1412AE720 t60;                     // 0x60
    Table_1412AE720 t68;                            // 0x68
    First_1412AE720 tA0;                            // 0xA0
    Second_1412AE720 t1A0;                          // 0x1A0
};
struct Counts_1412AE720
{
    const void* pVtbl;                      // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C

    Counts_1412AE720() : nUses(1), nWeaks(1) {}
};
struct BlockBase_1412AE720 : Counts_1412AE720
{
    BlockBase_1412AE720() { pVtbl = g_0000000141645AF8; }
};
struct StateBlock_1412AE720 : BlockBase_1412AE720
{
    State_1412AE720 tState;                         // 0x10

    StateBlock_1412AE720() : tState() {}
};
struct Shared_1412AE720
{
    State_1412AE720* pObject;                       // 0x00
    Counts_1412AE720* pRep;                         // 0x08
};

// A new, empty lobby state with its counts in the same block.
// 0x00000001412AE720
Shared_1412AE720 sub_00000001412AE720()
{
    StateBlock_1412AE720* const pBlock = new StateBlock_1412AE720;
    Shared_1412AE720 t;
    t.pObject = &pBlock->tState;
    t.pRep = pBlock;
    return t;
}
