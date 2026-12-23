// Copies the settings message from the source (or the default instance) into the owner's copy at +0x2A8 (Clear,
// then MergeFrom), then hands 0x141112610 a callback bound to the owner.
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Handler_141118350
{
    virtual void Destroy(int nFlags);
};
// A callable (blz::function): the target inline, or a heap pointer with the low bit set.
struct Function_14008F8C0
{
    unsigned long long nTag;                // 0x00
    unsigned long long aStorage[4];         // 0x08

    Handler_141118350* Get()
    {
        return (*(const unsigned char*)&nTag & 1) ? (Handler_141118350*)(nTag & ~1ull) : (Handler_141118350*)this;
    }
    ~Function_14008F8C0()
    {
        if (Handler_141118350* p = Get())
        {
            p->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};
extern void* g_00000001417BF920[];   // 0x00000001417BF920
// the vtable of the callback bound to the owner

struct Message_0000000141175800
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    void MergeFrom(const Message_0000000141175800& from);   // 0x0000000141175800
    void CopyFrom(const Message_0000000141175800& from)
    {
        if (&from == this)
            return;
        Clear();
        MergeFrom(from);
    }
};
// iblis: differs the message's vtable is spelled out as virtual functions here (Clear is slot 3)
struct Source_141118350;
extern void* Identity_default_instance_;   // 0x0000000141E0F938
struct Source_141118350
{
    char pad00[0x18];
    Message_0000000141175800* pSettings;    // 0x18

    const Message_0000000141175800& settings() const
    {
        return pSettings != nullptr ? *pSettings : *static_cast<Source_141118350*>(Identity_default_instance_)->pSettings;
    }
};

struct Owner_141112610
{
    void sub_0000000141112610(const Function_14008F8C0& tCallback);   // 0x0000000141112610
    char pad000[0x2A8];
    Message_0000000141175800 tSettings;     // 0x2A8
};

// 0x0000000141118350
void sub_0000000141118350(Owner_141112610* pOwner, const Source_141118350* pSource)
{
    pOwner->tSettings.CopyFrom(pSource->settings());
    Function_14008F8C0 tCallback;
    tCallback.aStorage[0] = (unsigned long long)pOwner;
    tCallback.nTag = (unsigned long long)g_00000001417BF920;
    pOwner->sub_0000000141112610(*(const Function_14008F8C0*)(&tCallback));
}
