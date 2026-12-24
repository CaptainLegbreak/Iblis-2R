extern "C" unsigned long long __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)

extern void* g_000000014165B680[];   // 0x000000014165B680

struct Name_14066C9D0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char szInline[0xA0];                    // 0x18
};
struct Path_14066C9D0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char szInline[0x08];                    // 0x18
};
struct Object_14066C9D0
{
    void** pVtbl;                           // 0x00
    void* aUnk08[13];                       // 0x08
    int nMask;                              // 0x68
    Name_14066C9D0 tName;                   // 0x70
    short nShort;                           // 0x128
    Path_14066C9D0 tPath;                   // 0x130
};
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0

// Constructor: clears the members, sets the mask to 0xFFFFF, starts both strings empty in their inline buffers and
// assigns the name when one is given.
// 0x000000014066C9D0
Object_14066C9D0* sub_000000014066C9D0(Object_14066C9D0* pThis, const char* szName)
{
    pThis->nMask = 0xFFFFF;
    pThis->aUnk08[0] = nullptr;
    pThis->aUnk08[1] = nullptr;
    pThis->pVtbl = g_000000014165B680;
    for (int i = 2; i < 13; ++i)
        pThis->aUnk08[i] = nullptr;
    pThis->tName.pData = pThis->tName.szInline;
    pThis->tName.nSize = 0;
    pThis->tName.pData[0] = '\0';
    pThis->tName.nCapacity = 0x800000000000009Aull;
    pThis->tPath.pData = pThis->tPath.szInline;
    pThis->tPath.nCapacity = 0x8000000000000001ull;
    pThis->nShort = 0;
    pThis->tPath.nSize = 0;
    if (*szName)
        sub_00000001400648B0(&pThis->tName, szName, strlen(szName));
    return pThis;
}
