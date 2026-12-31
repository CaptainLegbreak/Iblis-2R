
// 0x140B4BD10's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_140B4BD10 {
extern const char g_00000001415C32E8[];   // 0x00000001415C32E8

// Writes bytes as lower-case hex text (an empty text when they do not fit) and returns the length that all of them need.
// 0x0000000140B4BD10
static __declspec(noinline) long long sub_0000000140B4BD10(char* szOut, unsigned long long nCapacity, const unsigned char* pSource, unsigned long long nSize)
{
    unsigned long long nNeeded = nSize * 2;
    if (szOut && nCapacity)
    {
        char* pOut = szOut;
        char* const pEnd = szOut + nCapacity - 1;
        long long i = 0;
        while (pOut < pEnd)
        {
            if (i >= nSize || pEnd - pOut < 2)
                break;
            *pOut++ = g_00000001415C32E8[pSource[i] >> 4];
            *pOut++ = g_00000001415C32E8[pSource[i] & 0xF];
            ++i;
        }
        if (pOut != szOut + nNeeded)
            *szOut = 0;
        else
            *pOut = 0;
    }
    return nNeeded;
}
}
extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Adapter_140AB60C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

// noalias (non-original): link-time code generation knew that this callee leaves the caller's locals and fields alone.
__declspec(noalias) Adapter_140AB60C0* sub_0000000140AB60C0();   // 0x0000000140AB60C0
// iblis: differs the hooks object is under the type this unit uses it as
__forceinline long long call_140B4BD10(char* a0, unsigned long long a1, const unsigned char* a2, unsigned long long a3) { return (long long)callee_140B4BD10::sub_0000000140B4BD10(a0, a1, a2, a3); }
void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);   // 0x0000000140B57020

// One entry of the encoding header's size table.
struct SizeEntry_140ABE140
{
    unsigned int nCount;                    // 0x00
    unsigned int nSize;                     // 0x04
    char unk0x08[0x18 - 0x08];
};

struct Encoding_140ABE140
{
    char unk0x00[0x68];
    int nFormat;                            // 0x68
    unsigned char aKey[0x10];               // 0x6C
    unsigned int nDefaultSize;              // 0x7C
    const char* szHeader;                   // 0x80
};

unsigned char sub_0000000140AD1C50(int nFormat, const char* pBegin, const char* pEnd, SizeEntry_140ABE140** ppEntries, unsigned int* pnEntries);   // 0x0000000140AD1C50
void sub_0000000140ABE2B0(Encoding_140ABE140* pThis, unsigned int nSize);   // 0x0000000140ABE2B0

// Works out how much of the encoding file to read for its header: from the header spec when there is one (fails when
// it cannot be parsed or adds up to more than 16 MB), else at most 4 KB.
// 0x0000000140ABE140
unsigned char sub_0000000140ABE140(Encoding_140ABE140* pThis)
{
    unsigned int nSize;
    const char* szHeader = pThis->szHeader;
    if (szHeader && *szHeader)
    {
        SizeEntry_140ABE140* pEntries = nullptr;
        unsigned int nEntries = 0;
        unsigned char nError = sub_0000000140AD1C50(pThis->nFormat, szHeader, szHeader + strlen(szHeader), &pEntries, &nEntries);
        if (!nError)
        {
            SizeEntry_140ABE140* pTable = pEntries;
            unsigned int nTotal = 0;
            unsigned int nCount = nEntries;
            for (unsigned int i = 0; i < nCount; ++i)
            {
                if (pTable[i].nCount > 0)
                    nTotal += pTable[i].nSize;
            }
            if (nTotal > 0xFFFFFF)
            {
                sub_0000000140AB60C0()->Free(pTable);
                nError = 3;
            }
            else
            {
                nSize = nTotal * 24 + 12;
                sub_0000000140AB60C0()->Free(pTable);
            }
        }

        if (nError)
        {
            char szKey[0x21];
            call_140B4BD10(szKey, 0x21, pThis->aKey, 0x10);
            sub_0000000140B57020("tact", 4, "<>", 0, "Failed to extract encoding header size for key: %s", szKey);
            return nError;
        }
    }
    else
    {
        nSize = pThis->nDefaultSize < 0x1000 ? pThis->nDefaultSize : 0x1000;
    }

    sub_0000000140ABE2B0(pThis, nSize);
    return 0;
}
