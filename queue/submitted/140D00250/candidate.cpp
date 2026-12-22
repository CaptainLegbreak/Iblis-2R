struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

struct Panel_140CFE5D0;
struct Setting_00000001400A4060;
// Binds a named option of the source to the panel.
void sub_0000000140D10360(Panel_140CFE5D0* pPanel, unsigned long long nKey, Setting_00000001400A4060* pSource, String_140088E90* pName);   // 0x0000000140D10360
void sub_0000000140D0FBB0(void* pPanel);   // 0x0000000140D0FBB0
struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001400A4190();   // 0x00000001400A4190
Setting_00000001400A4060* sub_00000001400A42C0();   // 0x00000001400A42C0
Setting_00000001400A4060* sub_00000001400A43F0();   // 0x00000001400A43F0

// Binds the panel to its options (PaperWhiteNits, MaxLuminance, HDRContrast), then refreshes it.
// 0x0000000140D00250
void sub_0000000140D00250(Panel_140CFE5D0* pPanel)
{
    {
        String_140088E90 tName;
        sub_000000014005CDA0((String_140035890*)&tName, "PaperWhiteNits", 14);
        Setting_00000001400A4060* pSource = sub_00000001400A4190();
        unsigned long long nKey = sub_00000001400649B0("etPaperWhiteNits", 0xaf640e4c86024182ull);
        sub_0000000140D10360(pPanel, nKey, pSource, &tName);
        if (!tName.bLocal)
        {
            char* pData = tName.pData;
            sub_0000000140BB4BD0()->Free(pData);
        }
    }
    {
        String_140088E90 tName;
        sub_000000014005CDA0((String_140035890*)&tName, "MaxLuminance", 12);
        Setting_00000001400A4060* pSource = sub_00000001400A42C0();
        unsigned long long nKey = sub_00000001400649B0("etMaxLuminance", 0xaf640e4c86024182ull);
        sub_0000000140D10360(pPanel, nKey, pSource, &tName);
        if (!tName.bLocal)
        {
            char* pData = tName.pData;
            sub_0000000140BB4BD0()->Free(pData);
        }
    }
    {
        String_140088E90 tName;
        sub_000000014005CDA0((String_140035890*)&tName, "HDRContrast", 11);
        Setting_00000001400A4060* pSource = sub_00000001400A43F0();
        unsigned long long nKey = sub_00000001400649B0("etHDRContrast", 0xaf640e4c86024182ull);
        sub_0000000140D10360(pPanel, nKey, pSource, &tName);
        if (!tName.bLocal)
        {
            char* pData = tName.pData;
            sub_0000000140BB4BD0()->Free(pData);
        }
    }
    sub_0000000140D0FBB0(pPanel);
}
