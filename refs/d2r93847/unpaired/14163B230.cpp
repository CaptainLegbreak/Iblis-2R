// D2R-only: looks an entry up by the key at pBase + nOffset and returns its value. Written from the disassembly.

#pragma pack(push, 4)
struct Unk_14163B230_Entry
{
    void* pValue;          // +0x00
    char _unk0x08[0x28];
};

struct Unk_14163B230
{
    char _unk0x00[0x2C];
    Unk_14163B230_Entry aEntries[1];   // +0x2C
};
#pragma pack(pop)

int sub_000000014163B790(Unk_14163B230* pThis, const char* pKey, void* pArg);   // 0x000000014163B790

// 0x000000014163B230
void* sub_000000014163B230(Unk_14163B230* pThis, const char* pBase, unsigned long long nOffset, void* pArg)
{
    const int nIndex = sub_000000014163B790(pThis, pBase + nOffset, pArg);
    return pThis->aEntries[nIndex].pValue;
}
