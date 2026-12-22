struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 0x100-byte inline buffer; a negative capacity marks storage it doesn't own.
struct String_140C38AC0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x100];                    // 0x18

    ~String_140C38AC0()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
// The third string has a shorter inline buffer.
struct ShortString_140C04AF0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x28];                     // 0x18

    ~ShortString_140C04AF0()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs called on strings of two buffer sizes with the plain length, as the other 292 callers declare it

struct Record_140C38AC0
{
    String_140C38AC0 tFirst;                // 0x000
    String_140C38AC0 tSecond;               // 0x118
    ShortString_140C04AF0 tThird;           // 0x230

    Record_140C38AC0();   // 0x0000000140C2FD60
};
Record_140C38AC0* sub_0000000140C38AC0(Record_140C38AC0* pThis, const Record_140C38AC0* pOther);   // 0x0000000140C38AC0

template <class T>
inline void Assign_140C04AF0(T* pThis, const T* pOther)
{
    if (pThis != pOther)
        sub_0000000140069E00(pThis, pOther->pData, pOther->nSize);
}

struct Session_140C04AF0
{
    char pad0[0x5082D0];
    Record_140C38AC0 tRecord;               // 0x5082D0
};

struct Registry_140C062C0
{
    char pad0[0x508590];
    Session_140C04AF0* pSession;            // 0x508590
};
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

// Copies the current session's record into pOut when its third string is set; false without a session or text.
// 0x0000000140C04AF0
bool sub_0000000140C04AF0(Record_140C38AC0* pOut)
{
    Registry_140C062C0* pRegistry = sub_0000000140C062C0();
    bool bResult = false;
    if (pRegistry->pSession)
    {
        Record_140C38AC0 tRecord;
        sub_0000000140C38AC0(&tRecord, &pRegistry->pSession->tRecord);
        if (tRecord.tThird.nSize)
        {
            Assign_140C04AF0(&pOut->tFirst, &tRecord.tFirst);
            Assign_140C04AF0(&pOut->tSecond, &tRecord.tSecond);
            Assign_140C04AF0(&pOut->tThird, &tRecord.tThird);
            bResult = true;
        }
    }
    return bResult;
}
