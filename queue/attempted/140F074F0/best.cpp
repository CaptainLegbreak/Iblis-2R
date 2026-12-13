extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Elem_140F074F0
{
    void* p00;
    ~Elem_140F074F0(); // 0x00000001407EA300
};

struct Tail_140F074F0
{
    void* p00;
    ~Tail_140F074F0(); // 0x00000001407EA5F0
};

struct Shared_140F074F0
{
    virtual void Slot0();
    virtual void Destroy();
    long volatile nRefs;
};

struct SharedPtr_140F074F0
{
    Shared_140F074F0* p;
    ~SharedPtr_140F074F0()
    {
        Shared_140F074F0* q = p;
        if (q && _InterlockedExchangeAdd(&q->nRefs, -1) == 1)
            q->Destroy();
    }
};

struct Object_140F074F0
{
    char pad00[0x68];
    Elem_140F074F0 aElems[2];               // 0x68
    SharedPtr_140F074F0 tShared;            // 0x78
    Tail_140F074F0 tTail;                   // 0x80
    ~Object_140F074F0();
};

// 0x0000000140F074F0
Object_140F074F0::~Object_140F074F0()
{
}
