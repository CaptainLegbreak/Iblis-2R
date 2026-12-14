// Appends one byte to the owner's growable byte array; the value may live inside the array itself.
struct Bytes_14023BE40
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: storage not owned
};
void sub_000000014023BD20(Bytes_14023BE40* pBytes, unsigned long long nCapacity);   // 0x000000014023BD20

struct Holder_14023BE40
{
    char unk0x00[0x10];
    Bytes_14023BE40 tBytes;                 // 0x10
};

struct Owner_14023BE40
{
    void* p00;
    Holder_14023BE40* pHolder;              // 0x08
};

inline void PushBack_14023BE40(Bytes_14023BE40* pBytes, const char& cValue)
{
    unsigned long long nIndex = &cValue - pBytes->pData;
    if (pBytes->nSize == (pBytes->nCapacity & 0x7FFFFFFFFFFFFFFF))
        sub_000000014023BD20(pBytes, (pBytes->nCapacity & 0x7FFFFFFFFFFFFFFF) + 1);
    if (nIndex < pBytes->nSize)
        pBytes->pData[pBytes->nSize] = pBytes->pData[nIndex];
    else
        pBytes->pData[pBytes->nSize] = cValue;
    ++pBytes->nSize;
}

// 0x000000014023BE40
void sub_000000014023BE40(Owner_14023BE40* pOwner, const char* pSource, unsigned long long nSlot)
// iblis: the third argument's home slot holds the copied byte; it is passed as a full register
{
    Holder_14023BE40* pHolder = pOwner->pHolder;
    char* pValue = (char*)&nSlot;
    *pValue = *pSource;
    PushBack_14023BE40(&pHolder->tBytes, *pValue);
}
