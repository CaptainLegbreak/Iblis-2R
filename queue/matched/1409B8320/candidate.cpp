
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called with the same (pointer, flags) pair as the free hook; the extra flags argument is ignored

class RefObject_1409B8320
{
public:
    virtual void Destroy(int nFlags);
    long volatile nRefCount;        // 0x08
};

struct RefPtr_1409B8320
{
    RefObject_1409B8320* pObject;

    ~RefPtr_1409B8320()
    {
        RefObject_1409B8320* pRef = pObject;
        if (pRef && _InterlockedExchangeAdd(&pRef->nRefCount, -1) == 1)
        {
            pRef->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pRef, 0);
            else
                sub_00000001407E3030(pRef, 0);
        }
    }
};

struct Instance_1415BB0D0;
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30
void sub_00000001408D62C0(void* pList, void* pValue);   // 0x00000001408D62C0

struct Object_1409B7350;
void sub_00000001409B3810(Object_1409B7350* pObject);   // 0x00000001409B3810

extern const void* const g_0000000141761550[];   // 0x0000000141761550

struct Object_1409B8320
{
    const void* const* pVtable;   // 0x00
    unsigned char pad0x8[0x120];
    RefPtr_1409B8320 tRef128;   // 0x128
    RefPtr_1409B8320 tRef130;   // 0x130
    RefPtr_1409B8320 tRef138;   // 0x138
    RefPtr_1409B8320 tRef140;   // 0x140
    unsigned char pad0x148[0x20];
    void* pListed;              // 0x168
};

// Destructor: takes the object off the renderer's list, releases its four references, then destroys the base.
// 0x00000001409B8320
void sub_00000001409B8320(Object_1409B8320* pThis)
{
    pThis->pVtable = g_0000000141761550;
    sub_00000001408D62C0((char*)sub_000000014085BA30() + 0x25F78, pThis->pListed);
    pThis->tRef140.~RefPtr_1409B8320();
    pThis->tRef138.~RefPtr_1409B8320();
    pThis->tRef130.~RefPtr_1409B8320();
    pThis->tRef128.~RefPtr_1409B8320();
    sub_00000001409B3810(reinterpret_cast<Object_1409B7350*>(pThis));
}
