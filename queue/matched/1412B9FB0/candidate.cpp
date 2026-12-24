struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pObject, const char* pData, unsigned long long nSize);   // 0x000000014005CDB0

struct String_1400357E0
{
    const char* pData;
    unsigned long long nSize;
    long long nCapacity;
    void* aInline[2];

    String_1400357E0(const String_1400357E0& rOther)
    {
        sub_000000014005CDB0(this, rOther.pData, rOther.nSize);
    }

    ~String_1400357E0()
    {
        if (nCapacity >= 0)
        {
            void* p = const_cast<char*>(pData);
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Param_1412B9FB0
{
    int n00;
    String_1400357E0 tStr;
    int n30;
    unsigned short w34;
};

struct Owner_1412B9FB0
{
    void* p00;
    void* p08;
    int n10;
};

void sub_00000001412B9C30(void* pMember, Param_1412B9FB0 tParam, void* p8, void* p9);   // 0x00000001412B9C30

// 0x00000001412B9FB0
void sub_00000001412B9FB0(Owner_1412B9FB0* pThis, Param_1412B9FB0 tParam, void* p8, void* p9)
{
    sub_00000001412B9C30(&pThis->n10, tParam, p8, p9);
}
