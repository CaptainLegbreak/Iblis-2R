#include "D2Assert.h"
#include <intrin.h>

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};
struct SharedPtr_1400869B0
{
    void* pObject;                             // 0x00
    RefCount_00000001407D5F40* pRep;           // 0x08

    SharedPtr_1400869B0() { pObject = nullptr; pRep = nullptr; }
    ~SharedPtr_1400869B0()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            RefCount_00000001407D5F40* pOld = pRep;
            pOld->Destroy();
            if (_InterlockedExchangeAdd(&pOld->nWeaks, -1) == 1)
                pRep->DeleteThis();
        }
    }
};
// The same shared pointer as a function returns it.
struct Channel_14016EA30
{
    void* pObject;                             // 0x00
    RefCount_00000001407D5F40* pRep;           // 0x08

    ~Channel_14016EA30()
    {
        RefCount_00000001407D5F40* pOld = pRep;
        if (pOld && _InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
        {
            pOld->Destroy();
            if (_InterlockedExchangeAdd(&pOld->nWeaks, -1) == 1)
                pOld->DeleteThis();
        }
    }
};
SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0
Channel_14016EA30 sub_00000001405DC6D0(int nFlags);   // 0x00000001405DC6D0

#pragma pack(push, 4)
struct Entry_1401705E0
{
    SharedPtr_1400869B0 tShared;               // 0x00
    int n10;                                   // 0x10
    void* p14;                                 // 0x14
    struct { float x, y; } t1C;                // 0x1C
    int n24;                                   // 0x24
    int n28;                                   // 0x28
    int n2C;                                   // 0x2C
    int n30;                                   // 0x30
    
};
#pragma pack(pop)

// Destroys a range of entries, dropping each one's shared reference.
void sub_0000000140170560(Entry_1401705E0* pFirst, Entry_1401705E0* pLast);   // 0x0000000140170560
// iblis: differs the same 0x34-byte entry, under the name its move function gave it
extern Entry_1401705E0* g_00000001418FCA70;    // 0x00000001418FCA70
// iblis: differs the array's element type is known here (0x34 bytes, moved by 0x1401705E0)
extern unsigned long long g_00000001418FCA78;  // 0x00000001418FCA78

struct Vector_140170310;
// Resizes the one array it is used for, new elements as copies of tValue. The link filled in the array's address and
// dropped the first argument.
void sub_0000000140170140(Vector_140170310* pUnused, unsigned long long nSize, const Entry_1401705E0& tValue);   // 0x0000000140170140

extern int g_0000000141E073D8;   // 0x0000000141E073D8
extern int g_0000000141DEBE7C;   // 0x0000000141DEBE7C
extern unsigned short g_0000000141D39CD4;   // 0x0000000141D39CD4
extern unsigned short g_0000000141D39CD6;   // 0x0000000141D39CD6

void sub_000000014016E790(int nValue, bool bFlag);   // 0x000000014016E790
void sub_000000014016E960();   // 0x000000014016E960

// Client sound: makes the array of links anew, the playing ones first and the others after them, and opens each one's
// channel; if one can't be opened all are closed again.
// 0x000000014016EA30
int sub_000000014016EA30()
{
    if (g_0000000141E073D8 != 5)
        return 0;
    D2_ASSERT(!g_0000000141DEBE7C);

    sub_0000000140170560(g_00000001418FCA70, g_00000001418FCA70 + g_00000001418FCA78);
    g_00000001418FCA78 = 0;
    // non-original: nullptr stands for the array's address, which this call doesn't pass
    sub_0000000140170140(nullptr, (unsigned short)(g_0000000141D39CD6 + g_0000000141D39CD4), Entry_1401705E0{});

    for (unsigned long long i = 0; i < g_00000001418FCA78; ++i)
    {
        Entry_1401705E0* pEntry = &g_00000001418FCA70[i];
        pEntry->n10 = 0;
        const int nMode = i >= g_0000000141D39CD4 ? 6 : 0;
        pEntry->n10 = nMode;
        sub_00000001400869B0(&pEntry->tShared, (SharedPtr_1400869B0*)&sub_00000001405DC6D0(pEntry->n10));
        if (!pEntry->tShared.pObject)
        {
            sub_000000014016E960();
            return 0;
        }
    }
    sub_000000014016E790(0, false);
    g_0000000141DEBE7C = 1;
    return 1;
}
