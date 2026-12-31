// iblis: std:c++17
// The bytes of a growable array and how many are in use.
struct Span_1401F6E50
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08

    char* Data() const { return pData; }
    unsigned long long Size() const { return nSize; }
};
struct Array
{
    Span_1401F6E50 tSpan;                   // 0x00
    unsigned long long capacity;            // 0x10  top bit: storage not owned
};
void sub_00000001401F6D30(Array* pBytes, unsigned long long nCapacity);   // 0x00000001401F6D30

struct Holder_1401F6E50
{
    char unk0x00[0x10];
    Array tBytes;                           // 0x10
};

struct Owner_1401F6E50
{
    void* p00;
    Holder_1401F6E50* pHolder;              // 0x08
};

inline void PushBack_1401F6E50(Array* pBytes, const char& cValue)
{
    unsigned long long nIndex = &cValue - pBytes->tSpan.Data();
    if (pBytes->tSpan.Size() == (pBytes->capacity & 0x7FFFFFFFFFFFFFFF))
        sub_00000001401F6D30(pBytes, (pBytes->capacity & 0x7FFFFFFFFFFFFFFF) + 1);
    if (nIndex < pBytes->tSpan.Size())
        pBytes->tSpan.Data()[pBytes->tSpan.Size()] = pBytes->tSpan.Data()[nIndex];
    else
        pBytes->tSpan.Data()[pBytes->tSpan.Size()] = cValue;
    ++pBytes->tSpan.nSize;
}

// Appends one byte to the owner's growable byte array; the value may live inside the array itself.
// 0x00000001401F6E50
void sub_00000001401F6E50(Owner_1401F6E50* pOwner, const char* pSource, unsigned long long nSlot)
// iblis: the third argument's home slot holds the copied byte; it is passed as a full register
{
    Holder_1401F6E50* pHolder = pOwner->pHolder;
    char* pValue = (char*)&nSlot;
    *pValue = *pSource;
    PushBack_1401F6E50(&pHolder->tBytes, *pValue);
}
