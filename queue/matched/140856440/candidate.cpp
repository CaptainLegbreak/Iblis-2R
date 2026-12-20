// Destructor: restores the base vtable, releases the two string handles and drops the two shared references.
#include <intrin.h>

extern const char g_0000000141759D18[];   // 0x0000000141759D18

struct sub_000000014098C480Strc;
void sub_000000014098C480(sub_000000014098C480Strc* p);   // 0x000000014098C480

class RefCount_140856440
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedRef_140856440
{
    void* pObject;                          // 0x00
    RefCount_140856440* pRefCount;          // 0x08

    __forceinline ~SharedRef_140856440()
    {
        RefCount_140856440* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct Handle_140856440
{
    sub_000000014098C480Strc* p;            // 0x00

    __forceinline ~Handle_140856440()
    {
        if (p)
            sub_000000014098C480(p);
    }
};

struct Object_140856440
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x10 - 0x08];
    SharedRef_140856440 tFirst;             // 0x10
    SharedRef_140856440 tSecond;            // 0x20
    Handle_140856440 tHandle30;             // 0x30
    Handle_140856440 tHandle38;             // 0x38

    ~Object_140856440();
};

// 0x0000000140856440
Object_140856440::~Object_140856440()
{
    pVtbl = g_0000000141759D18;
}
