
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called with the same (pointer, flags) pair as the free hook; the extra flags argument is ignored

class RefObject_1409456D0
{
public:
    virtual void Destroy(int nFlags);
    long volatile nRefCount;        // 0x08
};

struct RefPtr_1409456D0
{
    RefObject_1409456D0* pObject;

    ~RefPtr_1409456D0()
    {
        RefObject_1409456D0* pRef = pObject;
        if (pRef && _InterlockedExchangeAdd(&pRef->nRefCount, -1) == 1)
        {
            pRef->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pRef, 0);
            else
                sub_0000000140771F10(pRef, 0);
        }
    }
};

struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
void sub_0000000140864DC0(void* pList, void* pValue);   // 0x0000000140864DC0

struct Object_140944700;
void sub_0000000140940BC0(Object_140944700* pObject);   // 0x0000000140940BC0

extern const void* const g_0000000141674328[];   // 0x0000000141674328

struct Object_1409456D0
{
    const void* const* pVtable;   // 0x00
    unsigned char pad0x8[0x120];
    RefPtr_1409456D0 tRef128;   // 0x128
    RefPtr_1409456D0 tRef130;   // 0x130
    RefPtr_1409456D0 tRef138;   // 0x138
    RefPtr_1409456D0 tRef140;   // 0x140
    unsigned char pad0x148[0x20];
    void* pListed;              // 0x168
};

// Destructor: takes the object off the renderer's list, releases its four references, then destroys the base.
// 0x00000001409456D0
void sub_00000001409456D0(Object_1409456D0* pThis)
{
    pThis->pVtable = g_0000000141674328;
    sub_0000000140864DC0((char*)sub_00000001407EA880() + 0x25F78, pThis->pListed);
    pThis->tRef140.~RefPtr_1409456D0();
    pThis->tRef138.~RefPtr_1409456D0();
    pThis->tRef130.~RefPtr_1409456D0();
    pThis->tRef128.~RefPtr_1409456D0();
    sub_0000000140940BC0(reinterpret_cast<Object_140944700*>(pThis));
}
