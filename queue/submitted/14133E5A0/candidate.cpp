struct sub_00000001415167D0_Msg;
void sub_00000001415167D0(sub_00000001415167D0_Msg* pObject);   // 0x00000001415167D0
extern const char g_0000000141820868[];   // 0x0000000141820868

struct String_140035890
{
    char* pData;
    unsigned long long nSize, nCapacity;
    char aBuffer[16];
    String_140035890() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000full; pData[0] = 0; }
};

struct Base_14133E5A0
{
    const void* table;
    Base_14133E5A0() { table = g_0000000141820868; }
};

// The generated message, built on the stack: its string field, then the shared constructor helper.
struct Message_00000001415180E0 : Base_14133E5A0
{
    String_140035890 text;                  // 0x08
    unsigned int nHasBits;                  // 0x30
    char pad34[0x68 - 0x34];
    void* pSecond;                          // 0x68
    void* pFirst;                           // 0x70
    char pad78[0xB0 - 0x78];

    Message_00000001415180E0() { sub_00000001415167D0(reinterpret_cast<sub_00000001415167D0_Msg*>(this)); }
    ~Message_00000001415180E0();   // 0x0000000141516840
    void MergeFrom(const Message_00000001415180E0& from);   // 0x00000001415180E0
};

struct Service_14133E5A0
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
    virtual const Message_00000001415180E0* GetSettings();
    virtual void SetSettings(const Message_00000001415180E0* pSettings);
};

struct Owner_14133E5A0
{
    char pad00[0x1E8];
    Service_14133E5A0* pService;            // 0x1E8

    void sub_000000014133E5A0(void* pFirst, void* pSecond);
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

// 0x000000014133E5A0
void Owner_14133E5A0::sub_000000014133E5A0(void* pFirst, void* pSecond)
{
    ParamHold<void*> t_pFirst(pFirst);
    ParamHold<void*> t_pSecond(pSecond);
    if (!pService)
        return;
    const Message_00000001415180E0* pCurrent = pService->GetSettings();
    Message_00000001415180E0 tSettings;
    tSettings.MergeFrom(*pCurrent);
    tSettings.nHasBits |= 0x180;
    tSettings.pSecond = t_pSecond.v;
    tSettings.pFirst = t_pFirst.v;
    pService->SetSettings(&tSettings);
}
