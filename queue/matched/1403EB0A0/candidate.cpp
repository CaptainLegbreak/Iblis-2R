struct Key_1403EB0A0
{
    void* p00;                              // 0x00
    const void* pText;                      // 0x08
};
int sub_000000014033A7B0(const void* pLeft, const void* pRight, unsigned long long nLength);   // 0x000000014033A7B0
// iblis: differs this unit's own view of the types; same registers and sizes

// Whether a text of the given length equals the key's fixed-length one.
// 0x00000001403EB0A0
bool sub_00000001403EB0A0(const Key_1403EB0A0* pKey, unsigned short nLength, const void* pText)
{
    const unsigned short nWanted = 0xF5;
    return nLength == nWanted && sub_000000014033A7B0(pText, pKey->pText, nWanted) == 0;
}
