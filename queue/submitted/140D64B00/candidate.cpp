extern "C" long _InterlockedExchangeAdd(long volatile* pDest, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Held_140064BE0
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Release();
};

// A tagged small-buffer callable: the held object is inline, or on the heap when bit 0 is set.
struct Function_140D64B00
{
    Tagged14005F1C0 tTagged;      // 0x00
    char aBuffer[0x30];           // 0x08

    ~Function_140D64B00()
    {
        Held_140064BE0* pHeld = tTagged.bHeap ? (Held_140064BE0*)(tTagged.nValue & ~1ull) : (Held_140064BE0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

struct RefCount_140D64B00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();             // 0x10
    virtual void DeleteThis();          // 0x18
    volatile long nUses;                // 0x08
    volatile long nWeaks;               // 0x0C

    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            long nOld = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nOld - 1 == 0)
                DeleteThis();
        }
    }
};

struct Shared_140D64B00
{
    void* p;
    RefCount_140D64B00* pRep;

    ~Shared_140D64B00()
    {
        if (pRep)
            pRep->Release();
    }
};

struct __declspec(novtable) Object_140D64AA0
{
    virtual ~Object_140D64AA0();

    char unk0x08[0x08];
    Shared_140D64B00 tOwner;                // 0x10
    char unk0x20[0x10];
    Function_140D64B00 tFirst;              // 0x30
    Function_140D64B00 tSecond;             // 0x68
    Function_140D64B00 tThird;              // 0xA0
    Function_140D64B00 tFourth;             // 0xD8
};

// Destroys the four callbacks (last first) and drops the shared reference.
// 0x0000000140D64B00
Object_140D64AA0::~Object_140D64AA0()
{
}
