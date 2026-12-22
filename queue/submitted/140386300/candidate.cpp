struct Key_140386300
{
    void* p00;                              // 0x00
    const void* pText;                      // 0x08
};
int sub_0000000140386030(const void* pLeft, const void* pRight, unsigned long long nLength);   // 0x0000000140386030
// iblis: differs this unit's own view of the types; same registers and sizes

// Whether a text of the given length equals the key's fixed-length one.
// 0x0000000140386300
bool sub_0000000140386300(const Key_140386300* pKey, unsigned short nLength, const void* pText)
{
    const unsigned short nWanted = 0x201;
    return nLength == nWanted && sub_0000000140386030(pText, pKey->pText, nWanted) == 0;
}
