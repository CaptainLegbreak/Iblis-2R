// Destructor of an object holding two inline-or-heap arrays (at +0x08 and +0x58) and a shared reference (+0xC0): the
// reference is dropped first (the last one destroys and frees the object), then each array, in reverse member order.

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called through the same two-argument free hook signature as g_141DE7278

struct Shared_1409B1CF0
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;                    // 0x08
};

struct SharedRef_1409B1CF0
{
    Shared_1409B1CF0* pShared;

    ~SharedRef_1409B1CF0()
    {
        Shared_1409B1CF0* p = pShared;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
};

struct Array_140843FB0
{
    char aData[0x90];
    ~Array_140843FB0();                     // 0x0000000140843FB0
};
struct Array_140978F90;
void sub_0000000140978F90(Array_140978F90* pArray);   // 0x0000000140978F90

struct MemberB_1409B1CF0
{
    char aData[0x10];
    ~MemberB_1409B1CF0() { sub_0000000140978F90((Array_140978F90*)this); }
};

struct Object_1409B1CF0
{
    char unk0x00[0x08];
    Array_140843FB0 tFirst;                 // 0x08
    SharedRef_1409B1CF0 tShared;            // 0x98
    MemberB_1409B1CF0 tLast;                // 0xA0

    ~Object_1409B1CF0();
};

// 0x00000001409B1CF0
Object_1409B1CF0::~Object_1409B1CF0()
{
}
