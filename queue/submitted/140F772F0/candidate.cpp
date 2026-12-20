// Ported by tools/clone_port.py from the verified 0x0000000140F718A0 (sub_0000000140F718A0): the same code once relocations are masked.
// 0x0000000140F718A0  destructor body: sets its own vtable, drops its reference on the shared object at +0x50
// (destroying and freeing it when this was the last), then drops to the base vtable and destroys the base at +0x18.

typedef void (*Free_0000000140808FE0)(void* pMemory, int nFlags);
extern Free_0000000140808FE0 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

struct Shared_140F718A0
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;   // 0x08
};

extern "C" long _InterlockedDecrement(long volatile* pValue);
#pragma intrinsic(_InterlockedDecrement)

struct Object_140F718A0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x18 - 0x08];
    char tBase18[0x50 - 0x18];              // 0x18
    Shared_140F718A0* pShared;               // 0x50
};

extern const char g_00000001417B1AC0[];   // 0x00000001417B1AC0
extern const char g_00000001417560E8[];   // 0x00000001417560E8
void sub_00000001407ECCF0(void* pMember);   // 0x00000001407ECCF0

struct Object_140F77290 : Object_140F718A0 { ~Object_140F77290(); };

// 0x0000000140F772F0
Object_140F77290::~Object_140F77290()
{
    Object_140F718A0* pThis = this;
    *(const void* volatile*)&pThis->pVtbl = g_00000001417B1AC0;
    Shared_140F718A0* pShared = *(Shared_140F718A0* volatile*)&pThis->pShared;
    if (pShared && _InterlockedDecrement(&pShared->nRefs) == 0)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
    pThis->pVtbl = g_00000001417560E8;
    sub_00000001407ECCF0(pThis->tBase18);
}
