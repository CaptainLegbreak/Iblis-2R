extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
void sub_00000001407ECCF0(void* pMember);   // 0x00000001407ECCF0
extern const char g_00000001417560E8[];   // 0x00000001417560E8
extern const char g_00000001417B1AF0[];   // 0x00000001417B1AF0

inline void Free_140F77810(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Shared_140F77810
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                // 0x08
};

struct Object_140F77810
{
    const void* pVtbl;                  // 0x00
    char unk0x08[0x10];
    char tMember[0x38];                 // 0x18
    Shared_140F77810* pShared;          // 0x50
    char unk0x58[0x60 - 0x58];
    void* pFirst;                       // 0x60
    char unk0x68[0x70 - 0x68];
    void* pSecond;                      // 0x70
};

// Destructor: frees the two buffers, drops the reference on the shared object (destroying and freeing it on the last one),
// then runs the base destructor, which destroys the member at +0x18.
// 0x0000000140F77810
void sub_0000000140F77810(Object_140F77810* pObject)
{
    pObject->pVtbl = g_00000001417B1AF0;
    if (pObject->pSecond)
    {
        Free_140F77810(pObject->pSecond);
        pObject->pSecond = nullptr;
    }
    if (pObject->pFirst)
    {
        Free_140F77810(pObject->pFirst);
        pObject->pFirst = nullptr;
    }
    Shared_140F77810* pShared = pObject->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        Free_140F77810(pShared);
    }
    pObject->pVtbl = g_00000001417560E8;
    sub_00000001407ECCF0(pObject->tMember);
}
