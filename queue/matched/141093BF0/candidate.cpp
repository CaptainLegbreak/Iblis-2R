// Copies the settings message from the source (or the default instance) into the owner's copy at +0x2A8 (Clear,
// then MergeFrom), then hands 0x14108E230 a callback bound to the owner.
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Handler_141093BF0
{
    virtual void Destroy(int nFlags);
};
// A callable (blz::function): the target inline, or a heap pointer with the low bit set.
struct Function_14007FF80
{
    unsigned long long nTag;                // 0x00
    unsigned long long aStorage[4];         // 0x08

    Handler_141093BF0* Get()
    {
        return (*(const unsigned char*)&nTag & 1) ? (Handler_141093BF0*)(nTag & ~1ull) : (Handler_141093BF0*)this;
    }
    ~Function_14007FF80()
    {
        if (Handler_141093BF0* p = Get())
        {
            p->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};
extern void* g_00000001416D2210[];   // 0x00000001416D2210
// the vtable of the callback bound to the owner

struct Message_00000001410F1350
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    void MergeFrom(const Message_00000001410F1350& from);   // 0x00000001410F1350
    void CopyFrom(const Message_00000001410F1350& from)
    {
        if (&from == this)
            return;
        Clear();
        MergeFrom(from);
    }
};
// iblis: differs the message's vtable is spelled out as virtual functions here (Clear is slot 3)
struct Source_141093BF0;
extern void* Identity_default_instance_;   // 0x0000000141D20718
struct Source_141093BF0
{
    char pad00[0x18];
    Message_00000001410F1350* pSettings;    // 0x18

    const Message_00000001410F1350& settings() const
    {
        return pSettings != nullptr ? *pSettings : *static_cast<Source_141093BF0*>(Identity_default_instance_)->pSettings;
    }
};

struct Owner_14108E230
{
    void sub_000000014108E230(const Function_14007FF80& tCallback);   // 0x000000014108E230
    char pad000[0x2A8];
    Message_00000001410F1350 tSettings;     // 0x2A8
};

// 0x0000000141093BF0
void sub_0000000141093BF0(Owner_14108E230* pOwner, const Source_141093BF0* pSource)
{
    pOwner->tSettings.CopyFrom(pSource->settings());
    Function_14007FF80 tCallback;
    tCallback.aStorage[0] = (unsigned long long)pOwner;
    tCallback.nTag = (unsigned long long)g_00000001416D2210;
    pOwner->sub_000000014108E230(*(const Function_14007FF80*)(&tCallback));
}
