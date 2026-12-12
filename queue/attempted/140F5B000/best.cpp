struct String_140F5B000
{
    char pad0[0x10];
    int nCapacity;           // 0x10
    char pad14[0x20 - 0x14];
    union
    {
        char szInline[8];    // 0x20
        char* pHeap;         // 0x20
    };
};

struct Object_140F5B000
{
    char pad0[0x14];
    unsigned short wFlags;   // 0x14
    char pad16[0x50 - 0x16];
    String_140F5B000* pName;        // 0x50
    char pad58[0x114 - 0x58];
    struct Target_140F5B000
    {
        void Set(const char* szText, int nFlags);   // 0x00000001407E6720
    } tTarget;              // 0x114
};


// 0x0000000140F5B000
bool sub_0000000140F5B000(Object_140F5B000* pObject)
{
    pObject->wFlags &= ~8;
    String_140F5B000* pName = pObject->pName;
    const char* szText;
    if (pName)
        szText = pName->nCapacity >= 0 ? pName->szInline : pName->pHeap;
    else
        szText = nullptr;
    pObject->tTarget.Set(szText, 0);
    return true;
}
