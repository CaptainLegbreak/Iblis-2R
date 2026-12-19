extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// Frees through the installed hook, or the default free when none is installed.
inline void Free_140F78140(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

void sub_00000001407ECCF0(void* pMember);   // 0x00000001407ECCF0
extern const char g_00000001417560E8[];   // 0x00000001417560E8
extern const char g_00000001417B1B20[];   // 0x00000001417B1B20

struct Shared_140F78140
{
    virtual void Slot0();
    virtual void Destroy();
    long volatile nRefs;                    // 0x08
};

struct Base_140F78140
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0x10];
    char tMember[0x08];                     // 0x18

    ~Base_140F78140()
    {
        pVtbl = g_00000001417560E8;
        sub_00000001407ECCF0(tMember);
    }
};

struct Object_140F78140 : Base_140F78140
{
    char _unk0x20[0x30];
    Shared_140F78140* pShared;              // 0x50
    void* pSecond;                          // 0x58
    char _unk0x60[0x08];
    void* pFirst;                           // 0x68

    ~Object_140F78140();
};

// Destructor: frees both buffers, drops the shared object's reference, then runs the base destructor.
// 0x0000000140F78140
Object_140F78140::~Object_140F78140()
{
    pVtbl = g_00000001417B1B20;
    if (pFirst)
    {
        Free_140F78140(pFirst);
        pFirst = nullptr;
    }
    if (pSecond)
    {
        Free_140F78140(pSecond);
        pSecond = nullptr;
    }
    Shared_140F78140* pRef = pShared;
    if (pRef && _InterlockedExchangeAdd(&pRef->nRefs, -1) == 1)
        pRef->Destroy();
}
