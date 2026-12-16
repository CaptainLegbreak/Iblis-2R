// 0x0000000140953100  holds a reference to the owner's object at +0x18, refreshes it, passes its index on as a
// one-element list when it has a target and the index is valid, then drops the reference

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct IndexList_140953100
{
    const int* pIndices;
    int nCount;
};

struct Object_140953100
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;            // 0x08
    char aPad0C[0x38 - 0x0C];
    int nIndex;                     // 0x38
    char aPad3C[0x90 - 0x3C];
    void* pTarget;                  // 0x90
};

void sub_0000000140F04F70(Object_140953100* pObject, int nFlags);   // 0x0000000140F04F70
void sub_0000000140EFC680(void* pTarget, const IndexList_140953100* pList);   // 0x0000000140EFC680

struct Ref_140953100
{
    Object_140953100* pObject;

    explicit Ref_140953100(Object_140953100* p) : pObject(p) { if (pObject) _InterlockedIncrement(&pObject->nRefs); }
    ~Ref_140953100()
    {
        if (pObject && _InterlockedExchangeAdd(&pObject->nRefs, -1) == 1)
        {
            pObject->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pObject, 0);
            else
                sub_00000001407E3030(pObject, 0);
        }
    }
};

struct Owner_140953100
{
    char aPad0[0x18];
    Object_140953100* pObject;      // 0x18
};

// 0x0000000140953100
void sub_0000000140953100(Owner_140953100* pOwner)
{
    Object_140953100* pObject = pOwner->pObject;
    if (!pObject)
        return;
    Ref_140953100 tRef(pObject);
    sub_0000000140F04F70(pObject, 0);
    if (pObject->pTarget && pObject->nIndex >= 0)
    {
        int nIndex = pObject->nIndex;
        IndexList_140953100 tList = { &nIndex, 1 };
        sub_0000000140EFC680(pObject->pTarget, &tList);
    }
}
