struct IMessage_141121520
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern void* g_00000001417E7DE8[];   // 0x00000001417E7DE8
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Base_141121520
{
    const void* pVtbl;
    ~Base_141121520() { pVtbl = g_000000014176C5F0; }
};

struct Metadata_141121520
{
    void* pData;                        // 0x08
    ~Metadata_141121520() { sub_0000000140A7CCF0(this); }
};

struct Message_141121520 : Base_141121520
{
    Metadata_141121520 tMetadata;       // 0x08
    char aUnk10[0x08];                  // 0x10
    IMessage_141121520* pChild;         // 0x18
    ~Message_141121520();
};

extern void* g_0000000141E101B0;   // 0x0000000141E101B0
// iblis: differs only compared by address here; typed as this message so the comparison with this needs no cast

inline Message_141121520::~Message_141121520()
{
    if (this == (Message_141121520*)g_0000000141E101B0)
        pVtbl = g_00000001417E7DE8;
    else
    {
        pVtbl = g_00000001417E7DE8;
        if (pChild)
            pChild->DeletingDestructor(1);
    }
}

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct IOwned_141121520
{
    virtual void Destroy(bool bFree);
};

// Tagged owner: bit 0 set means the value points at the owned object, clear means the object lives in place.
struct Holder_141121520
{
    Tagged14005F1C0 tTagged;            // 0x00
    char aUnk08[0x20];
    ~Holder_141121520()
    {
        IOwned_141121520* pOwned = tTagged.bHeap ? reinterpret_cast<IOwned_141121520*>(tTagged.nValue & ~1ull) : reinterpret_cast<IOwned_141121520*>(this);
        if (pOwned)
        {
            pOwned->Destroy(false);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

struct Outer_141121520
{
    Holder_141121520 tHolder;           // 0x00
    Message_141121520 tMessage;         // 0x28
    ~Outer_141121520();
};

// 0x0000000141121520
Outer_141121520::~Outer_141121520()
{
}
