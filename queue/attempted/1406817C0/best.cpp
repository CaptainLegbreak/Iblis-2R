using U64=unsigned long long;
U64 sub_00000001400649B0(const char*,U64); // 0x1400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*,const void*,U64); // 0x1406577E0
struct UI{void**table;};
extern UI*g_0000000141EF6910; // 0x141EF6910
struct IAllocator_1406577E0{virtual void S0();virtual void*Alloc(U64,int);virtual void S2();virtual void S3();virtual void Free(void*);};
extern char g_0000000141A87F18[]; // 0x141A87F18
struct Widget;
Widget* sub_0000000140667600(Widget*, const char*); // 0x140667600
// iblis: differs the container is read here through its visible flag at 0x51

struct Container_1406817C0 { char pad[0x51]; bool bVisible; };

// A UI message with a payload buffer.
struct Message_1406817C0
{
    U64 nTarget;                            // 0x00
    U64 nAction;                            // 0x08
    void* pData;                            // 0x10
    bool bFlag;                             // 0x18
};

// The screen holding the auto-suggest list: its selected entry.
struct Suggest_1406817C0 { char pad[0xD8]; struct { char pad[0x60]; int nCount; }* pList; char padE0[0x68]; int nSelected; };
struct Screen_1406817C0 { char pad[0x12C8]; Suggest_1406817C0* pSuggest; };

// When the auto-suggest box is shown, tells the input textbox which entry is selected.
// 0x00000001406817C0
void sub_00000001406817C0(Screen_1406817C0* pScreen)
{
    Container_1406817C0* pBox = (Container_1406817C0*)sub_0000000140667600((Widget*)pScreen, "AutoSuggestContainer");
    if (!pBox || !pBox->bVisible)
        return;
    int nSelected = pScreen->pSuggest->nSelected;
    if (nSelected < 0 || nSelected >= pScreen->pSuggest->pList->nCount)
        return;
    U64 nAction = sub_00000001400649B0("electAutocompleteOption", 0xaf640e4c86024182ull);
    U64 nTarget = sub_00000001400649B0("utocompleteInputTextboxMessage", 0xaf63fc4c860222ecull);
    Message_1406817C0 tMessage = { nTarget, nAction, nullptr, false };
    sub_00000001406577E0((Buffer_1406577E0*)&tMessage, &nSelected, 4);
    if (UI* pUI = g_0000000141EF6910)
        reinterpret_cast<void(*)(UI*, Message_1406817C0*)>(pUI->table[4])(pUI, &tMessage);
    if (tMessage.pData)
        reinterpret_cast<IAllocator_1406577E0*>(g_0000000141A87F18)->Free(tMessage.pData);
}
