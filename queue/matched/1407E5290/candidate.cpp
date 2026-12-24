// Destructor: restores the base vtable, releases the two string handles and drops the two shared references.
#include <intrin.h>

extern const char g_000000014166CB90[];   // 0x000000014166CB90

struct sub_00000001409198E0Strc;
void sub_00000001409198E0(sub_00000001409198E0Strc* p);   // 0x00000001409198E0

class RefCount_1407E5290
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedRef_1407E5290
{
    void* pObject;                          // 0x00
    RefCount_1407E5290* pRefCount;          // 0x08

    __forceinline ~SharedRef_1407E5290()
    {
        RefCount_1407E5290* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct Handle_1407E5290
{
    sub_00000001409198E0Strc* p;            // 0x00

    __forceinline ~Handle_1407E5290()
    {
        if (p)
            sub_00000001409198E0(p);
    }
};

struct Object_1407E5290
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x10 - 0x08];
    SharedRef_1407E5290 tFirst;             // 0x10
    SharedRef_1407E5290 tSecond;            // 0x20
    Handle_1407E5290 tHandle30;             // 0x30
    Handle_1407E5290 tHandle38;             // 0x38

    ~Object_1407E5290();
};

// 0x00000001407E5290
Object_1407E5290::~Object_1407E5290()
{
    pVtbl = g_000000014166CB90;
}
