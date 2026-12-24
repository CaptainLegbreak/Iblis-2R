struct Key_14033AA80
{
    void* p00;                              // 0x00
    const void* pText;                      // 0x08
};
int sub_000000014033A7B0(const void* pLeft, const void* pRight, unsigned long long nLength);   // 0x000000014033A7B0
// iblis: differs this unit's own view of the types; same registers and sizes

// Whether a text of the given length equals the key's fixed-length one.
// 0x000000014033AA80
bool sub_000000014033AA80(const Key_14033AA80* pKey, unsigned short nLength, const void* pText)
{
    const unsigned short nWanted = 0x201;
    return nLength == nWanted && sub_000000014033A7B0(pText, pKey->pText, nWanted) == 0;
}
