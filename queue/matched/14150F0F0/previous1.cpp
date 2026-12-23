// 0x000000014150F0F0  join the two names of an entry as "first.second"
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    static void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern const char g_0000000141718E18[];   // 0x0000000141718E18

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_14132C9A0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_14132C9A0(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_14132C9A0(const Text_14132C9A0& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    __forceinline Text_14132C9A0(Text_14132C9A0&& other)
    {
        if (!other.bNotOwned)
        {
            pData = other.pData;
            bNotOwned = 0;
            nSize = other.nSize;
            nCapacity = other.nCapacity;
            other.pData = other.aBuffer;
            other.nSize = 0;
            other.nCapacity = 15;
            other.bNotOwned = 1;
    // Non-original, no code: one more use, which settles the order in which the registers are given out.
    if (nSize) { _ReadWriteBarrier(); }

            other.aBuffer[0] = 0;
        }
        else
        {
            String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize);
        }
    }
    __forceinline ~Text_14132C9A0()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
    __forceinline Text_14132C9A0& Append(const char* pText, unsigned long long nLength) { return *(Text_14132C9A0*)sub_000000014005F130((String_140035890*)this, pText, nLength); }
    static String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130
};

struct Names_14150F0F0
{
    Text_14132C9A0 tFirst;                  // 0x00
    Text_14132C9A0 tSecond;                 // 0x28
};

// 0x000000014150F0F0
Text_14132C9A0 sub_000000014150F0F0(const Names_14150F0F0* pNames)
{
    Text_14132C9A0 tJoined = Text_14132C9A0(pNames->tFirst.pData, pNames->tFirst.nSize).Append(g_0000000141718E18, 1);
    return static_cast<Text_14132C9A0&&>(tJoined.Append(pNames->tSecond.pData, pNames->tSecond.nSize));
}
