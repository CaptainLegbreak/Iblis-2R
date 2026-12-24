using U64=unsigned long long;
U64 sub_000000014005FAB0(const char*,U64); // 0x14005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0*,const void*,U64); // 0x1405E7EA0
struct UI{void**table;};
extern UI*g_0000000141E076A8; // 0x141E076A8
struct IAllocator_1405E7EA0{virtual void S0();virtual void*Alloc(U64,int);virtual void S2();virtual void S3();virtual void Free(void*);};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
struct Widget {
    void* virtualTable;
    const char* name;
    unsigned char reserved[72];
    Widget** begin;
    unsigned long long count;
};

namespace
{
// The verified widget search, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x1405F7CC0
__declspec(noinline) Widget* UI_FindDescendantByName(Widget* root, const char* name)
{
    Widget** end = root->begin + root->count;
    for (Widget** it = root->begin; it != end; ++it) {
        Widget* child = *it;
        const char* left = child->name;
        const char* right = name;
        unsigned int a = static_cast<unsigned char>(*left++);
        unsigned int b = static_cast<unsigned char>(*right++);
        while (a) {
            if (a != b)
                goto searchChildren;
            a = static_cast<unsigned char>(*left++);
            b = static_cast<unsigned char>(*right++);
        }
        if (a == b)
            return child;
    searchChildren:
        Widget* match = UI_FindDescendantByName(child, name);
        if (match)
            return match;
    }
    return nullptr;
}


}

struct Container_140611E10 { char pad[0x51]; bool bVisible; };

// A UI message with a payload buffer.
struct Message_140611E10
{
    U64 nTarget;                            // 0x00
    U64 nAction;                            // 0x08
    void* pData;                            // 0x10
    bool bFlag;                             // 0x18
};

// The screen holding the auto-suggest list: its selected entry.
struct Suggest_140611E10 { char pad[0xD8]; struct { char pad[0x60]; int nCount; }* pList; char padE0[0x68]; int nSelected; };
struct Screen_140611E10 { char pad[0x12C8]; Suggest_140611E10* pSuggest; };

// When the auto-suggest box is shown, tells the input textbox which entry is selected.
// 0x0000000140611E10
void sub_0000000140611E10(Screen_140611E10* pScreen)
{
    Container_140611E10* pBox = (Container_140611E10*)UI_FindDescendantByName((Widget*)pScreen, "AutoSuggestContainer");
    if (!pBox || !pBox->bVisible)
        return;
    int nSelected = pScreen->pSuggest->nSelected;
    if (nSelected < 0 || nSelected >= pScreen->pSuggest->pList->nCount)
        return;
    U64 nAction = sub_000000014005FAB0("electAutocompleteOption", 0xaf640e4c86024182ull);
    U64 nTarget = sub_000000014005FAB0("utocompleteInputTextboxMessage", 0xaf63fc4c860222ecull);
    Message_140611E10 tMessage;
    tMessage.pData = nullptr;
    tMessage.nTarget = nTarget;
    tMessage.nAction = nAction;
    int nValue = nSelected;
    tMessage.bFlag = false;
    sub_00000001405E7EA0((Buffer_1405E7EA0*)&tMessage, &nValue, 4);
    if (UI* pUI = g_0000000141E076A8)
        reinterpret_cast<void(*)(UI*, Message_140611E10*)>(pUI->table[4])(pUI, &tMessage);
    if (tMessage.pData)
        reinterpret_cast<IAllocator_1405E7EA0*>((char*)&g_0000000141998D18)->Free(tMessage.pData);
}
