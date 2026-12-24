struct sub_0000000141488190_Msg;
void sub_0000000141488190(sub_0000000141488190_Msg* pObject);   // 0x0000000141488190
extern const char g_00000001417339E8[];   // 0x00000001417339E8

struct String_1400357E0
{
    char* pData;
    unsigned long long nSize, nCapacity;
    char aBuffer[16];
    String_1400357E0() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000full; pData[0] = 0; }
};

struct Base_1412B7AE0
{
    const void* table;
    Base_1412B7AE0() { table = g_00000001417339E8; }
};

// The generated message, built on the stack: its string field, then the shared constructor helper.
struct Message_0000000141489AA0 : Base_1412B7AE0
{
    String_1400357E0 text;                  // 0x08
    unsigned int nHasBits;                  // 0x30
    char pad34[0x68 - 0x34];
    void* pSecond;                          // 0x68
    void* pFirst;                           // 0x70
    char pad78[0xB0 - 0x78];

    Message_0000000141489AA0() { sub_0000000141488190(reinterpret_cast<sub_0000000141488190_Msg*>(this)); }
    ~Message_0000000141489AA0();   // 0x0000000141488200
    void MergeFrom(const Message_0000000141489AA0& from);   // 0x0000000141489AA0
};

struct Service_1412B7AE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual const Message_0000000141489AA0* GetSettings();
    virtual void SetSettings(const Message_0000000141489AA0* pSettings);
};

struct Owner_1412B7AE0
{
    char pad00[0x1E8];
    Service_1412B7AE0* pService;            // 0x1E8

    void sub_00000001412B7AE0(void* pFirst, void* pSecond);
};

// Copies the service's settings, sets two of their fields and hands them back.
// Inferred: the parameter goes to its uses through a small class with a constructor. That leaves its argument slot free, and the
// image saves a register there.
template<class T>
struct ParamHold
{
    T v;

    ParamHold(T p) : v(p) {}
};

// 0x00000001412B7AE0
void Owner_1412B7AE0::sub_00000001412B7AE0(void* pFirst, void* pSecond)
{
    ParamHold<void*> t_pFirst(pFirst);
    ParamHold<void*> t_pSecond(pSecond);
    if (!pService)
        return;
    const Message_0000000141489AA0* pCurrent = pService->GetSettings();
    Message_0000000141489AA0 tSettings;
    tSettings.MergeFrom(*pCurrent);
    tSettings.nHasBits |= 0x180;
    tSettings.pSecond = t_pSecond.v;
    tSettings.pFirst = t_pFirst.v;
    pService->SetSettings(&tSettings);
}
