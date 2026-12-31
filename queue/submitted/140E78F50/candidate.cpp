extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_000000014152BCA0)(void* pMemory, int nFlags);
extern Free_000000014152BCA0 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called with the same (pointer, flags) pair as the free hook; the extra flags argument is ignored

class RefObject_000000014152BCA0
{
public:
    virtual void Destroy(int nFlags);
    long volatile nRefCount;        // 0x08
};

// non-original: internal linkage tells the compiler what link-time code generation knew about this global.
static RefObject_000000014152BCA0* g_0000000141D3BC28;   // 0x0000000141D3BC28

struct Index_140E78F50 { int n; Index_140E78F50(int i) : n(i) {} };
static const int nNone = -1;
inline long Decrement(volatile long* p) { return _InterlockedExchangeAdd(p, -1); }
// A counted reference: copying takes a reference, destroying drops it and frees the object on the last one.
struct Ref_140E78F50
{
    RefObject_000000014152BCA0* pObject;

    Ref_140E78F50(RefObject_000000014152BCA0* pFrom) : pObject(pFrom)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->nRefCount);
    }
    Ref_140E78F50(const Ref_140E78F50& tOther) : pObject(tOther.pObject)
    {
        // non-original: this empty loop only steers the compiler, which otherwise joins this test with the one before.
        for (int nOnce = 1; nOnce; --nOnce) {}
        if (pObject)
            _InterlockedIncrement(&pObject->nRefCount);
    }
    ~Ref_140E78F50()
    {
        if (pObject && _InterlockedExchangeAdd(&pObject->nRefCount, -1) == 1)
        {
            pObject->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pObject, 0);
            else
                sub_0000000140771F10(pObject, 0);
        }
    }
};

bool sub_0000000140ECCE00(void* pTarget, unsigned int nIndex, Ref_140E78F50 tRef);   // 0x0000000140ECCE00
// iblis: differs an unsigned index: its 0xFFFFFFFF (no index) is loaded on its own, not shared with the -1 of the count-down

struct Owner_140E78F50
{
    char aUnknown000[0x178];
    char aTarget[8];                        // 0x178
};

// Hands the shared object in g_0000000141D3BC28 to the target at +0x178 and returns its answer.
// 0x0000000140E78F50
bool sub_0000000140E78F50(Owner_140E78F50* pOwner)
{
    void* const pTarget = pOwner->aTarget;
    Ref_140E78F50 tRef(g_0000000141D3BC28);
    return sub_0000000140ECCE00(pTarget, 0xFFFFFFFFu, tRef);
}
