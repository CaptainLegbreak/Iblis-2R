extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

// Swaps two elements through a default record.
struct Resource_1405D3480
{
    void Release();   // 0x00000001405D3480
};

struct Owner;
void sub_00000001406FFCC0(Owner* __restrict pOwner);   // 0x00000001406FFCC0

struct Record_1405B0900;
// Swaps two records member by member.

struct Block50_1405B0900
{
    unsigned long long a[10];
};

struct BlockA0_1405B0900
{
    unsigned long long a[20];
};

struct Record_1405B0900
{
    Block50_1405B0900 tHead;     // 0x00
    void* pData;                 // 0x50
    unsigned short wFirst;       // 0x58
    unsigned short wSecond;      // 0x5A
    BlockA0_1405B0900 tBody;     // 0x60
};

template <class T>
__forceinline void Swap_1405B0900(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}
// 0x00000001405B0900
static __declspec(noinline) void sub_00000001405B0900(Record_1405B0900& a, Record_1405B0900& b)
{
    Swap_1405B0900(a.tHead, b.tHead);
    Swap_1405B0900(b.pData, a.pData);
    Swap_1405B0900(a.wFirst, b.wFirst);
    Swap_1405B0900(a.wSecond, b.wSecond);
    Swap_1405B0900(a.tBody, b.tBody);
}

struct Ref_1405ADC20
{
    Resource_1405D3480* p;

    void Reset()
    {
        if (p)
            p->Release();
        p = nullptr;
    }
    ~Ref_1405ADC20()
    {
        if (p)
            p->Release();
    }
};

struct Body_1405ADC20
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

struct Record_1405ADC20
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
    Ref_1405ADC20 tRef;                     // 0x50
    unsigned short wFirst;                  // 0x58
    short nType;                            // 0x5A
    Body_1405ADC20 tBody;                   // 0x5C

    Record_1405ADC20()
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

    ~Record_1405ADC20()
    {
        tRef.Reset();
        switch (nType)
        {
        case 3:
            if (tBody.nBC >= 4 && tBody.nC0 >= 4)
                sub_00000001406FFCC0((Owner*)tBody.aValue90);
            break;
        case 4:
            if (tBody.nB4 >= 4 && tBody.nB8 >= 4)
                sub_00000001406FFCC0((Owner*)tBody.aValue88);
            break;
        }
    }
};

struct Owner_1405ADC20
{
    char unk0x00[0x38];
    Record_1405ADC20* pBegin;               // 0x38

};

// 0x00000001405ADC20
void sub_00000001405ADC20(Owner_1405ADC20* pThis, unsigned long long i, unsigned long long j)
{
    Record_1405ADC20* pBegin = pThis->pBegin;
    Record_1405ADC20& b = pBegin[j];
    Record_1405ADC20& a = pBegin[i];
    Record_1405ADC20 tTemp;
    sub_00000001405B0900((Record_1405B0900&)tTemp, (Record_1405B0900&)a);
    sub_00000001405B0900((Record_1405B0900&)a, (Record_1405B0900&)b);
    sub_00000001405B0900((Record_1405B0900&)b, (Record_1405B0900&)tTemp);
}
