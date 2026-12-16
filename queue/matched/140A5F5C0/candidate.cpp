struct Info_140A5F5C0
{
    char aUnknown00[0xB0];
    const char* szName;                     // 0xB0
    unsigned int nValue;                    // 0xB8
};

struct Entry_140A5F5C0
{
    char aUnknown00[0x40];
    Info_140A5F5C0* pInfo;                  // 0x40
};

typedef void (*Emit_140A5F5C0)(int nColumn, const char* szText);

int sub_00000001400BCC00(char* szBuffer, const char* szFormat, ...);   // 0x00000001400BCC00

// Emits an entry's name and its number as two columns.
// 0x0000000140A5F5C0
void sub_0000000140A5F5C0(Emit_140A5F5C0 pfnEmit, Entry_140A5F5C0* pEntry)
{
    pfnEmit(1, pEntry->pInfo->szName);
    char szNumber[32];
    sub_00000001400BCC00(szNumber, "%u", pEntry->pInfo->nValue);
    pfnEmit(2, szNumber);
}
