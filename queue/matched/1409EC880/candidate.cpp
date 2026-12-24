struct Info_1409EC880
{
    char aUnknown00[0xB0];
    const char* szName;                     // 0xB0
    unsigned int nValue;                    // 0xB8
};

struct Entry_1409EC880
{
    char aUnknown00[0x40];
    Info_1409EC880* pInfo;                  // 0x40
};

typedef void (*Emit_1409EC880)(int nColumn, const char* szText);

int sub_00000001400A5C90(char* szBuffer, const char* szFormat, ...);   // 0x00000001400A5C90

// Emits an entry's name and its number as two columns.
// 0x00000001409EC880
void sub_00000001409EC880(Emit_1409EC880 pfnEmit, Entry_1409EC880* pEntry)
{
    pfnEmit(1, pEntry->pInfo->szName);
    char szNumber[32];
    sub_00000001400A5C90(szNumber, "%u", pEntry->pInfo->nValue);
    pfnEmit(2, szNumber);
}
