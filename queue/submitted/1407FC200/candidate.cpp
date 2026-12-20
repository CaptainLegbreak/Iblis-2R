extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void*,int);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void** ppBlock);   // 0x00000001407E3030

static inline void FreeBlock(void* p)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(p, 0);
    else
        reinterpret_cast<Free_0000000140614050>(sub_00000001407E3030)(p, 0);
}

struct RefCounted_1407FC200
{
    virtual void Slot0();
    virtual void Destroy();

    long volatile nRefs;                    // 0x08
};

struct Entry_1407FC200
{
    RefCounted_1407FC200* pObject;          // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
};

struct Array_1407FC200
{
    Entry_1407FC200* pEntries;              // 0x00
    unsigned int nCount;                    // 0x08
};

// Releases each entry's object, then frees the entry array.
// 0x00000001407FC200
void sub_00000001407FC200(Array_1407FC200* self)
{
    if (self->pEntries)
    {
        unsigned int n = self->nCount;
        Entry_1407FC200* end = self->pEntries + n;
        for (int i = -(int)n; i < 0; ++i)
        {
            RefCounted_1407FC200* pObject = end[i].pObject;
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
