struct Settings_1412A2690
{
    char pad000[0x178];         // 0x000
    bool bPrimary;              // 0x178
    bool bSecondary;            // 0x179
};

struct OutStream_1412A14C0;
OutStream_1412A14C0* sub_00000001412A14C0(OutStream_1412A14C0* pStream, unsigned char nValue);   // 0x00000001412A14C0
struct sub_00000001402DD770_Stream;
sub_00000001402DD770_Stream* sub_00000001402DD7E0(sub_00000001402DD770_Stream* pThis, const char* pString);   // 0x00000001402DD7E0

class Option_1412A2690
{
public:
    void* pVtbl;                        // 0x00
    Settings_1412A2690* pSettings;      // 0x08

    void sub_00000001412A2690(void* pOut, const bool* pRaw, const bool* pPrimary);
};

// Writes the chosen flag either as a raw bool or as "true"/"false" text.
// 0x00000001412A2690
void Option_1412A2690::sub_00000001412A2690(void* pOut, const bool* pRaw, const bool* pPrimary)
{
    bool bValue = pSettings->bSecondary;
    if (*pPrimary)
        bValue = pSettings->bPrimary;
    if (*pRaw)
    {
        sub_00000001412A14C0((OutStream_1412A14C0*)pOut, bValue);
        return;
    }
    sub_00000001402DD7E0((sub_00000001402DD770_Stream*)pOut, bValue ? "true" : "false");
}
