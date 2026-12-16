struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pObject, const char* pData, unsigned long long nSize);   // 0x000000014005CDA0

struct String_140035890
{
    const char* pData;
    unsigned long long nSize;
    long long nCapacity;
    void* aInline[2];

    String_140035890(const String_140035890& rOther)
    {
        sub_000000014005CDA0(this, rOther.pData, rOther.nSize);
    }

    ~String_140035890()
    {
        if (nCapacity >= 0)
        {
            void* p = const_cast<char*>(pData);
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Param_141340A50
{
    int n00;
    String_140035890 tStr;
    int n30;
    unsigned short w34;
};

struct Owner_141340A50
{
    void* p00;
    void* p08;
    int n10;
};

void sub_00000001413406D0(void* pMember, Param_141340A50 tParam, void* p8, void* p9);   // 0x00000001413406D0

// 0x0000000141340A50
void sub_0000000141340A50(Owner_141340A50* pThis, Param_141340A50 tParam, void* p8, void* p9)
{
    sub_00000001413406D0(&pThis->n10, tParam, p8, p9);
}
