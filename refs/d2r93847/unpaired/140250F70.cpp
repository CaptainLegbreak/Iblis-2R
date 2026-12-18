// Copies the callable into the storage at pDest (placement copy construction): sets the base vtable 0x141E32768,
// move-constructs the string at +0x08 (BlzString, 0x140075E00), then the final vtable 0x141CE6F08. Written from the disassembly as a plain
// function.

struct BlzString
{
    BlzString(BlzString&& tOther);   // 0x0000000140075E00
    void* pData;
};

struct sub_0000000140250F70_Object
{
    const void* pVtable;                             // +0x00
    BlzString tString;                               // +0x08
};

extern const void* const g_0000000141E32768;   // 0x0000000141E32768
extern const void* const g_0000000141CE6F08;   // 0x0000000141CE6F08

// 0x0000000140250F70
sub_0000000140250F70_Object* sub_0000000140250F70(sub_0000000140250F70_Object* pSource, sub_0000000140250F70_Object* pDest)
{
    pDest->pVtable = &g_0000000141E32768;
    pDest->tString.BlzString::BlzString(static_cast<BlzString&&>(pSource->tString));   // non-original: MSVC explicit constructor call standing for the placement construction
    pDest->pVtable = &g_0000000141CE6F08;
    return pDest;
}
