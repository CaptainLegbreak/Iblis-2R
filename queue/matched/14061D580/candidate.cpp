extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

// Swaps two elements through a default record.
struct Resource_140642DF0
{
    void Release();   // 0x0000000140642DF0
};

struct Owner;
void sub_000000014076F9C0(Owner* __restrict pOwner);   // 0x000000014076F9C0

struct Record_140620250;
// Swaps two records member by member.

struct Block50_140620250
{
    unsigned long long a[10];
};

struct BlockA0_140620250
{
    unsigned long long a[20];
};

struct Record_140620250
{
    Block50_140620250 tHead;     // 0x00
    void* pData;                 // 0x50
    unsigned short wFirst;       // 0x58
    unsigned short wSecond;      // 0x5A
    BlockA0_140620250 tBody;     // 0x60
};

template <class T>
__forceinline void Swap_140620250(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}
// 0x0000000140620250
static __declspec(noinline) void sub_0000000140620250(Record_140620250& a, Record_140620250& b)
{
    Swap_140620250(a.tHead, b.tHead);
    Swap_140620250(b.pData, a.pData);
    Swap_140620250(a.wFirst, b.wFirst);
    Swap_140620250(a.wSecond, b.wSecond);
    Swap_140620250(a.tBody, b.tBody);
}

struct Ref_14061D580
{
    Resource_140642DF0* p;

    void Reset()
    {
        if (p)
            p->Release();
        p = nullptr;
    }
    ~Ref_14061D580()
    {
        if (p)
            p->Release();
    }
};

struct Body_14061D580
{
    int n5C;                                // 0x5C
    char pad60[0x88 - 0x60];
    char aValue88[0x90 - 0x88];             // 0x88
    char aValue90[0xB4 - 0x90];             // 0x90
    int nB4;                                // 0xB4
    int nB8;                                // 0xB8
    int nBC;                                // 0xBC
    int nC0;                                // 0xC0
    char padC4[0x100 - 0xC4];
};

struct Record_14061D580
{
    long long q00;                          // 0x00
    float f08;                              // 0x08
    float f0C;                              // 0x0C
    float a10[4];                           // 0x10
    float a20[4];                           // 0x20
    float a30[4];                           // 0x30
    unsigned int n40;                       // 0x40
    unsigned int n44;                       // 0x44
    unsigned int n48;                       // 0x48
    unsigned int n4C;                       // 0x4C
    Ref_14061D580 tRef;                     // 0x50
    unsigned short wFirst;                  // 0x58
    short nType;                            // 0x5A
    Body_14061D580 tBody;                   // 0x5C

    Record_14061D580()
    {
        memset(&tBody, 0, sizeof(tBody));
        q00 = 0;
        f08 = 0.6f;
        f0C = 0.0f;
        n40 = 0xFFFF0001;
        n44 = 0;
        a10[0] = 0.2f; a10[1] = 1.0f; a10[2] = 1.0f; a10[3] = 1.0f;
        a20[0] = 0.0f; a20[1] = 0.0f; a20[2] = 1.0f; a20[3] = 0.0f;
        a30[0] = 0.328084f; a30[1] = 3.402823466e+38f; a30[2] = 10.0f; a30[3] = 0.7f;
        n48 = 0xFFFF0000;
        n4C = 0xFF000100;
        tRef.p = nullptr;
        wFirst = 0;
        nType = 0;
    }

    ~Record_14061D580()
    {
        tRef.Reset();
        switch (nType)
        {
        case 3:
            if (tBody.nBC >= 4 && tBody.nC0 >= 4)
                sub_000000014076F9C0((Owner*)tBody.aValue90);
            break;
        case 4:
            if (tBody.nB4 >= 4 && tBody.nB8 >= 4)
                sub_000000014076F9C0((Owner*)tBody.aValue88);
            break;
        }
    }
};

struct Owner_14061D580
{
    char unk0x00[0x38];
    Record_14061D580* pBegin;               // 0x38

};

// 0x000000014061D580
void sub_000000014061D580(Owner_14061D580* pThis, unsigned long long i, unsigned long long j)
{
    Record_14061D580* pBegin = pThis->pBegin;
    Record_14061D580& b = pBegin[j];
    Record_14061D580& a = pBegin[i];
    Record_14061D580 tTemp;
    sub_0000000140620250((Record_140620250&)tTemp, (Record_140620250&)a);
    sub_0000000140620250((Record_140620250&)a, (Record_140620250&)b);
    sub_0000000140620250((Record_140620250&)b, (Record_140620250&)tTemp);
}
