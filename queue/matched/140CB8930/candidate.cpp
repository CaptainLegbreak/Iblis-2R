extern "C" unsigned long long __cdecl strlen(const char* p);
#pragma intrinsic(strlen)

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
struct String_1400357E0
{
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};
void* sub_0000000140084AD0(void* pThis, const char* szFormat, ...);   // 0x0000000140084AD0

struct StringView_1401A9400
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_1401A9400() {}
    StringView_1401A9400(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70

struct String_140CB8930
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    String_140CB8930(const char* pText, unsigned long long nLength) { sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    ~String_140CB8930()
    {
        if (!bLocal)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
struct Owner_140BB4DA0
{
    char pad00[0x18];
    void* pState;   // +0x18

    void* GetResult();   // 0x0000000140BB4DA0
};

struct Panel_140CB8930
{
    char pad000[0x169];
    bool b169;                              // 0x169
    char pad16A[0x1A0 - 0x16A];
    void* p1A0;                             // 0x1A0
    unsigned long long nIndex;              // 0x1A8
    char pad1B0[0x258 - 0x1B0];
    char tText0[0x38];                      // 0x258
    char tText1[0x38];                      // 0x290
    char tText2[0x38];                      // 0x2C8
};
struct Owner_140CB8F40;
void sub_0000000140CB8F40(Owner_140CB8F40* pOwner);   // 0x0000000140CB8F40

// Resets the panel: formats its three colour-coded labels ("colorcode" text followed by %u with 8, 0 and 3), then takes
// the current result and, when there is one, rebuilds from it.
// 0x0000000140CB8930
void sub_0000000140CB8930(Panel_140CB8930* pThis)
{
    pThis->b169 = false;
    StringView_1401A9400 tKey("colorcode", 9);
    const char* pColor = (const char*)sub_0000000140477D70(&tKey);
    String_140CB8930 tFormat(pColor, *pColor ? strlen(pColor) : 0);
    ((String_1400357E0*)&tFormat)->append((const char*)((void*)"%u"), 2);
    sub_0000000140084AD0(pThis->tText0, tFormat.pData, 8);
    sub_0000000140084AD0(pThis->tText1, tFormat.pData, 0);
    sub_0000000140084AD0(pThis->tText2, tFormat.pData, 3);
    pThis->p1A0 = ((Owner_140BB4DA0*)((char*)sub_0000000140B8B7B0() + 0x508578))->GetResult();
    if (pThis->p1A0)
    {
        pThis->nIndex = 0;
        sub_0000000140CB8F40((Owner_140CB8F40*)pThis);
    }
}
