// Reads a widget's settings from its property table: when the first switch is on, a 16-byte value's first half, a small
// number and a second switch; then the last switch.
template<class T> __forceinline T ReadOnce(const T& r) { const T n = r; for (int nOnce = 1; nOnce; --nOnce) {} return n; }
template<class T> __forceinline T Snapshot(const T& v) { T r = v; const T& q = r; return q; }
struct Value_14093B970
{
    int nValue;                             // 0x00
    char aData[12];                         // 0x04
};
struct Entry_14093B970
{
    unsigned int nKey;                      // 0x00
    Value_14093B970 tValue;                 // 0x04
    char unk0x14[0x28 - 0x14];
};
struct Table_14093B970
{
    char unk0x00[0x30];
    Entry_14093B970* pEntries;              // 0x30
    unsigned int nCount;                    // 0x38
};

// 0x000000014093B970
__declspec(noinline) static int sub_000000014093B970(const Table_14093B970* pTable, unsigned int nKey)
{
    const Entry_14093B970* pFound = 0;
    for (unsigned int i = 0; i < pTable->nCount; ++i)
    {
        if (nKey == pTable->pEntries[i].nKey)
        {
            pFound = &pTable->pEntries[i];
            break;
        }
    }
    Value_14093B970 tValue = pFound ? pFound->tValue : Value_14093B970();
    return tValue.nValue;
}

extern unsigned int g_0000000141DCBCF4;   // 0x0000000141DCBCF4
extern unsigned int g_0000000141DCBC9C;   // 0x0000000141DCBC9C
extern unsigned int g_0000000141DCBB90;   // 0x0000000141DCBB90
extern unsigned int g_0000000141D64188;   // 0x0000000141D64188
extern unsigned int g_0000000141DCBC2C;   // 0x0000000141DCBC2C

static __forceinline const Entry_14093B970* Find(const Table_14093B970* pTable, const unsigned int& nKeyRef)
{
    struct Key { unsigned int n; };
    Key tKey;
    tKey.n = nKeyRef;
    const Entry_14093B970* pFound = 0;
    for (unsigned int i = 0; i < pTable->nCount; ++i)
    {
        if (tKey.n == pTable->pEntries[i].nKey)
        {
            pFound = &pTable->pEntries[i];
            break;
        }
    }
    return pFound;
}
static __forceinline bool GetBool(const Table_14093B970* pTable, const unsigned int& nKeyRef)
{
    const Entry_14093B970* pFound = Find(pTable, nKeyRef);
    return pFound && *(const bool*)&pFound->tValue;
}
static __forceinline Value_14093B970 GetValue(const Table_14093B970* pTable, const unsigned int& nKeyRef)
{
    const Entry_14093B970* pFound = Find(pTable, nKeyRef);
    return pFound ? pFound->tValue : Value_14093B970();
}
static __forceinline unsigned char GetByte(const Table_14093B970* const& pTable, const unsigned int& nKey)
{
    const Table_14093B970* p = pTable;
    return (unsigned char)sub_000000014093B970(p, nKey);
}
#pragma pack(push, 4)
struct Widget_14094AAB0
{
    char unk0x000[0x118];
    unsigned short wFlags;                  // 0x118
    char unk0x11A[0x6A];
    unsigned long long n184;                // 0x184
    unsigned char b18C;                     // 0x18C
    bool b18D;                              // 0x18D
};
#pragma pack(pop)
struct Source_14094AAB0
{
    char unk0x00[0x20];
    const Table_14093B970* pTable;          // 0x20
};

// 0x000000014094AAB0
void sub_000000014094AAB0(Widget_14094AAB0* pWidget, const Source_14094AAB0* pSource)
{
    if (GetBool(pSource->pTable, g_0000000141DCBCF4))
    {
        pWidget->wFlags |= 4;
        const Value_14093B970 tValue = GetValue(pSource->pTable, g_0000000141DCBC9C);
        struct Half { char a[8]; };
        (Half&)pWidget->n184 = (const Half&)tValue;
        pWidget->b18C = (unsigned char)sub_000000014093B970(pSource->pTable, g_0000000141DCBB90);
        pWidget->b18D = GetBool(pSource->pTable, g_0000000141D64188);
    }
    if (GetBool(pSource->pTable, g_0000000141DCBC2C))
        pWidget->wFlags |= 2;
}
