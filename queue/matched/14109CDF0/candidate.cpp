struct IMessage_14109CDF0
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern void* g_00000001416FA5E8[];   // 0x00000001416FA5E8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Base_14109CDF0
{
    const void* pVtbl;
    ~Base_14109CDF0() { pVtbl = g_000000014167F0C8; }
};

struct Metadata_14109CDF0
{
    void* pData;                        // 0x08
    ~Metadata_14109CDF0() { sub_0000000140A02FE0(this); }
};

struct Message_14109CDF0 : Base_14109CDF0
{
    Metadata_14109CDF0 tMetadata;       // 0x08
    char aUnk10[0x08];                  // 0x10
    IMessage_14109CDF0* pChild;         // 0x18
    ~Message_14109CDF0();
};

extern void* g_0000000141D20F78;   // 0x0000000141D20F78
// iblis: differs only compared by address here; typed as this message so the comparison with this needs no cast

inline Message_14109CDF0::~Message_14109CDF0()
{
    if (this == (Message_14109CDF0*)g_0000000141D20F78)
        pVtbl = g_00000001416FA5E8;
    else
    {
        pVtbl = g_00000001416FA5E8;
        if (pChild)
            pChild->DeletingDestructor(1);
    }
}

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct IOwned_14109CDF0
{
    virtual void Destroy(bool bFree);
};

// Tagged owner: bit 0 set means the value points at the owned object, clear means the object lives in place.
struct Holder_14109CDF0
{
    Tagged14005F1C0 tTagged;            // 0x00
    char aUnk08[0x20];
    ~Holder_14109CDF0()
    {
        IOwned_14109CDF0* pOwned = tTagged.bHeap ? reinterpret_cast<IOwned_14109CDF0*>(tTagged.nValue & ~1ull) : reinterpret_cast<IOwned_14109CDF0*>(this);
        if (pOwned)
        {
            pOwned->Destroy(false);
            sub_000000014005EF70(&tTagged);
        }
    }
};

struct Outer_14109CDF0
{
    Holder_14109CDF0 tHolder;           // 0x00
    Message_14109CDF0 tMessage;         // 0x28
    ~Outer_14109CDF0();
};

// 0x000000014109CDF0
Outer_14109CDF0::~Outer_14109CDF0()
{
}
