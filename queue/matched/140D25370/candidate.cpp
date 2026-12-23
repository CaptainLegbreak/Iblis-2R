using U64 = unsigned long long;
U64 sub_00000001400649B0(const char*, U64);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*, const void*, U64);   // 0x00000001406577E0

struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Dispatch(void* pMessage);   // 0x20
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Heap_140D065F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

// A UI message: target and action names (hashed), and a payload it owns.
struct Message_140D25370
{
    U64 nTarget;            // 0x00
    U64 nAction;            // 0x08
    void* pData;            // 0x10
    bool bOwned;            // 0x18

    Message_140D25370(const char* szTarget, U64 nTargetSeed, const char* szAction, U64 nActionSeed)
    {
        const U64 nActionValue = sub_00000001400649B0(szAction, nActionSeed);
        const U64 nTargetValue = sub_00000001400649B0(szTarget, nTargetSeed);
        pData = nullptr;
        nTarget = nTargetValue;
        nAction = nActionValue;
        bOwned = false;
    }
    ~Message_140D25370()
    {
        if (pData)
            reinterpret_cast<Heap_140D065F0*>((char*)&g_0000000141A87F18)->Free(pData);
    }
};

struct Filter_140D1E370;
void sub_0000000140D1E370(Filter_140D1E370* pFilter, int nQuality, bool bChecked, bool bRefresh);   // 0x0000000140D1E370

// A loot-filter quality checkbox.
struct QualityCheckbox_140D25370
{
    char a00[8];
    Filter_140D1E370* pFilter;      // 0x08
    int nQuality;                   // 0x10
    unsigned char nState;           // 0x14

    void OnToggle();
};

// Applies the checkbox to the loot filter, then asks the loot filter's item panel to refresh its quality checkbox
// for this quality.
// 0x0000000140D25370
void QualityCheckbox_140D25370::OnToggle()
{
    if (!pFilter)
        return;
    sub_0000000140D1E370(pFilter, nQuality, nState == 1, true);
    Message_140D25370 tMessage("ootFilterItemPanelMessage", 0xAF64014C86022B6Bull, "efreshQualityCheckbox", 0xAF640F4C86024335ull);
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tMessage), &nQuality, 4);
    UI* pUI = g_0000000141EF6910;
    if (pUI)
        pUI->Dispatch(&tMessage);
}
