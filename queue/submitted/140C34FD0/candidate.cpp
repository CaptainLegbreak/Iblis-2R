struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_14005CEA0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

struct String_1400357E0
{
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};
struct String_1400357E0;

// A formatted string: data, size and capacity, with the top bit set when the storage is not owned.
struct Text_140C34FD0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    char aBuffer[0x108];                        // 0x18

    ~Text_140C34FD0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};

Text_140C34FD0 sub_000000014016D420(unsigned char nValue, const void* pArgs, int nCount, int nFlags, const char* pSuffix);   // 0x000000014016D420

static __forceinline void AppendText_140C34FD0(String_14005CEA0* pOut, const Text_140C34FD0& tText)
{
    ((String_1400357E0*)pOut)->append((const char*)tText.pData, tText.nSize);
}

// When there is a character, appends its text and a line break to the output.
// 0x0000000140C34FD0
void sub_0000000140C34FD0(void* pThis, unsigned int nCharacter, String_14005CEA0* pOut)
{
    if (!nCharacter)
        return;
    unsigned char nArg = (unsigned char)nCharacter;
    AppendText_140C34FD0(pOut, sub_000000014016D420(nArg, &nArg, 1, 0, ""));
    unsigned long long nSize = pOut->nSize + 1;
    ((String_1400357E0*)pOut)->reserve(nSize);
    pOut->pData[pOut->nSize] = '\n';
    pOut->pData[nSize] = 0;
    pOut->nSize = nSize;
}
