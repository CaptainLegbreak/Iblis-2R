struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct TextRef_140156D70
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct Text_140156D70
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18
    bool bOwned;                            // 0x28

    ~Text_140156D70()
    {
        if (bOwned && nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Result_140156D70;
void sub_0000000140118C00(Text_140156D70* pText, Result_140156D70* pOut);   // 0x0000000140118C00

// Copies the text into an owned string and converts it into the result.
// 0x0000000140156D70
Result_140156D70* sub_0000000140156D70(Result_140156D70* pOut, const TextRef_140156D70* pRef)
{
    Text_140156D70 tText;
    tText.bOwned = true;
    sub_000000014005CDB0((String_1400357E0*)&tText, (const char*)pRef->pData, pRef->nSize);
    sub_0000000140118C00(&tText, pOut);
    return pOut;
}
