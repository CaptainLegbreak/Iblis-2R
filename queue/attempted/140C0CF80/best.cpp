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
    long long nCapacity;            // 0x10  negative: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_140035890(const String_140035890&);
    ~String_140035890()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Record_140C0CF80
{
    const char* szName;                     // 0x00
    char aData[0x220];
};
struct Records_140C0CF80
{
    Record_140C0CF80* pData;                // 0x00
    unsigned long long nCount;              // 0x08
};

Records_140C0CF80* sub_0000000140C54A60(void* pThis);   // 0x0000000140C54A60
void sub_0000000140C0D090(void* pOut, const Record_140C0CF80* pRecord);   // 0x0000000140C0D090

inline unsigned char Lower(unsigned char c)
{
    return (unsigned int)((char)c - 'A') <= 25 ? (unsigned char)(c + 0x20) : c;
}

inline int CompareNoCase(const char* a, const char* b)
{
    int ca, cb;
    do
    {
        ca = Lower((unsigned char)*a++);
        cb = Lower((unsigned char)*b++);
    } while (ca && ca == cb);
    return ca - cb;
}

// Finds the record whose name matches (ignoring case) and copies it out; false when there is none.
// 0x0000000140C0CF80
bool sub_0000000140C0CF80(void* pThis, String_140035890 tName, void* pOut)
{
    bool bFound = false;
    if (Records_140C0CF80* pRecords = sub_0000000140C54A60(pThis))
    {
        for (Record_140C0CF80 *p = pRecords->pData, *pEnd = pRecords->pData + pRecords->nCount; p != pEnd; ++p)
        {
            if (CompareNoCase(p->szName, tName.pData) == 0)
            {
                sub_0000000140C0D090(pOut, p);
                bFound = true;
                break;
            }
        }
    }
    return bFound;
}
