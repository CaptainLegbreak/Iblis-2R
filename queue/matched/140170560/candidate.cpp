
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

#pragma pack(push, 4)
struct Entry_140170560
{
    void* pObject;                         // 0x00
    RefCount_00000001407D5F40* pRefCount;  // 0x08
    int n10;                               // 0x10
    void* p14;                             // 0x14
    double f1C;                            // 0x1C
    int n24;                               // 0x24
    int n28;                               // 0x28
    int n2C;                               // 0x2C
    int n30;                               // 0x30

    ~Entry_140170560()
    {
        RefCount_00000001407D5F40* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            if (_InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
                pCount->DeleteThis();
        }
    }
};
#pragma pack(pop)

// Destroys a range of entries, dropping each one's shared reference.
// 0x0000000140170560
void sub_0000000140170560(Entry_140170560* pFirst, Entry_140170560* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Entry_140170560();
}
