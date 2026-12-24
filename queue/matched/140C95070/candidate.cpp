struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_14007A040;
struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct TempString_140C95070 : String_1400357E0
{
    TempString_140C95070(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDB0(this, pText, nLength);
    }
    ~TempString_140C95070()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Entry_140C95070
{
    void* pUnknown;                 // 0x00
    const char* pName;              // 0x08
    unsigned long long nNameLength; // 0x10
    char aRest[0x108 - 0x18];
};

struct Table_140C95070
{
    Entry_140C95070* pEntries;      // 0x00
    unsigned long long nCount;      // 0x08
};

struct Owner_140C95070
{
    void* pUnknown;                 // 0x00
    Table_140C95070* pTable;        // 0x08
};

// Returns entry nIndex's name as a string (empty when the table or the entry is missing).
// 0x0000000140C95070
String_1400357E0* sub_0000000140C95070(Owner_140C95070* pThis, String_1400357E0* pOut, unsigned long long nIndex)
{
    pOut->nSize = 0;
    pOut->pData = pOut->aBuffer;
    pOut->nCapacity = 0x800000000000000F;
    pOut->pData[0] = 0;
    Table_140C95070* pTable = pThis->pTable;
    if (pTable && nIndex < pTable->nCount)
    {
        Entry_140C95070* pEntry = &pTable->pEntries[nIndex];
        if (pEntry)
        {
            TempString_140C95070 tName(pEntry->pName, pEntry->nNameLength);
            (reinterpret_cast<String_14007A040*>(pOut))->MoveFrom(*(String_14007A040*)(reinterpret_cast<String_14007A040*>(static_cast<String_1400357E0*>(&tName))));
        }
    }
    return pOut;
}
