// Sort predicate: true when the first entry's name orders before the second's.

struct sub_000000014150ED80_Info
{
    char _unk0x00[0x18];
    const char* szName;                              // +0x18
};

struct sub_000000014150ED80_Entry
{
    void* pUnknown;                                  // +0x00
    sub_000000014150ED80_Info* pInfo;                // +0x08
};

int sub_00000001412277D0(const char* szString1, const char* szString2);   // 0x00000001412277D0

// 0x000000014150ED80
bool sub_000000014150ED80(const sub_000000014150ED80_Entry* pLeft, const sub_000000014150ED80_Entry* pRight)
{
    const char* szRight = pRight->pInfo->szName;
    const char* szLeft = pLeft->pInfo->szName;
    return sub_00000001412277D0(szLeft, szRight) < 0;
}
