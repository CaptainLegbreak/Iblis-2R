#include "D2Assert.h"
#include <intrin.h>

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};
struct SharedPtr_140097000
{
    void* pObject;                             // 0x00
    RefCount_0000000140847080* pRep;           // 0x08

    SharedPtr_140097000() { pObject = nullptr; pRep = nullptr; }
    ~SharedPtr_140097000()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            RefCount_0000000140847080* pOld = pRep;
            pOld->Destroy();
            if (_InterlockedExchangeAdd(&pOld->nWeaks, -1) == 1)
                pRep->DeleteThis();
        }
    }
};
// The same shared pointer as a function returns it.
struct Channel_1401AC380
{
    void* pObject;                             // 0x00
    RefCount_0000000140847080* pRep;           // 0x08

    ~Channel_1401AC380()
    {
        RefCount_0000000140847080* pOld = pRep;
        if (pOld && _InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
        {
            pOld->Destroy();
            if (_InterlockedExchangeAdd(&pOld->nWeaks, -1) == 1)
                pOld->DeleteThis();
        }
    }
};
SharedPtr_140097000* sub_0000000140097000(SharedPtr_140097000* pThis, SharedPtr_140097000* pOther);   // 0x0000000140097000
Channel_1401AC380 sub_000000014064BFF0(int nFlags);   // 0x000000014064BFF0

#pragma pack(push, 4)
struct Entry_1401ADF30
{
    SharedPtr_140097000 tShared;               // 0x00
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
void sub_00000001401ADEB0(Entry_1401ADF30* pFirst, Entry_1401ADF30* pLast);   // 0x00000001401ADEB0
// iblis: differs the same 0x34-byte entry, under the name its move function gave it
extern Entry_1401ADF30* g_00000001419EBAE0;    // 0x00000001419EBAE0
// iblis: differs the array's element type is known here (0x34 bytes, moved by 0x1401ADF30)
extern unsigned long long g_00000001419EBAE8;  // 0x00000001419EBAE8

struct Vector_1401ADC60;
// Resizes the one array it is used for, new elements as copies of tValue. The link filled in the array's address and
// dropped the first argument.
void sub_00000001401ADA90(Vector_1401ADC60* pUnused, unsigned long long nSize, const Entry_1401ADF30& tValue);   // 0x00000001401ADA90

extern int g_0000000141EF6698;   // 0x0000000141EF6698
extern int g_0000000141EDB0E4;   // 0x0000000141EDB0E4
extern unsigned short g_0000000141E28F54;   // 0x0000000141E28F54
extern unsigned short g_0000000141E28F56;   // 0x0000000141E28F56

void sub_00000001401AC0E0(int nValue, bool bFlag);   // 0x00000001401AC0E0
void sub_00000001401AC2B0();   // 0x00000001401AC2B0

// Client sound: makes the array of links anew, the playing ones first and the others after them, and opens each one's
// channel; if one can't be opened all are closed again.
// 0x00000001401AC380
int sub_00000001401AC380()
{
    if (g_0000000141EF6698 != 5)
        return 0;
    D2_ASSERT(!g_0000000141EDB0E4);

    sub_00000001401ADEB0(g_00000001419EBAE0, g_00000001419EBAE0 + g_00000001419EBAE8);
    g_00000001419EBAE8 = 0;
    // non-original: nullptr stands for the array's address, which this call doesn't pass
    sub_00000001401ADA90(nullptr, (unsigned short)(g_0000000141E28F56 + g_0000000141E28F54), Entry_1401ADF30{});

    for (unsigned long long i = 0; i < g_00000001419EBAE8; ++i)
    {
        Entry_1401ADF30* pEntry = &g_00000001419EBAE0[i];
        pEntry->n10 = 0;
        const int nMode = i >= g_0000000141E28F54 ? 6 : 0;
        pEntry->n10 = nMode;
        sub_0000000140097000(&pEntry->tShared, (SharedPtr_140097000*)&sub_000000014064BFF0(pEntry->n10));
        if (!pEntry->tShared.pObject)
        {
            sub_00000001401AC2B0();
            return 0;
        }
    }
    sub_00000001401AC0E0(0, false);
    g_0000000141EDB0E4 = 1;
    return 1;
}
