#include <string.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
__declspec(noalias) IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Record_CBDF60
{
    char data[0x1E8];
};

struct Span_140CBDCA0
{
    const Record_CBDF60* pData;             // 0x00
    unsigned long long nCount;              // 0x08
};

struct Array_140CBDCA0
{
    Record_CBDF60* pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};
__declspec(noalias) Array_140CBDCA0* sub_0000000140CBDCA0(Array_140CBDCA0* pThis, const Span_140CBDCA0* pSpan);   // 0x0000000140CBDCA0

struct Element_0000000140CB9220
{
    char unk0x00[0x1E8];
};
__declspec(noalias) void sub_0000000140CB9220(Element_0000000140CB9220* pFirst, Element_0000000140CB9220* pLast);   // 0x0000000140CB9220

// A copied record array, destroyed and freed (unless its storage is borrowed) when it goes out of scope.
struct RecordCopy_140CBE290 : Array_140CBDCA0
{
    ~RecordCopy_140CBE290()
    {
        Record_CBDF60* p = pData;
        sub_0000000140CB9220((Element_0000000140CB9220*)p, (Element_0000000140CB9220*)(p + nSize));
        if (!(nCapacity & 0x8000000000000000ull))
            sub_0000000140BB4BD0()->Free(p);
    }
};

struct Result_140CBE290
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

class Source_140CBE290
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual Result_140CBE290 Resolve(const Record_CBDF60* pRecord);

    char unk0x08[0x208 - 0x08];
    Span_140CBDCA0 tRecords;                // 0x208
};

class Owner_140CBE290
{
public:
    Result_140CBE290 Get(const int& nIndex);

    void* pVtbl;                            // 0x00
    Source_140CBE290* pSource;              // 0x08
};

// Copies the source's records, resolves the one at nIndex (or returns an empty result when out of range).
// 0x0000000140CBE290
Result_140CBE290 Owner_140CBE290::Get(const int& nIndex)
{
    long long i = nIndex;
    RecordCopy_140CBE290 tRecords;
    sub_0000000140CBDCA0(&tRecords, &pSource->tRecords);
    if ((int)i < tRecords.nSize && (int)i >= 0)
        return pSource->Resolve(&tRecords.pData[i]);
    Result_140CBE290 tEmpty;
    memset(&tEmpty.pFirst, 0, sizeof(tEmpty.pFirst));
    memset(&tEmpty.pSecond, 0, sizeof(tEmpty.pSecond));
    return tEmpty;
}
