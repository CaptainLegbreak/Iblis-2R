// Copies the callable into the storage at pDest (placement copy construction): sets the base vtable 0x141CB8D50,
// move-constructs the string at +0x08 (BlzString, 0x140075E00), then the final vtable 0x141DF0B18. Written from the disassembly as a plain
// function.

struct BlzString
{
    BlzString(BlzString&& tOther);   // 0x0000000140075E00
    void* pData;
};

struct sub_0000000140D5F100_Object
{
    const void* pVtable;                             // +0x00
    BlzString tString;                               // +0x08
};

extern const void* const g_0000000141CB8D50;   // 0x0000000141CB8D50
extern const void* const g_0000000141DF0B18;   // 0x0000000141DF0B18

// 0x0000000140D5F100
sub_0000000140D5F100_Object* sub_0000000140D5F100(sub_0000000140D5F100_Object* pSource, sub_0000000140D5F100_Object* pDest)
{
    pDest->pVtable = &g_0000000141CB8D50;
    pDest->tString.BlzString::BlzString(static_cast<BlzString&&>(pSource->tString));   // non-original: MSVC explicit constructor call standing for the placement construction
    pDest->pVtable = &g_0000000141DF0B18;
    return pDest;
}
