struct Settings_141328C40
{
    char pad000[0x178];         // 0x000
    bool bPrimary;              // 0x178
    bool bSecondary;            // 0x179
};

void sub_0000000141327A70(void* pOut, bool bValue);           // 0x0000000141327A70
void sub_0000000140326CD0(void* pOut, const char* szText);    // 0x0000000140326CD0

class Option_141328C40
{
public:
    void* pVtbl;                        // 0x00
    Settings_141328C40* pSettings;      // 0x08

    void sub_0000000141328C40(void* pOut, const bool* pRaw, const bool* pPrimary);
};

// Writes the chosen flag either as a raw bool or as "true"/"false" text.
// 0x0000000141328C40
void Option_141328C40::sub_0000000141328C40(void* pOut, const bool* pRaw, const bool* pPrimary)
{
    bool bValue = pSettings->bSecondary;
    if (*pPrimary)
        bValue = pSettings->bPrimary;
    if (*pRaw)
    {
        sub_0000000141327A70(pOut, bValue);
        return;
    }
    sub_0000000140326CD0(pOut, bValue ? "true" : "false");
}
