// Extends the string's length (+0x10) over the characters written past it, up to the terminator.

extern "C" size_t __cdecl strlen(const char* szString);

struct sub_0000000141229A90_String
{
    char* pData;                                     // +0x00
    char _unk0x08[0x8];
    size_t nLength;                                  // +0x10
};

// 0x0000000141229A90
void sub_0000000141229A90(sub_0000000141229A90_String* pString)
{
    pString->nLength += strlen(pString->pData + pString->nLength);
}
