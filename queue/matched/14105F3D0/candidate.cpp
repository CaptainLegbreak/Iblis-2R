// Destroys the entries from nFirst up to nEnd: empties each entry's small-buffer array and drops its object
// reference, destroying and freeing the object when the count reaches zero.
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct SmallArray_000000014077F7A0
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
void sub_000000014077F7A0(SmallArray_000000014077F7A0* pArray);   // 0x000000014077F7A0

struct Counted_14105F3D0
{
    virtual ~Counted_14105F3D0();
    long volatile nRefs;            // 0x08
};

struct Entry_14105F3D0
{
    Counted_14105F3D0* pObject;                 // 0x00
    SmallArray_000000014077F7A0 tArray;         // 0x08
    unsigned char aRest[0x58 - 0x20];
};

struct Owner_14105F3D0
{
    unsigned char pad00[0x30];
    Entry_14105F3D0 aEntries[1];                // 0x30
};

// 0x000000014105F3D0
void sub_000000014105F3D0(Owner_14105F3D0* pOwner, int nFirst, int nEnd)
{
    Entry_14105F3D0* pEnd = pOwner->aEntries + (unsigned int)nEnd;
    for (long long i = nFirst - nEnd; i < 0; i++)
    {
        Entry_14105F3D0* pEntry = &pEnd[i];
        sub_000000014077F7A0(&pEntry->tArray);
        Counted_14105F3D0* pObject = pEntry->pObject;
        if (pObject && _InterlockedExchangeAdd(&pObject->nRefs, -1) == 1)
        {
            pObject->~Counted_14105F3D0();
            if (g_0000000141CF8068)
                g_0000000141CF8068(pObject, 0);
            else
                sub_0000000140771F10(pObject, 0);
        }
    }
}
