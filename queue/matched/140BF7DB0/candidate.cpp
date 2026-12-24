#include <new>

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
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};
struct String_14007E2E0 : String_1400357E0
{
    char local[16];
};
struct String_4CB8E0 : String_1400357E0
{
    char storage[1024];
};
struct StringView_14007E3B0;
struct String_14047E700;
struct StringView_14047E700;
struct Element_14047E150;

String_14007E2E0* sub_000000014007E2E0(String_14007E2E0* p, String_1400357E0* q);   // 0x000000014007E2E0
String_4CB8E0* sub_000000014047F4B0(String_4CB8E0* p, String_1400357E0* source);   // 0x000000014047F4B0
String_1400357E0* sub_000000014007E3B0(String_1400357E0* pString, const StringView_14007E3B0* pSource);   // 0x000000014007E3B0
String_14047E700* sub_000000014047E700(String_14047E700* pString, const StringView_14047E700* pSource);   // 0x000000014047E700
void sub_000000014047E150(Element_14047E150* pFirst, Element_14047E150* pLast);   // 0x000000014047E150

// A 0x540-byte record: an id, a name with a 256-byte inline buffer, a text with a 1024-byte inline buffer and a value.
struct Record_140BF7DB0
{
    unsigned long long nId;                 // 0x000
    String_1400357E0 tName;                 // 0x008
    char aNameBuffer[0x100];                // 0x020
    String_1400357E0 tText;                 // 0x120
    char aTextBuffer[0x400];                // 0x138
    unsigned long long nValue;              // 0x538

    // Move constructor: takes over the strings' storage.
    __forceinline Record_140BF7DB0(Record_140BF7DB0&& from)
    {
        nId = from.nId;
        sub_000000014007E2E0((String_14007E2E0*)&tName, &from.tName);
        sub_000000014047F4B0((String_4CB8E0*)&tText, &from.tText);
        nValue = from.nValue;
    }

    // Copy constructor: copies the strings' text.
    __forceinline Record_140BF7DB0(const Record_140BF7DB0& from)
    {
        nId = from.nId;
        sub_000000014007E3B0(&tName, (const StringView_14007E3B0*)&from.tName);
        sub_000000014047E700((String_14047E700*)&tText, (const StringView_14047E700*)&from.tText);
        nValue = from.nValue;
    }
};

// A vector of records; the top bit of the capacity marks storage it does not own.
struct RecordVector_140BF7DB0
{
    Record_140BF7DB0* pData;                // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bBorrowed : 1;

    __forceinline void Reserve(unsigned long long nMinimum)
    {
        if (nMinimum <= nCapacity)
            return;
        unsigned long long nNew = nCapacity + (nCapacity >> 1);
        if (nNew < nMinimum)
            nNew = nMinimum;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
        Record_140BF7DB0* pNewData = (Record_140BF7DB0*)pfnAlloc(pAllocator, nNew * sizeof(Record_140BF7DB0), 8);
        Record_140BF7DB0* pTo = pNewData;
        Record_140BF7DB0* pLast = pData + nCount;
        for (Record_140BF7DB0* p = pData; p != pLast; ++pTo, ++p)
            new (pTo) Record_140BF7DB0(static_cast<Record_140BF7DB0&&>(*p));
        sub_000000014047E150((Element_14047E150*)pData, (Element_14047E150*)(pData + nCount));
        if (!bBorrowed)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNewData;
        bBorrowed = 0;
    }
};

// Appends a copy of the record, growing the storage by half when it is full, and returns the new element.
// 0x0000000140BF7DB0
Record_140BF7DB0* sub_0000000140BF7DB0(RecordVector_140BF7DB0* pVector, const Record_140BF7DB0* pRecord)
{
    if (pVector->nCount == pVector->nCapacity)
        pVector->Reserve(pVector->nCapacity + 1);
    Record_140BF7DB0* pNew = new (pVector->pData + pVector->nCount) Record_140BF7DB0(*pRecord);
    ++pVector->nCount;
    return pNew;
}
