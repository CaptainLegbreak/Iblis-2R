struct IMessage_14006B5E0
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern const char g_000000014174A3B8[];   // 0x000000014174A3B8
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Base_14006B5E0
{
    const void* pVtbl;
    ~Base_14006B5E0() { pVtbl = g_000000014176C5F0; }
};

struct Metadata_14006B5E0
{
    void* pData;                        // 0x08
    ~Metadata_14006B5E0() { sub_0000000140A7CCF0(this); }
};

struct Owned_14071F050 : Base_14006B5E0
{
    Metadata_14006B5E0 tMetadata;       // 0x08
    char aUnk10[0x08];                  // 0x10
    IMessage_14006B5E0* pChild;         // 0x18
    char aUnk20[0x18];                  // 0x20
    ~Owned_14071F050();
};

extern Owned_14071F050* D2RServiceDisconnect_default_instance_;   // 0x0000000141DDCD50
// iblis: differs only compared by address against each element here; typed as this message so the comparison needs no cast

inline Owned_14071F050::~Owned_14071F050()
{
    if (this == D2RServiceDisconnect_default_instance_)
        pVtbl = g_000000014174A3B8;
    else
    {
        pVtbl = g_000000014174A3B8;
        if (pChild)
            pChild->DeletingDestructor(1);
    }
}

// Destroys every message in [pFirst, pLast).
// 0x000000014006B5E0
void sub_000000014006B5E0(Owned_14071F050* pFirst, Owned_14071F050* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Owned_14071F050();
}
