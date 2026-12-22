extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
struct Message_0000000141175800
{
    const void* pVtbl;                              // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits[1];                       // 0x10
    int nCachedSize;                                // 0x14
    unsigned int f_18;                              // 0x18

    __forceinline Message_0000000141175800() : pVtbl(g_00000001417CBD98), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        memset(has_bits, 0, sizeof(has_bits));
    }
    __forceinline Message_0000000141175800(const Message_0000000141175800& t) : pVtbl(g_00000001417CBD98), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        memset(has_bits, 0, sizeof(has_bits));
        MergeFrom(t);
    }
    __forceinline ~Message_0000000141175800()
    {
        pVtbl = g_00000001417CBD98;
        sub_0000000140A7CCF0(&internal_metadata);
    }
    void MergeFrom(const Message_0000000141175800& from);   // 0x0000000141175800
};
struct Message_141121AE0A;
struct Message_141121AE0B
{
    char aUnknown00[0x18];
    Message_0000000141175800* f_18;                 // 0x18

    static Message_141121AE0B* default_instance_;           // 0x0000000141E0FE30
    __forceinline const Message_0000000141175800& account() const { return f_18 != nullptr ? *f_18 : *default_instance_->f_18; }
};
struct Message_141121AE0A
{
    char aUnknown00[0x20];
    Message_141121AE0B* f_20;                               // 0x20

    static Message_141121AE0A* default_instance_;           // 0x0000000141E10170
    __forceinline const Message_141121AE0B& member() const { return f_20 != nullptr ? *f_20 : *default_instance_->f_20; }
};
struct Message_0000000141204150
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    void MergeFrom(const Message_0000000141204150& from);   // 0x0000000141204150
    __forceinline void CopyFrom(const Message_0000000141204150& t)
    {
        if (&t == this)
            return;
        Clear();
        MergeFrom(t);
    }
};
struct Message_141121AE0C
{
    char aUnknown00[0x18];
    Message_0000000141204150* f_18;                 // 0x18

    static Message_141121AE0C* default_instance_;           // 0x0000000141E10178
    __forceinline const Message_0000000141204150& invitation() const { return f_18 != nullptr ? *f_18 : *default_instance_->f_18; }
};
struct RepeatedPtrField_141122570;
Message_0000000141204150* sub_0000000141122570(RepeatedPtrField_141122570* pField);   // 0x0000000141122570
struct Map_141145E00
{
    RepeatedPtrField_141122570* sub_0000000141145E00(const Message_0000000141175800& tKey);   // 0x0000000141145E00
};
struct CallbackBase_141121AE0
{
    virtual void* Destroy(unsigned int nFlags);
    virtual void Invoke(const int& nError);
};
struct Callback_141121AE0
{
    unsigned long long nValue;
    void* aInline[4];

    __forceinline CallbackBase_141121AE0* Get() const { return (*(const unsigned char*)&nValue & 1) ? (CallbackBase_141121AE0*)(nValue & ~1ull) : (CallbackBase_141121AE0*)this; }
    __forceinline void operator()(const int& nError) const { Get()->Invoke(nError); }
};
struct Owner_141121AE0
{
    char aUnknown00[0x230];
    Map_141145E00* pInvitations;                    // 0x230

    __forceinline void Keep(const Message_0000000141175800& tAccount, const Message_0000000141204150& tInvitation) { sub_0000000141122570(pInvitations->sub_0000000141145E00(tAccount))->CopyFrom(tInvitation); }
    __forceinline void KeepBy(Message_0000000141175800 tAccount, const Message_0000000141204150& tInvitation) { sub_0000000141122570(pInvitations->sub_0000000141145E00(tAccount))->CopyFrom(tInvitation); }
    void sub_0000000141121AE0(const int& nError, const Message_141121AE0C& tRequest, const Message_141121AE0A& tAnswer, const Callback_141121AE0& tCallback);
};

// The answer to a request: keeps the invitation under the account it is for, then passes the error on to the callback.
// 0x0000000141121AE0
void Owner_141121AE0::sub_0000000141121AE0(const int& nError, const Message_141121AE0C& tRequest, const Message_141121AE0A& tAnswer, const Callback_141121AE0& tCallback)
{
    if (nError == 0)
    {
        Message_0000000141175800 tAccount(tAnswer.member().account());
        const Message_0000000141204150& tInvitation = tRequest.invitation();
        Message_0000000141204150* pTo = sub_0000000141122570(pInvitations->sub_0000000141145E00(tAccount));
        pTo->CopyFrom(tInvitation);
    }
    if (tCallback.Get() != nullptr)
    {
        int n = nError;
        tCallback(n);
    }
}
