struct Settings_141328C40
{
    char pad000[0x178];         // 0x000
    bool bPrimary;              // 0x178
    bool bSecondary;            // 0x179
};

struct OutStream_141327A70;
OutStream_141327A70* sub_0000000141327A70(OutStream_141327A70* pStream, unsigned char nValue);   // 0x0000000141327A70
struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326CD0(sub_0000000140326C60_Stream* pThis, const char* pString);   // 0x0000000140326CD0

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
        sub_0000000141327A70((OutStream_141327A70*)pOut, bValue);
        return;
    }
    sub_0000000140326CD0((sub_0000000140326C60_Stream*)pOut, bValue ? "true" : "false");
}
