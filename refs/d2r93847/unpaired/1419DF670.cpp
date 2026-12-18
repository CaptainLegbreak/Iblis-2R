// D2R-only: returns a string, by value, built from the text the member at +8 gives. Written from the disassembly.

using Size = unsigned long long;

struct Unk_1419DF670_Range
{
    const char* szString;   // +0x00
    Size nLength;           // +0x08
};

struct Unk_1419DF670_String
{
    char _unk0x00[0x20];

    Unk_1419DF670_String(const char* szString, Size nLength)
    {
        Assign(szString, nLength);
    }

    void Assign(const char* szString, Size nLength);   // 0x0000000140076190
};

Unk_1419DF670_Range* sub_00000001419BC2F0(void* pMember);   // 0x00000001419BC2F0

struct Unk_1419DF670
{
    void* pVtable;        // +0x00
    char tMember[8];      // +0x08

    Unk_1419DF670_String sub_00000001419DF670();
};

// 0x00000001419DF670
Unk_1419DF670_String Unk_1419DF670::sub_00000001419DF670()
{
    const Unk_1419DF670_Range* pRange = sub_00000001419BC2F0(tMember);
    return Unk_1419DF670_String(pRange->szString, pRange->nLength);
}
