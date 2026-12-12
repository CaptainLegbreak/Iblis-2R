extern "C" unsigned long long __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)

struct sub_000000014021CD30String
{
    void sub_0000000140069E00(const char* pData, unsigned long long nSize);   // 0x0000000140069E00
};

struct sub_000000014021CD30Strc
{
    char pad0[0x5F8];
    sub_000000014021CD30String name;
};

// 0x000000014021CD30
void sub_000000014021CD30(sub_000000014021CD30Strc* p, const char* szName)
{
    sub_000000014021CD30String* pName = &p->name;
    pName->sub_0000000140069E00(szName, *szName ? strlen(szName) : 0);
}
