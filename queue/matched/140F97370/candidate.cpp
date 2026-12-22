extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

void sub_00000001407ECCF0(void* pMember);   // 0x00000001407ECCF0
// iblis: differs the base destructor of the member at +0x18 is reached with the member alone, as the sibling 0x140F02B00 calls it
extern const char g_00000001417560E8[];   // 0x00000001417560E8

// A counted object that frees itself.
struct Resource_140F97370
{
    virtual void Slot0();
    virtual void Free();
    long volatile nRefs;                    // 0x08
};

struct Counted_140F97370
{
    Resource_140F97370* p;
    ~Counted_140F97370()
    {
        Resource_140F97370* pResource = p;
        if (pResource && _InterlockedExchangeAdd(&pResource->nRefs, -1) == 1)
            pResource->Free();
    }
};

struct Object_140F97370
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x10];
    char t18[8];                            // 0x18
    char unk0x20[0x38];
    Counted_140F97370 t58;                  // 0x58
    Counted_140F97370 t60;                  // 0x60
    Counted_140F97370 t68;                  // 0x68
    Counted_140F97370 t70;                  // 0x70
    Counted_140F97370 t78;                  // 0x78
    Counted_140F97370 t80;                  // 0x80
    Counted_140F97370 t88;                  // 0x88
    Counted_140F97370 t90;                  // 0x90
    Counted_140F97370 t98;                  // 0x98
    Counted_140F97370 tA0;                  // 0xA0
};

// Destructor: drops the references from the last member to the first, then runs the base's.
// 0x0000000140F97370
void sub_0000000140F97370(Object_140F97370* pThis)
{
    pThis->tA0.~Counted_140F97370();
    pThis->t98.~Counted_140F97370();
    pThis->t90.~Counted_140F97370();
    pThis->t88.~Counted_140F97370();
    pThis->t80.~Counted_140F97370();
    pThis->t78.~Counted_140F97370();
    pThis->t70.~Counted_140F97370();
    pThis->t68.~Counted_140F97370();
    pThis->t60.~Counted_140F97370();
    pThis->t58.~Counted_140F97370();
    pThis->pVtbl = g_00000001417560E8;
    sub_00000001407ECCF0(pThis->t18);
}
