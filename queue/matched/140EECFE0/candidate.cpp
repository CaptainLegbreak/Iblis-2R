extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called with the same (pointer, flags) pair as the free hook; the extra flags argument is ignored

class RefObject_000000014152BA30
{
public:
    virtual void Destroy(int nFlags);
    long volatile nRefCount;        // 0x08
};

inline void ReleaseRef(RefObject_000000014152BA30* pObject)
{
    if (_InterlockedExchangeAdd(&pObject->nRefCount, -1) == 1)
    {
        pObject->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pObject, 0);
        else
            sub_0000000140771F10(pObject, 0);
    }
}

extern const char g_00000001416C40F8[];   // 0x00000001416C40F8
extern const char g_0000000141668FC0[];   // 0x0000000141668FC0
struct RefArray_140778900;
void sub_0000000140778900(RefArray_140778900* pArray);   // 0x0000000140778900
void sub_000000014077BBD0(void* pMember);   // 0x000000014077BBD0

struct Object_0000000140EECFE0
{
    const void* pVtbl;                          // 0x00
    char unk0x08[0x18 - 0x08];
    char tBase18[0x50 - 0x18];                  // 0x18
    RefObject_000000014152BA30* pRef;           // 0x50
    char unk0x58[0x60 - 0x58];
    char tMember60[0x08];                       // 0x60
};

// Destructor body: destroys the member at 0x60, drops the reference at 0x50, then the base part's member at 0x18.
// 0x0000000140EECFE0
void sub_0000000140EECFE0(Object_0000000140EECFE0* pObject)
{
    pObject->pVtbl = g_00000001416C40F8;
    sub_0000000140778900((RefArray_140778900*)pObject->tMember60);
    if (RefObject_000000014152BA30* pRef = pObject->pRef)
        ReleaseRef(pRef);
    pObject->pVtbl = g_0000000141668FC0;
    sub_000000014077BBD0(pObject->tBase18);
}
