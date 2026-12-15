extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_00000001415BA440)(void* pMemory, int nFlags);
extern Free_00000001415BA440 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called with the same (pointer, flags) pair as the free hook; the extra flags argument is ignored

class RefObject_00000001415BA440
{
public:
    virtual void Destroy(int nFlags);
    long volatile nRefCount;        // 0x08
};

extern RefObject_00000001415BA440* g_0000000141E2AED8;   // 0x0000000141E2AED8

// A counted reference: copying takes a reference, destroying drops it and frees the object on the last one.
struct Ref_140EFD320
{
    RefObject_00000001415BA440* pObject;

    Ref_140EFD320(RefObject_00000001415BA440* pFrom) : pObject(pFrom)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->nRefCount);
    }
    Ref_140EFD320(const Ref_140EFD320& tOther) : pObject(tOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->nRefCount);
    }
    ~Ref_140EFD320()
    {
        if (pObject && _InterlockedExchangeAdd(&pObject->nRefCount, -1) == 1)
        {
            pObject->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pObject, 0);
            else
                sub_00000001407E3030(pObject, 0);
        }
    }
};

bool sub_0000000140F51130(void* pTarget, int nIndex, Ref_140EFD320 tRef);   // 0x0000000140F51130

struct Owner_140EFD320
{
    char aUnknown000[0x178];
    char aTarget[8];                        // 0x178
};

// Hands the shared object in g_0000000141E2AED8 to the target at +0x178 and returns its answer.
// 0x0000000140EFD320
bool sub_0000000140EFD320(Owner_140EFD320* pOwner)
{
    Ref_140EFD320 tRef(g_0000000141E2AED8);
    return sub_0000000140F51130(pOwner->aTarget, 0, tRef);
}
