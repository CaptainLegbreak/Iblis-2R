extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
struct Message_00000001410F1350
{
    const void* pVtbl;                              // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits[1];                       // 0x10
    int nCachedSize;                                // 0x14
    unsigned int f_18;                              // 0x18

    __forceinline Message_00000001410F1350() : pVtbl(g_00000001416DE3E8), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        memset(has_bits, 0, sizeof(has_bits));
    }
    __forceinline Message_00000001410F1350(const Message_00000001410F1350& t) : pVtbl(g_00000001416DE3E8), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        memset(has_bits, 0, sizeof(has_bits));
        MergeFrom(t);
    }
    __forceinline ~Message_00000001410F1350()
    {
        pVtbl = g_00000001416DE3E8;
        sub_0000000140A02FE0(&internal_metadata);
    }
    void MergeFrom(const Message_00000001410F1350& from);   // 0x00000001410F1350
};
struct Message_141121AE0A;
struct Message_141121AE0B
{
    char aUnknown00[0x18];
    Message_00000001410F1350* f_18;                 // 0x18

    static Message_141121AE0B* default_instance_;           // 0x0000000141D20C08
    __forceinline const Message_00000001410F1350& account() const { return f_18 != nullptr ? *f_18 : *default_instance_->f_18; }
};
struct Message_141121AE0A
{
    char aUnknown00[0x20];
    Message_141121AE0B* f_20;                               // 0x20

    static Message_141121AE0A* default_instance_;           // 0x0000000141D20F48
    __forceinline const Message_141121AE0B& member() const { return f_20 != nullptr ? *f_20 : *default_instance_->f_20; }
};
struct Message_000000014117F910
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    void MergeFrom(const Message_000000014117F910& from);   // 0x000000014117F910
    __forceinline void CopyFrom(const Message_000000014117F910& t)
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
    Message_000000014117F910* f_18;                 // 0x18

    static Message_141121AE0C* default_instance_;           // 0x0000000141D20F50
    __forceinline const Message_000000014117F910& invitation() const { return f_18 != nullptr ? *f_18 : *default_instance_->f_18; }
};
struct RepeatedPtrField_14109DE40;
Message_000000014117F910* sub_000000014109DE40(RepeatedPtrField_14109DE40* pField);   // 0x000000014109DE40
struct Map_1410C17C0
{
    RepeatedPtrField_14109DE40* sub_00000001410C17C0(const Message_00000001410F1350& tKey);   // 0x00000001410C17C0
};
struct CallbackBase_14109D3B0
{
    virtual void* Destroy(unsigned int nFlags);
    virtual void Invoke(const int& nError);
};
struct Callback_14109D3B0
{
    unsigned long long nValue;
    void* aInline[4];

    __forceinline CallbackBase_14109D3B0* Get() const { return (*(const unsigned char*)&nValue & 1) ? (CallbackBase_14109D3B0*)(nValue & ~1ull) : (CallbackBase_14109D3B0*)this; }
    __forceinline void operator()(const int& nError) const { Get()->Invoke(nError); }
};
struct Owner_14109D3B0
{
    char aUnknown00[0x230];
    Map_1410C17C0* pInvitations;                    // 0x230

    __forceinline void Keep(const Message_00000001410F1350& tAccount, const Message_000000014117F910& tInvitation) { sub_000000014109DE40(pInvitations->sub_00000001410C17C0(tAccount))->CopyFrom(tInvitation); }
    __forceinline void KeepBy(Message_00000001410F1350 tAccount, const Message_000000014117F910& tInvitation) { sub_000000014109DE40(pInvitations->sub_00000001410C17C0(tAccount))->CopyFrom(tInvitation); }
    void sub_000000014109D3B0(const int& nError, const Message_141121AE0C& tRequest, const Message_141121AE0A& tAnswer, const Callback_14109D3B0& tCallback);
};

// The answer to a request: keeps the invitation under the account it is for, then passes the error on to the callback.
// 0x000000014109D3B0
void Owner_14109D3B0::sub_000000014109D3B0(const int& nError, const Message_141121AE0C& tRequest, const Message_141121AE0A& tAnswer, const Callback_14109D3B0& tCallback)
{
    if (nError == 0)
    {
        Message_00000001410F1350 tAccount(tAnswer.member().account());
        const Message_000000014117F910& tInvitation = tRequest.invitation();
        Message_000000014117F910* pTo = sub_000000014109DE40(pInvitations->sub_00000001410C17C0(tAccount));
        pTo->CopyFrom(tInvitation);
    }
    if (tCallback.Get() != nullptr)
    {
        int n = nError;
        tCallback(n);
    }
}
