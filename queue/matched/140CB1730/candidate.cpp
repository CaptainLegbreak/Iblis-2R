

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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_14005CEC0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

void sub_000000014005CEC0(String_14005CEC0* pString, unsigned long long nRequired);   // 0x000000014005CEC0
struct String_140035890;
String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

// A formatted string: data, size and capacity, with the top bit set when the storage is not owned.
struct Text_140CB1730
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    char aBuffer[0x108];                        // 0x18

    ~Text_140CB1730()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};

Text_140CB1730 sub_00000001401AAD70(bool bValue, const void* pArgs, int nCount, int nFlags, const char* pSuffix);   // 0x00000001401AAD70

static __forceinline void AppendText_140CB1730(String_14005CEC0* pOut, const Text_140CB1730& tText)
{
    sub_000000014005F130((String_140035890*)pOut, (const char*)tText.pData, tText.nSize);
}

// When the flag is set, appends its text and a line break to the output.
// 0x0000000140CB1730
void sub_0000000140CB1730(void* pThis, bool bValue, String_14005CEC0* pOut)
{
    if (!bValue)
        return;
    bool bArg = bValue;
    AppendText_140CB1730(pOut, sub_00000001401AAD70(bValue, &bArg, 1, 0, g_00000001415F6C40));
    unsigned long long nSize = pOut->nSize + 1;
    sub_000000014005CEC0(pOut, nSize);
    pOut->pData[pOut->nSize] = '\n';
    pOut->pData[nSize] = 0;
    pOut->nSize = nSize;
}
