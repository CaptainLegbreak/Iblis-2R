struct Writer_140817440;
void sub_0000000140817440(const char* szText, Writer_140817440* pWriter);   // 0x0000000140817440
extern int g_0000000141D38140;   // 0x0000000141D38140

struct NamedVector_14080BF70
{
    const char* szName;                      // 0x00
    float afValue[4];                        // 0x08
};

struct NamedVectorTable_14080BF70
{
    NamedVector_14080BF70* pEntries;         // 0x00
    unsigned int nCount;                     // 0x08
};

struct Printer_14080BF70
{
    void* unk0x00;                           // 0x00
    Writer_140817440* pWriter;               // 0x08
};

// Writes the name of the table entry whose four floats equal the value; the entry at index g_141D38140 is never
// written. Returns whether a name was written.
// 0x000000014080BF70
bool sub_000000014080BF70(Printer_14080BF70* pPrinter, const float* pValue, const NamedVectorTable_14080BF70* pTable)
{
    for (unsigned int nIndex = 0; nIndex < pTable->nCount; ++nIndex)
    {
        const NamedVector_14080BF70& tEntry = pTable->pEntries[nIndex];
        unsigned int nComponent = 0;
        for (; nComponent < 4; ++nComponent)
        {
            if (pValue[nComponent] != tEntry.afValue[nComponent])
                break;
        }
        if (nComponent < 4)
            continue;
        if (nIndex == g_0000000141D38140)
            return false;
        sub_0000000140817440(tEntry.szName, pPrinter->pWriter);
        return true;
    }
    return false;
}
