// 0x0000000140BAD9C0

struct Target_140BAD9C0
{
    char pad00[0x330];
    int n330;                               // 0x330
};

struct Entry_140BAD9C0
{
    int nId;                                // 0x00
    int pad04[3];                           // 0x04
    unsigned char nFlag;                    // 0x10
    char pad11[3];                          // 0x11
};

struct Settings_077F30
{
    char pad00[0x80];
    Entry_140BAD9C0* pEntries;              // 0x80
    unsigned long long nCount;              // 0x88
};

extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
void sub_0000000140BAE220(Entry_140BAD9C0* pEnd, int nValue, unsigned char bFound, int nExtra);   // 0x0000000140BAE220

inline unsigned char HasFlag_140BAD9C0(Entry_140BAD9C0* pBegin, Entry_140BAD9C0* pEnd)
{
    for (Entry_140BAD9C0* p = pBegin; p != pEnd; ++p)
    {
        if (p->nFlag == 1)
            return 1;
    }
    return 0;
}

// 0x0000000140BAD9C0
void sub_0000000140BAD9C0(void* pTarget, int nValue, bool bFlag)
{
    int nClamped = nValue;
    if (nClamped < 0)
        nClamped = 0;
    else if (nClamped > 4)
        nClamped = 4;
    reinterpret_cast<Target_140BAD9C0*>(pTarget)->n330 = nClamped;
    if (!bFlag || !nClamped)
        return;
    Settings_077F30* pSettings = g_0000000141D22448;
    Entry_140BAD9C0* pBegin = pSettings->pEntries;
    Entry_140BAD9C0* pEnd = pBegin + pSettings->nCount;
    sub_0000000140BAE220(pEnd, nClamped, HasFlag_140BAD9C0(pBegin, pEnd), 0);
}
