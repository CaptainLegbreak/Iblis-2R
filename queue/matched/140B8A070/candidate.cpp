struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a 0x100-byte inline buffer; a negative capacity marks storage it doesn't own.
struct String_140BBDA90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x100];                    // 0x18

    ~String_140BBDA90()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
// The third string has a shorter inline buffer.
struct ShortString_140B8A070
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x28];                     // 0x18

    ~ShortString_140B8A070()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs called on strings of two buffer sizes with the plain length, as the other 292 callers declare it

struct Record_140BBDA90
{
    String_140BBDA90 tFirst;                // 0x000
    String_140BBDA90 tSecond;               // 0x118
    ShortString_140B8A070 tThird;           // 0x230

    Record_140BBDA90();   // 0x0000000140BB4E00
};
Record_140BBDA90* sub_0000000140BBDA90(Record_140BBDA90* pThis, const Record_140BBDA90* pOther);   // 0x0000000140BBDA90

template <class T>
inline void Assign_140B8A070(T* pThis, const T* pOther)
{
    if (pThis != pOther)
        sub_00000001400648B0(pThis, pOther->pData, pOther->nSize);
}

struct Session_140B8A070
{
    char pad0[0x5082D0];
    Record_140BBDA90 tRecord;               // 0x5082D0
};

struct Registry_140B8B7B0
{
    char pad0[0x508590];
    Session_140B8A070* pSession;            // 0x508590
};
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

// Copies the current session's record into pOut when its third string is set; false without a session or text.
// 0x0000000140B8A070
bool sub_0000000140B8A070(Record_140BBDA90* pOut)
{
    Registry_140B8B7B0* pRegistry = sub_0000000140B8B7B0();
    bool bResult = false;
    if (pRegistry->pSession)
    {
        Record_140BBDA90 tRecord;
        sub_0000000140BBDA90(&tRecord, &pRegistry->pSession->tRecord);
        if (tRecord.tThird.nSize)
        {
            Assign_140B8A070(&pOut->tFirst, &tRecord.tFirst);
            Assign_140B8A070(&pOut->tSecond, &tRecord.tSecond);
            Assign_140B8A070(&pOut->tThird, &tRecord.tThird);
            bResult = true;
        }
    }
    return bResult;
}
