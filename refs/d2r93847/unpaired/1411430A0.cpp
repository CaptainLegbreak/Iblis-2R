// Equality of two held byte strings: same object, or same length (+0x08) and same bytes. Written from the
// disassembly.

extern "C" int __cdecl memcmp(const void* pFirst, const void* pSecond, unsigned long long nSize);

struct sub_00000001411430A0_String
{
    unsigned char aData[0x8];                        // +0x00
    unsigned int nLength;                            // +0x08
};

// 0x00000001411430A0
bool sub_00000001411430A0(sub_00000001411430A0_String* const* ppFirst, sub_00000001411430A0_String* const* ppSecond)
{
    sub_00000001411430A0_String* pFirst = *ppFirst;
    sub_00000001411430A0_String* pSecond = *ppSecond;
    return pFirst == pSecond || (pFirst->nLength == pSecond->nLength && memcmp(pFirst, pSecond, pFirst->nLength) == 0);
}
