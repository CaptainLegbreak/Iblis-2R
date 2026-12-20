struct Handler_140D548C0
{
    virtual void Unk00() = 0;
    virtual void Unk08() = 0;
    virtual void Unk10() = 0;
    virtual void Unk18() = 0;
    virtual void Unk20() = 0;
    virtual void Unk28() = 0;
    virtual void Unk30() = 0;
    virtual void Unk38() = 0;
    virtual void Unk40() = 0;
    virtual void Unk48(bool bValue) = 0;    // 0x48
    virtual void Unk50(bool bValue) = 0;    // 0x50
};

struct Table_140D548C0
{
    char unk0x00[0x58];
    void** pEntries;                        // 0x58
    unsigned long long nEntries;            // 0x60
};

struct Source_140D548C0
{
    char unk0x000[0xD8];
    Table_140D548C0* pTable;                // 0xD8
    char unk0x0E0[0x68];
    int nIndex;                             // 0x148
};

struct Settings_140D548C0
{
    char unk0x000[0xDC4];
    int nMode;                              // 0xDC4
};

struct Panel_140D548C0
{
    char unk0x000[0x168];
    Source_140D548C0* pSource;              // 0x168
    Handler_140D548C0* pFirst;              // 0x170
    Handler_140D548C0* pSecond;             // 0x178
    Settings_140D548C0* pSettings;          // 0x180
};

struct sub_0000000140D549A0_Object;
void sub_0000000140D549A0(sub_0000000140D549A0_Object* pThis);   // 0x0000000140D549A0

// Sets the two handlers for mode 1 or mode 0 when the source's entry exists, otherwise clears them.
// 0x0000000140D548C0
void sub_0000000140D548C0(Panel_140D548C0* pThis)
{
    if (pThis->pSettings && pThis->pSource)
    {
        int nIndex = pThis->pSource->nIndex;
        Table_140D548C0* pTable = pThis->pSource->pTable;
        if (nIndex >= 0 && (unsigned long long)(unsigned int)nIndex < pTable->nEntries && pTable->pEntries[nIndex])
        {
            int nMode = pThis->pSettings->nMode;
            if (pThis->pFirst)
            {
                bool bFirst = nMode == 1;
                pThis->pFirst->Unk48(bFirst);
                pThis->pFirst->Unk50(bFirst);
            }
            if (pThis->pSecond)
            {
                bool bSecond = nMode == 0;
                pThis->pSecond->Unk48(bSecond);
                pThis->pSecond->Unk50(bSecond);
            }
            return;
        }
    }
    sub_0000000140D549A0((sub_0000000140D549A0_Object*)pThis);
}
