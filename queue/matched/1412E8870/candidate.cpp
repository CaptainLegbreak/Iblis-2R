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
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;   // negative: the buffer is not owned
    char aBuffer[16];

    String_1400357E0(const String_1400357E0& other) { sub_000000014005CDB0(this, other.pData, other.nSize); }
    ~String_1400357E0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Key_1412E8870
{
    int nId;
    String_1400357E0 tName;
    int nValue;
    unsigned short wFlags;
};

struct Table_1412E8870
{
    void sub_00000001412E9970(Key_1412E8870 tKey, void* pArg1, void* pArg2);   // 0x00000001412E9970
};

struct Owner_1412E8870
{
    void* pUnk00;
    Table_1412E8870* pTable;
};

// 0x00000001412E8870
void sub_00000001412E8870(Owner_1412E8870* pOwner, Key_1412E8870 tKey, void* pArg1, void* pArg2)
{
    Table_1412E8870* pTable = pOwner->pTable;
    pTable->sub_00000001412E9970(tKey, pArg1, pArg2);
}
