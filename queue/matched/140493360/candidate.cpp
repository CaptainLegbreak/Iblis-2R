struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
struct Array_140493210;
void sub_0000000140488630(Array_140493210* pArray); // 0x0000000140488630
void sub_0000000140493210(Array_140493210* pThis, Array_140493210* pOther);   // 0x0000000140493210

struct Array_140493360
{
    char tStorage[0x18];
    Array_140493360& operator=(Array_140493360&& tOther)
    {
        if (this != &tOther) {
            sub_0000000140488630(reinterpret_cast<Array_140493210*>(this));
            sub_0000000140493210(reinterpret_cast<Array_140493210*>(this), reinterpret_cast<Array_140493210*>(&tOther));
        }
        return *this;
    }
};

struct Inner_140493360
{
    String_14007A040 tFirst;                // 0x00
    char unk0x28[0x30];
    String_14007A040 tSecond;               // 0x58
    char unk0x80[0x70];
    int nF0;                                // 0xF0
    unsigned long long qF8;                 // 0xF8
    unsigned long long q100;                // 0x100
    unsigned char b108;                     // 0x108
    unsigned char b109;                     // 0x109
    int n10C;                               // 0x10C
    Array_140493360 tArray;                 // 0x110

    Inner_140493360& operator=(Inner_140493360&& tOther)
    {
        tFirst.MoveFrom(tOther.tFirst);
        tSecond.MoveFrom(tOther.tSecond);
        nF0 = tOther.nF0;
        qF8 = tOther.qF8;
        q100 = tOther.q100;
        b108 = tOther.b108;
        b109 = tOther.b109;
        n10C = tOther.n10C;
        tArray = static_cast<Array_140493360&&>(tOther.tArray);
        return *this;
    }
};

struct Record_140493360
{
    void* pVtable;                          // 0x00
    int n08;                                // 0x08
    unsigned long long q10;                 // 0x10
    unsigned long long q18;                 // 0x18
    unsigned long long q20;                 // 0x20
    int n28;                                // 0x28
    Inner_140493360 tInner;                 // 0x30

    Record_140493360& operator=(Record_140493360&& tOther);
};

// 0x140493360
Record_140493360& Record_140493360::operator=(Record_140493360&& tOther)
{
    n08 = tOther.n08;
    q10 = tOther.q10;
    q18 = tOther.q18;
    q20 = tOther.q20;
    n28 = tOther.n28;
    tInner = static_cast<Inner_140493360&&>(tOther.tInner);
    return *this;
}
