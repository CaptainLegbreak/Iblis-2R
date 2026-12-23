struct IMessage_14006B660
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern const char g_0000000141749538[];   // 0x0000000141749538
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Base_14006B660
{
    const void* pVtbl;
    ~Base_14006B660() { pVtbl = g_000000014176C5F0; }
};

struct Metadata_14006B660
{
    void* pData;                        // 0x08
    ~Metadata_14006B660() { sub_0000000140A7CCF0(this); }
};

struct Owned_140718EE0 : Base_14006B660
{
    Metadata_14006B660 tMetadata;       // 0x08
    char aUnk10[0x08];                  // 0x10
    IMessage_14006B660* pChild;         // 0x18
    char aUnk20[0x20];                  // 0x20
    ~Owned_140718EE0();
};

extern Owned_140718EE0* D2RServicesLoginAttempt_default_instance_;   // 0x0000000141DDCD28
// iblis: differs only compared by address against each element here; typed as this message so the comparison needs no cast

inline Owned_140718EE0::~Owned_140718EE0()
{
    if (this == D2RServicesLoginAttempt_default_instance_)
        pVtbl = g_0000000141749538;
    else
    {
        pVtbl = g_0000000141749538;
        if (pChild)
            pChild->DeletingDestructor(1);
    }
}

// Destroys every message in [pFirst, pLast).
// 0x000000014006B660
void sub_000000014006B660(Owned_140718EE0* pFirst, Owned_140718EE0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Owned_140718EE0();
}
