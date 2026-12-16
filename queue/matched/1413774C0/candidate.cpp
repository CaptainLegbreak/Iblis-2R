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
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140035890
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;   // negative: the buffer is not owned
    char aBuffer[16];

    String_140035890(const String_140035890& other) { sub_000000014005CDA0(this, other.pData, other.nSize); }
    ~String_140035890()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Key_1413774C0
{
    int nId;
    String_140035890 tName;
    int nValue;
    unsigned short wFlags;
};

struct Table_1413774C0
{
    void sub_00000001413785C0(Key_1413774C0 tKey, void* pArg1, void* pArg2);   // 0x00000001413785C0
};

struct Owner_1413774C0
{
    void* pUnk00;
    Table_1413774C0* pTable;
};

// 0x00000001413774C0
void sub_00000001413774C0(Owner_1413774C0* pOwner, Key_1413774C0 tKey, void* pArg1, void* pArg2)
{
    Table_1413774C0* pTable = pOwner->pTable;
    pTable->sub_00000001413785C0(tKey, pArg1, pArg2);
}
