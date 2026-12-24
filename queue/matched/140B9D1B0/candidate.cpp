struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140b3ac60
struct String_1400357E0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength); // 0x000000014005cdb0
struct String_140B9D1B0
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;
    char aBuffer[0x10];
    bool bOwned;
};
struct Text_140156D70
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;
    char aBuffer[0x10];
    bool bOwned;
    ~Text_140156D70()
    {
        if (bOwned && nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory); // 0x0000000140b3ac60
        }
    }
};
struct Result_140156D70;
void sub_0000000140118C00(Text_140156D70* pText, Result_140156D70* pOut); // 0x0000000140118c00

// 0x0000000140B9D1B0
Result_140156D70* sub_0000000140B9D1B0(Result_140156D70* pOut, String_140B9D1B0* pString)
{
    Text_140156D70 tText;
    tText.bOwned = pString->bOwned;
    if (pString->bOwned)
    {
        if (pString->nCapacity >= 0)
        {
            tText.pData = pString->pData;
            tText.nSize = pString->nSize;
            tText.nCapacity = pString->nCapacity & 0x7FFFFFFFFFFFFFFF;
            pString->nSize = 0;
            pString->pData = pString->aBuffer;
            pString->nCapacity = (long long)0x800000000000000F;
            pString->pData[0] = 0;
        }
        else
        {
            sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(&tText), pString->pData, pString->nSize); // 0x000000014005cdb0
        }
    }
    sub_0000000140118C00(&tText, pOut); // 0x0000000140118c00
    return pOut;
}
