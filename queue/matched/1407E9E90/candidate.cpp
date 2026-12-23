extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called through the same two-argument free hook signature as g_141DE7278

struct Shared_1407EA830
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;                    // 0x08
};

struct Slot_1407EA830
{
    char unk0x00[8];
    Shared_1407EA830* pShared;              // 0x08
};

inline void Release_1407EA830(Shared_1407EA830* pShared)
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

void sub_00000001407EA830(Slot_1407EA830* pSlots, void* pUnused, int nCount);   // 0x00000001407EA830

struct Shared_0000000140614050;
void sub_0000000140614050(Shared_0000000140614050** ppShared);   // 0x0000000140614050

// A shared reference released by 0x140614050.
struct Ref_1407E9E90
{
    Shared_0000000140614050* pShared;
    ~Ref_1407E9E90() { sub_0000000140614050(&pShared); }
};

struct SharedRef_1407E9E90
{
    Shared_1407EA830* pShared;
    ~SharedRef_1407E9E90() { Release_1407EA830(pShared); }
};

// An array of slots owned through the free hook.
struct SlotArray_1407E9E90
{
    Slot_1407EA830* pData;
    int nCount;

    ~SlotArray_1407E9E90()
    {
        if (pData)
        {
            sub_00000001407EA830(pData, nullptr, nCount);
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

struct Object_1407E9E90
{
    char unk0x00[0x68];
    Ref_1407E9E90 aRefs[2];                 // 0x68
    SharedRef_1407E9E90 tShared;            // 0x78
    SlotArray_1407E9E90 tSlots;             // 0x80

    ~Object_1407E9E90();
};

// Destructor: frees the slot array, then releases the shared object and the two references.
// 0x00000001407E9E90
Object_1407E9E90::~Object_1407E9E90()
{
}
