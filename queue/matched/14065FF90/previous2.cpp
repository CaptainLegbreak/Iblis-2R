struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130

struct Channel_140C04390;
void sub_0000000140C04390(Channel_140C04390* pThis, void* pOut);   // 0x0000000140C04390
// iblis: differs this is the prototype of 0x140C04390's own definition; the older declaration in 14065A590 names the channel by its first field

// A string with a 64-byte inline buffer.
struct String64_14065FF90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10: top bit set = storage not owned
    char aBuffer[0x40];                     // 0x18
};

struct Settings_14065FF90
{
    char pad00000[0xC3AC0];
    char tChannel[0x18];                    // 0xC3AC0
};

// The current channel's name in brackets, as "[name]".
// 0x000000014065FF90
String_140035890* sub_000000014065FF90(Settings_14065FF90* pSettings, String_140035890* pOut)
{
    String64_14065FF90 tName;
    tName.pData = tName.aBuffer;
    tName.nSize = 0;
    tName.nCapacity = 0x800000000000003Full;
    tName.aBuffer[0] = 0;
    sub_0000000140C04390((Channel_140C04390*)pSettings->tChannel, &tName);
    sub_000000014005CDA0(pOut, "[", 1);
    sub_000000014005F130((String_140035890*)pOut, (const char*)tName.pData, tName.nSize);
    sub_000000014005F130((String_140035890*)pOut, (const char*)((void*)"]"), 1);
    if (!(tName.nCapacity & 0x8000000000000000ull))
    {
        char* p = tName.pData;
        sub_0000000140BB4BD0()->Free(p);
    }
    return pOut;
}
