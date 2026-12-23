extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called through the same two-argument free hook signature as g_141DE7278

struct Shared_1407E38B0
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;                    // 0x08
};

struct Slot_1407E38B0
{
    Shared_1407E38B0* pShared;              // 0x00
    char unk0x08[0x10];
};

inline void Release_1407E38B0(Shared_1407E38B0* pShared)
{
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
}

void sub_00000001407E38B0(Slot_1407E38B0* pSlots, void* pUnused, int nCount);   // 0x00000001407E38B0

// An array of slots owned through the free hook.
struct SlotArray_1407E31D0
{
    Slot_1407E38B0* pData;
    int nCount;

    ~SlotArray_1407E31D0()
    {
        if (pData)
        {
            sub_00000001407E38B0(pData, nullptr, nCount);
            if (pData)
            {
                if (g_0000000141DE7278)
                    g_0000000141DE7278(pData, 0);
                else
                    sub_00000001407E3030(pData, 0);
                pData = nullptr;
            }
        }
    }
};

struct SharedRef_1407E31D0
{
    Shared_1407E38B0* pShared;
    ~SharedRef_1407E31D0() { Release_1407E38B0(pShared); }
};

struct Object_1407E31D0
{
    SharedRef_1407E31D0 tShared;            // 0x00
    char unk0x08[0x10];
    SlotArray_1407E31D0 tFirst;             // 0x18
    SlotArray_1407E31D0 tSecond;            // 0x28

    ~Object_1407E31D0();
};

// Destructor: releases both slot arrays and the shared object.
// 0x00000001407E31D0
Object_1407E31D0::~Object_1407E31D0()
{
}
