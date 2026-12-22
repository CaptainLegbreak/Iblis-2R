struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct TextRef_14008DF30
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct Text_14008DF30
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18
    bool bOwned;                            // 0x28

    ~Text_14008DF30()
    {
        if (bOwned && nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Result_14008DF30;
void sub_000000014008DCB0(Text_14008DF30* pText, Result_14008DF30* pOut);   // 0x000000014008DCB0

// Copies the text into an owned string and converts it into the result.
// 0x000000014008DF30
Result_14008DF30* sub_000000014008DF30(Result_14008DF30* pOut, const TextRef_14008DF30* pRef)
{
    Text_14008DF30 tText;
    tText.bOwned = true;
    sub_000000014005CDA0((String_140035890*)&tText, (const char*)pRef->pData, pRef->nSize);
    sub_000000014008DCB0(&tText, pOut);
    return pOut;
}
