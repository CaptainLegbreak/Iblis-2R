// Destructor of an object holding two inline-or-heap arrays (at +0x08 and +0x58) and a shared reference (+0xC0): the
// reference is dropped first (the last one destroys and frees the object), then each array, in reverse member order.
struct Array_000000014078BEF0
{
    unsigned int nHeader;   // count, top bit set when the elements are on the heap
    void* pHeap;   // 0x08

    void* Data()
    {
        return (int)nHeader < 0 ? pHeap : (void*)(((unsigned long long)this + 0xF) & ~7ull);
    }
};

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called through the same two-argument free hook signature as g_141CF8068

struct Shared_140ECFD60
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;                    // 0x08
};

struct SharedRef_140ECFD60
{
    Shared_140ECFD60* pShared;

    ~SharedRef_140ECFD60()
    {
        Shared_140ECFD60* p = pShared;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
};

struct Slot_14077D500;
void sub_000000014077D500(Slot_14077D500* pData, int nFirst, int nCount);   // 0x000000014077D500
void sub_000000014077BB60(Array_000000014078BEF0* pArray);   // 0x000000014077BB60
// iblis: differs the verified callers 0x14078BEF0 and 0x14152BDA0 pass the same array type to it

struct OwnedArray_140ECFD60
{
    Array_000000014078BEF0 tArray;

    void* Data()
    {
        return (int)tArray.nHeader < 0 ? tArray.pHeap : (void*)(((unsigned long long)&tArray.pHeap + 7) & ~7ull);
    }

    ~OwnedArray_140ECFD60()
    {
        if (Data())
        {
            unsigned int nCount = tArray.nHeader & 0x7FFFFFFF;
            sub_000000014077D500((Slot_14077D500*)Data(), 0, nCount);
        }
        sub_000000014077BB60(&tArray);
    }
};

struct Object_140ECFD60
{
    char unk0x00[0x08];
    OwnedArray_140ECFD60 tFirst;            // 0x08
    char unk0x18[0x40];
    OwnedArray_140ECFD60 tSecond;           // 0x58
    char unk0x68[0x58];
    SharedRef_140ECFD60 tShared;            // 0xC0

    ~Object_140ECFD60();
};

// 0x0000000140ECFD60
Object_140ECFD60::~Object_140ECFD60()
{
}
