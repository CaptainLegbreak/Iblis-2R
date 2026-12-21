#include <new>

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
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};
struct String_14008D9D0 : String_140035890
{
    char local[16];
};
struct String_4CB8E0 : String_140035890
{
    char storage[1024];
};
struct StringView_14008DAA0;
struct String_1404CAB30;
struct StringView_1404CAB30;
struct Element_1404CA580;

String_14008D9D0* sub_000000014008D9D0(String_14008D9D0* p, String_140035890* q);   // 0x000000014008D9D0
String_4CB8E0* sub_00000001404CB8E0(String_4CB8E0* p, String_140035890* source);   // 0x00000001404CB8E0
String_140035890* sub_000000014008DAA0(String_140035890* pString, const StringView_14008DAA0* pSource);   // 0x000000014008DAA0
String_1404CAB30* sub_00000001404CAB30(String_1404CAB30* pString, const StringView_1404CAB30* pSource);   // 0x00000001404CAB30
void sub_00000001404CA580(Element_1404CA580* pFirst, Element_1404CA580* pLast);   // 0x00000001404CA580

// A 0x540-byte record: an id, a name with a 256-byte inline buffer, a text with a 1024-byte inline buffer and a value.
struct Record_140C73200
{
    unsigned long long nId;                 // 0x000
    String_140035890 tName;                 // 0x008
    char aNameBuffer[0x100];                // 0x020
    String_140035890 tText;                 // 0x120
    char aTextBuffer[0x400];                // 0x138
    unsigned long long nValue;              // 0x538

    // Move constructor: takes over the strings' storage.
    __forceinline Record_140C73200(Record_140C73200&& from)
    {
        nId = from.nId;
        sub_000000014008D9D0((String_14008D9D0*)&tName, &from.tName);
        sub_00000001404CB8E0((String_4CB8E0*)&tText, &from.tText);
        nValue = from.nValue;
    }

    // Copy constructor: copies the strings' text.
    __forceinline Record_140C73200(const Record_140C73200& from)
    {
        nId = from.nId;
        sub_000000014008DAA0(&tName, (const StringView_14008DAA0*)&from.tName);
        sub_00000001404CAB30((String_1404CAB30*)&tText, (const StringView_1404CAB30*)&from.tText);
        nValue = from.nValue;
    }
};

// A vector of records; the top bit of the capacity marks storage it does not own.
struct RecordVector_140C73200
{
    Record_140C73200* pData;                // 0x00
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
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
        Record_140C73200* pNewData = (Record_140C73200*)pfnAlloc(pAllocator, nNew * sizeof(Record_140C73200), 8);
        Record_140C73200* pTo = pNewData;
        Record_140C73200* pLast = pData + nCount;
        for (Record_140C73200* p = pData; p != pLast; ++pTo, ++p)
            new (pTo) Record_140C73200(static_cast<Record_140C73200&&>(*p));
        sub_00000001404CA580((Element_1404CA580*)pData, (Element_1404CA580*)(pData + nCount));
        if (!bBorrowed)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNewData;
        bBorrowed = 0;
    }
};

// Appends a copy of the record, growing the storage by half when it is full, and returns the new element.
// 0x0000000140C73200
Record_140C73200* sub_0000000140C73200(RecordVector_140C73200* pVector, const Record_140C73200* pRecord)
{
    if (pVector->nCount == pVector->nCapacity)
        pVector->Reserve(pVector->nCapacity + 1);
    Record_140C73200* pNew = new (pVector->pData + pVector->nCount) Record_140C73200(*pRecord);
    ++pVector->nCount;
    return pNew;
}
