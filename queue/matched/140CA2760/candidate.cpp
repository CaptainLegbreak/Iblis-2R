using U64 = unsigned long long;
U64 sub_000000014005FAB0(const char*, U64);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0*, const void*, U64);   // 0x00000001405E7EA0

struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Dispatch(void* pMessage);   // 0x20
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct Heap_140C84170
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

// A UI message: target and action names (hashed), and a payload it owns.
struct Message_140CA2760
{
    U64 nTarget;            // 0x00
    U64 nAction;            // 0x08
    void* pData;            // 0x10
    bool bOwned;            // 0x18

    Message_140CA2760(const char* szTarget, U64 nTargetSeed, const char* szAction, U64 nActionSeed)
    {
        const U64 nActionValue = sub_000000014005FAB0(szAction, nActionSeed);
        const U64 nTargetValue = sub_000000014005FAB0(szTarget, nTargetSeed);
        pData = nullptr;
        nTarget = nTargetValue;
        nAction = nActionValue;
        bOwned = false;
    }
    ~Message_140CA2760()
    {
        if (pData)
            reinterpret_cast<Heap_140C84170*>((char*)&g_0000000141998D18)->Free(pData);
    }
};

struct Filter_140C9B760;
void sub_0000000140C9B760(Filter_140C9B760* pFilter, int nQuality, bool bChecked, bool bRefresh);   // 0x0000000140C9B760

// A loot-filter quality checkbox.
struct QualityCheckbox_140CA2760
{
    char a00[8];
    Filter_140C9B760* pFilter;      // 0x08
    int nQuality;                   // 0x10
    unsigned char nState;           // 0x14

    void OnToggle();
};

// Applies the checkbox to the loot filter, then asks the loot filter's item panel to refresh its quality checkbox
// for this quality.
// 0x0000000140CA2760
void QualityCheckbox_140CA2760::OnToggle()
{
    if (!pFilter)
        return;
    sub_0000000140C9B760(pFilter, nQuality, nState == 1, true);
    Message_140CA2760 tMessage("ootFilterItemPanelMessage", 0xAF64014C86022B6Bull, "efreshQualityCheckbox", 0xAF640F4C86024335ull);
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tMessage), &nQuality, 4);
    UI* pUI = g_0000000141E076A8;
    if (pUI)
        pUI->Dispatch(&tMessage);
}
