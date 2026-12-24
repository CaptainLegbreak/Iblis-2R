extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void*,int);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void** ppBlock);   // 0x0000000140771F10

static inline void FreeBlock(void* p)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(p, 0);
    else
        reinterpret_cast<Free_00000001405A5060>(sub_0000000140771F10)(p, 0);
}

struct RefCounted_1407794D0
{
    virtual void Slot0();
    virtual void Destroy();

    long volatile nRefs;                    // 0x08
};

struct Entry_1407794D0
{
    void* p00;                              // 0x00
    RefCounted_1407794D0* pObject;          // 0x08
};

struct Array_1407794D0
{
    Entry_1407794D0* pEntries;              // 0x00
    unsigned int nCount;                    // 0x08
};

// Releases each entry's object, then frees the entry array.
// 0x00000001407794D0
void sub_00000001407794D0(Array_1407794D0* self)
{
    if (self->pEntries)
    {
        unsigned int n = self->nCount;
        Entry_1407794D0* end = self->pEntries + n;
        for (int i = -(int)n; i < 0; ++i)
        {
            RefCounted_1407794D0* pObject = end[i].pObject;
            if (pObject)
            {
                if (_InterlockedExchangeAdd(&pObject->nRefs, -1) == 1)
                    pObject->Destroy();
            }
        }
    }
    if (self->pEntries)
    {
        FreeBlock(self->pEntries);
        self->pEntries = nullptr;
    }
}
