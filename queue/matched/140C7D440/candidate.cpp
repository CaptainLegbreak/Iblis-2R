struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

struct Panel_140C7B7D0;
struct Setting_0000000140093760;
// Binds a named option of the source to the panel.
void sub_0000000140C8D9A0(Panel_140C7B7D0* pPanel, unsigned long long nKey, Setting_0000000140093760* pSource, String_14007A040* pName);   // 0x0000000140C8D9A0
void sub_0000000140C8D240(void* pPanel);   // 0x0000000140C8D240
struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140093890();   // 0x0000000140093890
Setting_0000000140093760* sub_00000001400939C0();   // 0x00000001400939C0
Setting_0000000140093760* sub_0000000140093AF0();   // 0x0000000140093AF0

// Binds the panel to its options (PaperWhiteNits, MaxLuminance, HDRContrast), then refreshes it.
// 0x0000000140C7D440
void sub_0000000140C7D440(Panel_140C7B7D0* pPanel)
{
    {
        String_14007A040 tName;
        sub_000000014005CDB0((String_1400357E0*)&tName, "PaperWhiteNits", 14);
        Setting_0000000140093760* pSource = sub_0000000140093890();
        unsigned long long nKey = sub_000000014005FAB0("etPaperWhiteNits", 0xaf640e4c86024182ull);
        sub_0000000140C8D9A0(pPanel, nKey, pSource, &tName);
        if (!tName.bLocal)
        {
            char* pData = tName.pData;
            sub_0000000140B3AC60()->Free(pData);
        }
    }
    {
        String_14007A040 tName;
        sub_000000014005CDB0((String_1400357E0*)&tName, "MaxLuminance", 12);
        Setting_0000000140093760* pSource = sub_00000001400939C0();
        unsigned long long nKey = sub_000000014005FAB0("etMaxLuminance", 0xaf640e4c86024182ull);
        sub_0000000140C8D9A0(pPanel, nKey, pSource, &tName);
        if (!tName.bLocal)
        {
            char* pData = tName.pData;
            sub_0000000140B3AC60()->Free(pData);
        }
    }
    {
        String_14007A040 tName;
        sub_000000014005CDB0((String_1400357E0*)&tName, "HDRContrast", 11);
        Setting_0000000140093760* pSource = sub_0000000140093AF0();
        unsigned long long nKey = sub_000000014005FAB0("etHDRContrast", 0xaf640e4c86024182ull);
        sub_0000000140C8D9A0(pPanel, nKey, pSource, &tName);
        if (!tName.bLocal)
        {
            char* pData = tName.pData;
            sub_0000000140B3AC60()->Free(pData);
        }
    }
    sub_0000000140C8D240(pPanel);
}
