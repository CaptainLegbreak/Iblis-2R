extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_140F71DF0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct RefArray_1407E9A20;
void sub_00000001407E9A20(RefArray_1407E9A20* pMember);   // 0x00000001407E9A20
void sub_00000001407ECCF0(void* pMember);   // 0x00000001407ECCF0

extern const char g_00000001417B1758[];   // 0x00000001417B1758
extern const char g_00000001417560E8[];   // 0x00000001417560E8

inline void ReleaseShared_140F71DF0(Shared_140F71DF0* pShared)
{
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
}

struct Object_140F71DF0
{
    const void* volatile pVtbl;             // 0x00
    char pad08[0x10];
    char aAt18[1];                          // 0x18
    char pad19[0x37];
    Shared_140F71DF0* pAt50;                // 0x50
    Shared_140F71DF0* pAt58;                // 0x58
    char pad60[0x10];
    char aAt70[1];                          // 0x70
};

// Non-deleting destructor partner: destroys the member at 0x70, releases the shared references at 0x58 and 0x50,
// installs the base vtable and runs the base destructor at 0x18.
// 0x0000000140F71DF0
void sub_0000000140F71DF0(Object_140F71DF0* pThis)
{
    pThis->pVtbl = g_00000001417B1758;
    sub_00000001407E9A20(reinterpret_cast<RefArray_1407E9A20*>(reinterpret_cast<char*>(pThis) + 0x70));
    ReleaseShared_140F71DF0(pThis->pAt58);
    ReleaseShared_140F71DF0(pThis->pAt50);
    pThis->pVtbl = g_00000001417560E8;
    sub_00000001407ECCF0(reinterpret_cast<char*>(pThis) + 0x18);
}
