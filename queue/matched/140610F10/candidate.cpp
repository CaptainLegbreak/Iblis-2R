struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct sub_0000000140610F10Strc
{
    char pad0[0x558];
    const char* pData;
    unsigned long long nSize;
};

// 0x0000000140610F10
void* sub_0000000140610F10(sub_0000000140610F10Strc* p, void* pString)
{
    sub_000000014005CDB0((String_1400357E0*)pString, (const char*)p->pData, p->nSize);
    return pString;
}
