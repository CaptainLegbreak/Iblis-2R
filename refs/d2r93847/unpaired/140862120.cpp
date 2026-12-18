// Builds a keyed string (the key from +0x00, a blz string from the pointer/length at +0x08/+0x10, 0x140076190) and
// hands it to 0x14085D590 on the object with the flag set. Written from the disassembly.

typedef unsigned long long Size;

struct BlzString
{
    char* szData;                                    // +0x00
    Size nLength;                                    // +0x08
    Size nCapacity;                                  // +0x10
    struct { void* p0; void* p1; } aBuffer;          // +0x18 (the inline buffer)

    void Assign(const char* szString, Size nLength);   // 0x0000000140076190
    // iblis: differs blz::string's (pointer, length) construction; the tree declares it with untyped arguments
};

struct sub_0000000140862120_Source
{
    int nKey;                                        // +0x00
    const char* szText;                              // +0x08
    Size nLength;                                    // +0x10
};

struct sub_0000000140862120_Entry
{
    int nKey;                                        // +0x00
    BlzString tText;                                 // +0x08
};

void sub_000000014085D590(void* pObject, sub_0000000140862120_Entry* pEntry, bool bFlag);   // 0x000000014085D590

// 0x0000000140862120
void sub_0000000140862120(void* pObject, const sub_0000000140862120_Source* pSource)
{
    sub_0000000140862120_Entry tEntry;
    tEntry.nKey = pSource->nKey;
    tEntry.tText.Assign(pSource->szText, pSource->nLength);
    sub_000000014085D590(pObject, &tEntry, true);
}
