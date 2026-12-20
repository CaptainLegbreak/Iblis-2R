// Destroys the entries from nFirst up to nEnd: empties each entry's small-buffer array and drops its object
// reference, destroying and freeing the object when the count reaches zero.
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001407F08C0)(void* pMemory, int nFlags);
extern Free_00000001407F08C0 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct SmallArray_00000001407F08C0
{
    unsigned int nBits;   // bits 0-30: size, bit 31: storage is on the heap
    union
    {
        struct
        {
            void* pHeap;               // 0x08
            int nHeapCapacity;         // 0x10
        };
        int aInline[1];                // 0x08
    };
};
void sub_00000001407F08C0(SmallArray_00000001407F08C0* pArray);   // 0x00000001407F08C0

struct Counted_1410E36A0
{
    virtual ~Counted_1410E36A0();
    long volatile nRefs;            // 0x08
};

struct Entry_1410E36A0
{
    Counted_1410E36A0* pObject;                 // 0x00
    SmallArray_00000001407F08C0 tArray;         // 0x08
    unsigned char aRest[0x58 - 0x20];
};

struct Owner_1410E36A0
{
    unsigned char pad00[0x30];
    Entry_1410E36A0 aEntries[1];                // 0x30
};

// 0x00000001410E36A0
void sub_00000001410E36A0(Owner_1410E36A0* pOwner, int nFirst, int nEnd)
{
    Entry_1410E36A0* pEnd = pOwner->aEntries + (unsigned int)nEnd;
    for (long long i = nFirst - nEnd; i < 0; i++)
    {
        Entry_1410E36A0* pEntry = &pEnd[i];
        sub_00000001407F08C0(&pEntry->tArray);
        Counted_1410E36A0* pObject = pEntry->pObject;
        if (pObject && _InterlockedExchangeAdd(&pObject->nRefs, -1) == 1)
        {
            pObject->~Counted_1410E36A0();
            if (g_0000000141DE7278)
                g_0000000141DE7278(pObject, 0);
            else
                sub_00000001407E3030(pObject, 0);
        }
    }
}
