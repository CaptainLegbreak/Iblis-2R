// Reads a widget's settings from its property table: when the first switch is on, a 16-byte value's first half, a small
// number and a second switch; then the last switch.
template<class T> __forceinline T ReadOnce(const T& r) { const T n = r; for (int nOnce = 1; nOnce; --nOnce) {} return n; }
template<class T> __forceinline T Snapshot(const T& v) { T r = v; const T& q = r; return q; }
struct Value_1409AE5C0
{
    int nValue;                             // 0x00
    char aData[12];                         // 0x04
};
struct Entry_1409AE5C0
{
    unsigned int nKey;                      // 0x00
    Value_1409AE5C0 tValue;                 // 0x04
    char unk0x14[0x28 - 0x14];
};
struct Table_1409AE5C0
{
    char unk0x00[0x30];
    Entry_1409AE5C0* pEntries;              // 0x30
    unsigned int nCount;                    // 0x38
};

// 0x00000001409AE5C0
__declspec(noinline) static int sub_00000001409AE5C0(const Table_1409AE5C0* pTable, unsigned int nKey)
{
    const Entry_1409AE5C0* pFound = 0;
    for (unsigned int i = 0; i < pTable->nCount; ++i)
    {
        if (nKey == pTable->pEntries[i].nKey)
        {
            pFound = &pTable->pEntries[i];
            break;
        }
    }
    Value_1409AE5C0 tValue = pFound ? pFound->tValue : Value_1409AE5C0();
    return tValue.nValue;
}

extern unsigned int g_0000000141EBB0C8;   // 0x0000000141EBB0C8
extern unsigned int g_0000000141EBB070;   // 0x0000000141EBB070
extern unsigned int g_0000000141EBAF64;   // 0x0000000141EBAF64
extern unsigned int g_0000000141E53438;   // 0x0000000141E53438
extern unsigned int g_0000000141EBB000;   // 0x0000000141EBB000

static __forceinline const Entry_1409AE5C0* Find(const Table_1409AE5C0* pTable, const unsigned int& nKeyRef)
{
    struct Key { unsigned int n; };
    Key tKey;
    tKey.n = nKeyRef;
    const Entry_1409AE5C0* pFound = 0;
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
static __forceinline bool GetBool(const Table_1409AE5C0* pTable, const unsigned int& nKeyRef)
{
    const Entry_1409AE5C0* pFound = Find(pTable, nKeyRef);
    return pFound && *(const bool*)&pFound->tValue;
}
static __forceinline Value_1409AE5C0 GetValue(const Table_1409AE5C0* pTable, const unsigned int& nKeyRef)
{
    const Entry_1409AE5C0* pFound = Find(pTable, nKeyRef);
    return pFound ? pFound->tValue : Value_1409AE5C0();
}
static __forceinline unsigned char GetByte(const Table_1409AE5C0* const& pTable, const unsigned int& nKey)
{
    const Table_1409AE5C0* p = pTable;
    return (unsigned char)sub_00000001409AE5C0(p, nKey);
}
#pragma pack(push, 4)
struct Widget_1409BD700
{
    char unk0x000[0x118];
    unsigned short wFlags;                  // 0x118
    char unk0x11A[0x6A];
    unsigned long long n184;                // 0x184
    unsigned char b18C;                     // 0x18C
    bool b18D;                              // 0x18D
};
#pragma pack(pop)
struct Source_1409BD700
{
    char unk0x00[0x20];
    const Table_1409AE5C0* pTable;          // 0x20
};

// 0x00000001409BD700
void sub_00000001409BD700(Widget_1409BD700* pWidget, const Source_1409BD700* pSource)
{
    if (GetBool(pSource->pTable, g_0000000141EBB0C8))
    {
        pWidget->wFlags |= 4;
        const Value_1409AE5C0 tValue = GetValue(pSource->pTable, g_0000000141EBB070);
        struct Half { char a[8]; };
        (Half&)pWidget->n184 = (const Half&)tValue;
        pWidget->b18C = (unsigned char)sub_00000001409AE5C0(pSource->pTable, g_0000000141EBAF64);
        pWidget->b18D = GetBool(pSource->pTable, g_0000000141E53438);
    }
    if (GetBool(pSource->pTable, g_0000000141EBB000))
        pWidget->wFlags |= 2;
}
