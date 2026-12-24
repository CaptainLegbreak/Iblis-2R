// Destructor of an object holding two inline-or-heap arrays (at +0x08 and +0x58) and a shared reference (+0xC0): the
// reference is dropped first (the last one destroys and frees the object), then each array, in reverse member order.

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called through the same two-argument free hook signature as g_141CF8068

struct Shared_14093F0A0
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;                    // 0x08
};

struct SharedRef_14093F0A0
{
    Shared_14093F0A0* pShared;

    ~SharedRef_14093F0A0()
    {
        Shared_14093F0A0* p = pShared;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
};

struct Array_1407D2E40
{
    char aData[0x90];
    ~Array_1407D2E40();                     // 0x00000001407D2E40
};
struct Array_1409065C0;
void sub_00000001409065C0(Array_1409065C0* pArray);   // 0x00000001409065C0

struct MemberB_14093F0A0
{
    char aData[0x10];
    ~MemberB_14093F0A0() { sub_00000001409065C0((Array_1409065C0*)this); }
};

struct Object_14093F0A0
{
    char unk0x00[0x08];
    Array_1407D2E40 tFirst;                 // 0x08
    SharedRef_14093F0A0 tShared;            // 0x98
    MemberB_14093F0A0 tLast;                // 0xA0

    ~Object_14093F0A0();
};

// 0x000000014093F0A0
Object_14093F0A0::~Object_14093F0A0()
{
}
