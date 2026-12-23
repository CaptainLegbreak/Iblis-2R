extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_00000001407E7BC0)(void* pMemory, int nFlags);
extern Free_00000001407E7BC0 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called with the same (pointer, flags) pair as the free hook; the extra flags argument is ignored

class RefObject_00000001415BA1D0
{
public:
    virtual void Destroy(int nFlags);
    long volatile nRefCount;        // 0x08
};

inline void ReleaseRef(RefObject_00000001415BA1D0* pObject)
{
    if (_InterlockedExchangeAdd(&pObject->nRefCount, -1) == 1)
    {
        pObject->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pObject, 0);
        else
            sub_00000001407E3030(pObject, 0);
    }
}

extern const char g_00000001417B16F8[];   // 0x00000001417B16F8
extern const char g_00000001417560E8[];   // 0x00000001417560E8
struct RefArray_1407E9A20;
void sub_00000001407E9A20(RefArray_1407E9A20* pArray);   // 0x00000001407E9A20
void sub_00000001407ECCF0(void* pMember);   // 0x00000001407ECCF0

struct Object_0000000140F71310
{
    const void* pVtbl;                          // 0x00
    char unk0x08[0x18 - 0x08];
    char tBase18[0x50 - 0x18];                  // 0x18
    RefObject_00000001415BA1D0* pRef;           // 0x50
    char unk0x58[0x60 - 0x58];
    char tMember60[0x08];                       // 0x60
};

// Destructor body: destroys the member at 0x60, drops the reference at 0x50, then the base part's member at 0x18.
// 0x0000000140F71310
void sub_0000000140F71310(Object_0000000140F71310* pObject)
{
    pObject->pVtbl = g_00000001417B16F8;
    sub_00000001407E9A20((RefArray_1407E9A20*)pObject->tMember60);
    if (RefObject_00000001415BA1D0* pRef = pObject->pRef)
        ReleaseRef(pRef);
    pObject->pVtbl = g_00000001417560E8;
    sub_00000001407ECCF0(pObject->tBase18);
}
