struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140bb4bd0
struct String_140035890
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength); // 0x000000014005cda0
struct String_140C17E80
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;
    char aBuffer[0x10];
    bool bOwned;
};
struct Text_14008DF30
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;
    char aBuffer[0x10];
    bool bOwned;
    ~Text_14008DF30()
    {
        if (bOwned && nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory); // 0x0000000140bb4bd0
        }
    }
};
struct Result_14008DF30;
void sub_000000014008DCB0(Text_14008DF30* pText, Result_14008DF30* pOut); // 0x000000014008dcb0

// 0x0000000140C17E80
Result_14008DF30* sub_0000000140C17E80(Result_14008DF30* pOut, String_140C17E80* pString)
{
    Text_14008DF30 tText;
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
            sub_000000014005CDA0(reinterpret_cast<String_140035890*>(&tText), pString->pData, pString->nSize); // 0x000000014005cda0
        }
    }
    sub_000000014008DCB0(&tText, pOut); // 0x000000014008dcb0
    return pOut;
}
