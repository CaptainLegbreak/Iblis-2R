extern "C" long _InterlockedIncrement(long volatile* pAddend);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedIncrement)
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

// A counted reference: copying takes a reference, destroying drops it and frees the object on the last one.
struct SharedRef_140939EB0
{
    Shared_0000000140614050* pShared;
    SharedRef_140939EB0(const SharedRef_140939EB0& other) : pShared(other.pShared)
    {
        if (pShared)
            _InterlockedIncrement(&pShared->nRefs);
    }
    ~SharedRef_140939EB0()
    {
        Shared_0000000140614050** ppSharedLocal = &pShared;
    Shared_0000000140614050**& ppShared = ppSharedLocal;
        Shared_0000000140614050* p = *ppShared;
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

struct Object_140939EB0
{
    char _unk0x000[0x538];
    SharedRef_140939EB0 tRef;   // 0x538
};

// 0x0000000140939EB0
bool sub_0000000140939EB0(Object_140939EB0* pThis)
{
    SharedRef_140939EB0 tCopy = pThis->tRef;
    return true;
}
