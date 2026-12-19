extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// Frees through the installed hook, or the default free when none is installed.
inline void Free_140F78910(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

void sub_00000001407ECCF0(void* pMember);   // 0x00000001407ECCF0
extern const char g_00000001417560E8[];   // 0x00000001417560E8
extern const char g_00000001417B1B80[];   // 0x00000001417B1B80

struct Shared_140F78910
{
    virtual ~Shared_140F78910();
    long volatile nRefs;                    // 0x08
};

struct SharedRef_140F78910
{
    Shared_140F78910* pShared;

    ~SharedRef_140F78910()
    {
        Shared_140F78910* pRef = pShared;
        if (pRef && _InterlockedExchangeAdd(&pRef->nRefs, -1) == 1)
        {
            pRef->~Shared_140F78910();
            Free_140F78910(pRef);
        }
    }
};

struct Member_1407E9A20
{
    char aData[0x10];

    ~Member_1407E9A20();   // 0x00000001407E9A20
};

struct Base_140F78910
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0x10];
    char tMember[0x08];                     // 0x18

    ~Base_140F78910()
    {
        pVtbl = g_00000001417560E8;
        sub_00000001407ECCF0(tMember);
    }
};

struct Object_140F78910 : Base_140F78910
{
    char _unk0x20[0x30];
    SharedRef_140F78910 tShared;            // 0x50
    char _unk0x58[0x08];
    Member_1407E9A20 tFirst;                // 0x60
    Member_1407E9A20 tSecond;               // 0x70
    Member_1407E9A20 tThird;                // 0x80
    Member_1407E9A20 tFourth;               // 0x90

    ~Object_140F78910();
};

// Destroys the four members, drops the shared object's reference (freeing it on the last one), then the base.
// 0x0000000140F78910
Object_140F78910::~Object_140F78910()
{
    pVtbl = g_00000001417B1B80;
}
