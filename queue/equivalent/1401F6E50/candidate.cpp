// Appends one byte to the owner's growable byte array; the value may live inside the array itself.
struct Bytes_1401F6E50
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: storage not owned
};
void sub_00000001401F6D30(Bytes_1401F6E50* pBytes, unsigned long long nCapacity);   // 0x00000001401F6D30

struct Holder_1401F6E50
{
    char unk0x00[0x10];
    Bytes_1401F6E50 tBytes;                 // 0x10
};

struct Owner_1401F6E50
{
    void* p00;
    Holder_1401F6E50* pHolder;              // 0x08
};

inline void PushBack_1401F6E50(Bytes_1401F6E50* pBytes, const char& cValue)
{
    unsigned long long nIndex = &cValue - pBytes->pData;
    if (pBytes->nSize == (pBytes->nCapacity & 0x7FFFFFFFFFFFFFFF))
        sub_00000001401F6D30(pBytes, (pBytes->nCapacity & 0x7FFFFFFFFFFFFFFF) + 1);
    if (nIndex < pBytes->nSize)
        pBytes->pData[pBytes->nSize] = pBytes->pData[nIndex];
    else
        pBytes->pData[pBytes->nSize] = cValue;
    ++pBytes->nSize;
}

// 0x00000001401F6E50
void sub_00000001401F6E50(Owner_1401F6E50* pOwner, const char* pSource, unsigned long long nSlot)
// iblis: the third argument's home slot holds the copied byte; it is passed as a full register
{
    Holder_1401F6E50* pHolder = pOwner->pHolder;
    char* pValue = (char*)&nSlot;
    *pValue = *pSource;
    PushBack_1401F6E50(&pHolder->tBytes, *pValue);
}
