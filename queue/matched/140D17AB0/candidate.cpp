struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct String_140088E90;
struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

struct TempString_140D17AB0 : String_140035890
{
    TempString_140D17AB0(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0(this, pText, nLength);
    }
    ~TempString_140D17AB0()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Entry_140D17AB0
{
    void* pUnknown;                 // 0x00
    const char* pName;              // 0x08
    unsigned long long nNameLength; // 0x10
    char aRest[0x108 - 0x18];
};

struct Table_140D17AB0
{
    Entry_140D17AB0* pEntries;      // 0x00
    unsigned long long nCount;      // 0x08
};

struct Owner_140D17AB0
{
    void* pUnknown;                 // 0x00
    Table_140D17AB0* pTable;        // 0x08
};

// Returns entry nIndex's name as a string (empty when the table or the entry is missing).
// 0x0000000140D17AB0
String_140035890* sub_0000000140D17AB0(Owner_140D17AB0* pThis, String_140035890* pOut, unsigned long long nIndex)
{
    pOut->nSize = 0;
    pOut->pData = pOut->aBuffer;
    pOut->nCapacity = 0x800000000000000F;
    pOut->pData[0] = 0;
    Table_140D17AB0* pTable = pThis->pTable;
    if (pTable && nIndex < pTable->nCount)
    {
        Entry_140D17AB0* pEntry = &pTable->pEntries[nIndex];
        if (pEntry)
        {
            TempString_140D17AB0 tName(pEntry->pName, pEntry->nNameLength);
            (reinterpret_cast<String_140088E90*>(pOut))->MoveFrom(*(String_140088E90*)(reinterpret_cast<String_140088E90*>(static_cast<String_140035890*>(&tName))));
        }
    }
    return pOut;
}
