// Destructor of an object holding two inline-or-heap arrays (at +0x08 and +0x58) and a shared reference (+0xC0): the
// reference is dropped first (the last one destroys and frees the object), then each array, in reverse member order.
struct Array_00000001407FD010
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
typedef void (*Free_00000001407EC470)(void* pMemory, int nFlags);
extern Free_00000001407EC470 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called through the same two-argument free hook signature as g_141DE7278

struct Shared_140F54090
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;                    // 0x08
};

struct SharedRef_140F54090
{
    Shared_140F54090* pShared;

    ~SharedRef_140F54090()
    {
        Shared_140F54090* p = pShared;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
};

struct Slot_1407EE620;
void sub_00000001407EE620(Slot_1407EE620* pData, int nFirst, int nCount);   // 0x00000001407EE620
void sub_00000001407ECC80(Array_00000001407FD010* pArray);   // 0x00000001407ECC80
// iblis: differs the verified callers 0x1407FD010 and 0x1415BA540 pass the same array type to it

struct OwnedArray_140F54090
{
    Array_00000001407FD010 tArray;

    void* Data()
    {
        return (int)tArray.nHeader < 0 ? tArray.pHeap : (void*)(((unsigned long long)&tArray.pHeap + 7) & ~7ull);
    }

    ~OwnedArray_140F54090()
    {
        if (Data())
        {
            unsigned int nCount = tArray.nHeader & 0x7FFFFFFF;
            sub_00000001407EE620((Slot_1407EE620*)Data(), 0, nCount);
        }
        sub_00000001407ECC80(&tArray);
    }
};

struct Object_140F54090
{
    char unk0x00[0x08];
    OwnedArray_140F54090 tFirst;            // 0x08
    char unk0x18[0x40];
    OwnedArray_140F54090 tSecond;           // 0x58
    char unk0x68[0x58];
    SharedRef_140F54090 tShared;            // 0xC0

    ~Object_140F54090();
};

// 0x0000000140F54090
Object_140F54090::~Object_140F54090()
{
}
