struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // 0x20
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
extern const char g_0000000141568C30[];   // 0x0000000141568C30
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[16];                       // 0x18

    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
struct View_140647600
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Label_140647600
{
    char pad00[0x88];
    String_1400357E0 tText;                 // 0x88

    void sub_0000000140607800();   // 0x0000000140607800
    void SetText(const View_140647600& t)
    {
        tText.assign(t.pData, t.nSize);
        sub_0000000140607800();
    }
};
struct Edit_140647600
{
    char pad0000[0x718];
    char aLabel[0x278];                     // 0x0718
    View_140647600 tHint;                   // 0x0990
    char pad09A0[0x2BF8];
    int nSelected;                          // 0x3598

    Label_140647600* GetLabel() { return reinterpret_cast<Label_140647600*>(aLabel); }
    void SetText(const String_1400357E0& t)
    {
        GetLabel()->SetText(reinterpret_cast<const View_140647600&>(t));
        nSelected = -1;
    }
    void Reset() { GetLabel()->SetText(tHint); }
};
struct UI
{
    char pad00[0xD8];
    bool bD8;                       // 0xD8
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
void sub_0000000140130EC0(unsigned int nValue, bool bFlag);   // 0x0000000140130EC0
extern char g_00000001418B2E10[];   // 0x00000001418B2E10
struct Panel_140647600
{
    char pad000[0x1C8];
    Edit_140647600* pSearch;                // 0x1C8
    unsigned char b1D0;                     // 0x1D0
    unsigned char b1D1;                     // 0x1D1
    char pad1D2[6];
    unsigned long long nOpened;             // 0x1D8
    char pad1E0[8];
    Edit_140647600* pEdit;                  // 0x1E8
    char pad1F0[0x10];
    Label_140647600* pLabel;                // 0x200

    void sub_0000000140605FC0();   // 0x0000000140605FC0
};
void sub_0000000140648810(Panel_140647600* pPanel, void* pList);   // 0x0000000140648810

__forceinline unsigned long long GetNanoseconds()
{
    _LARGE_INTEGER li;
    QueryPerformanceCounter(&li);
    unsigned long long nCount = li.QuadPart;
    unsigned long long nFrequency = g_0000000141C2D860();
    unsigned long long nWhole = nCount / nFrequency;
    unsigned long long nPart = nCount % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}
inline bool IsInFrontEnd() { return !g_0000000141E076A8 || g_0000000141E076A8->bD8; }

// Empties the panel's texts when it opens and notes the time.
// 0x0000000140647600
void sub_0000000140647600(Panel_140647600* pPanel)
{
    if (pPanel->pLabel)
    {
        const View_140647600 tEmpty = { g_0000000141568C30, 0 };
        pPanel->pLabel->SetText(tEmpty);
    }
    if (Edit_140647600* pEdit = pPanel->pEdit)
        pEdit->SetText(String_1400357E0(g_0000000141568C30, 0));
    sub_0000000140648810(pPanel, g_00000001418B2E10);
    if (!IsInFrontEnd())
        sub_0000000140130EC0(0, true);
    if (pPanel->pSearch)
        pPanel->pSearch->Reset();
    pPanel->b1D0 = 0;
    pPanel->b1D1 = 0;
    pPanel->nOpened = GetNanoseconds();
    pPanel->sub_0000000140605FC0();
}
