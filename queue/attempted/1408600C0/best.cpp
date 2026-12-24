// Two named switches kept in a map on the owner: setting one records the value, and when an existing entry's value
// changes, tells the owner's handler (through its interface at +0x20 of the attached object).
struct Key_1408600C0
{
    void* hName;                            // 0x00
};
extern Key_1408600C0 g_0000000141C1D8D0;   // 0x0000000141C1D8D0
extern Key_1408600C0 g_0000000141C1D980;   // 0x0000000141C1D980

struct Entry_1408600C0
{
    const Key_1408600C0* pKey;              // 0x00
    bool bDefault;                          // 0x08
    bool bValue;                            // 0x09
};

struct Result_1408600C0
{
    Entry_1408600C0* pEntry;                // 0x00
    bool bInserted;                         // 0x08
};

struct PiecewiseTag_1408600C0 {};
struct Map_1408600C0;
Result_1408600C0* sub_0000000140926550(Map_1408600C0* pMap, Result_1408600C0* pResult, PiecewiseTag_1408600C0 tTag, const Key_1408600C0* const& pKey);   // 0x0000000140926550

struct Handler_1408600C0
{
    virtual void pad00(); virtual void pad08(); virtual void pad10(); virtual void pad18(); virtual void pad20();
    virtual void pad28(); virtual void pad30(); virtual void pad38(); virtual void pad40(); virtual void pad48();
    virtual void pad50(); virtual void pad58(); virtual void pad60(); virtual void pad68(); virtual void pad70();
    virtual void pad78(); virtual void pad80(); virtual void pad88(); virtual void pad90(); virtual void pad98();
    virtual void padA0(); virtual void padA8(); virtual void padB0(); virtual void padB8(); virtual void padC0();
    virtual void padC8(); virtual void padD0(); virtual void padD8(); virtual void padE0(); virtual void padE8();
    virtual void padF0(); virtual void padF8(); virtual void pad100(); virtual void pad108(); virtual void pad110();
    virtual void pad118(); virtual void pad120(); virtual void pad128(); virtual void pad130(); virtual void pad138();
    virtual void pad140(); virtual void pad148();
    virtual void OnSwitch(void* hName, bool bOld, bool bNew, int nIndex);   // 0x150
};

struct Attached_1408600C0
{
    char pad00[0x20];
    Handler_1408600C0 tHandler;             // 0x20
};

struct Link_1408600C0
{
    void* pUnk00;
    Attached_1408600C0* pAttached;          // 0x08
};

struct Owner_1408600C0
{
    Link_1408600C0* pPrimary;               // 0x00
    Link_1408600C0* pSecondary;             // 0x08
    char pad10[0x30 - 0x10];
    char tMap[1];                           // 0x30
};

__forceinline void SetSwitch_1408600C0(Owner_1408600C0* pOwner, const Key_1408600C0& tKey, bool bValue)
{
    if (!tKey.hName)
        return;
    Result_1408600C0 tResult;
    const Key_1408600C0* pKey = &tKey;
    sub_0000000140926550(reinterpret_cast<Map_1408600C0*>(pOwner->tMap), &tResult, PiecewiseTag_1408600C0(), pKey);
    Entry_1408600C0* pEntry = tResult.pEntry;
    if (tResult.bInserted)
    {
        pEntry->bDefault = bValue;
        pEntry->bValue = bValue;
        return;
    }
    if (pEntry->bValue == bValue)
        return;
    Link_1408600C0* pLink = pOwner->pPrimary;
    if (pLink || (pLink = pOwner->pSecondary) != nullptr)
        pLink->pAttached->tHandler.OnSwitch(tKey.hName, pEntry->bValue, bValue, -1);
    pEntry->bValue = bValue;
}

// 0x00000001408600C0
void sub_00000001408600C0(Owner_1408600C0* pOwner, bool bValue)
{
    SetSwitch_1408600C0(pOwner, g_0000000141C1D8D0, bValue);
    SetSwitch_1408600C0(pOwner, g_0000000141C1D980, bValue);
}
