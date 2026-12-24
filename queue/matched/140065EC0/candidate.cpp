struct IMessage_140065EC0
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern const char g_000000014165DD98[];   // 0x000000014165DD98
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Base_140065EC0
{
    const void* pVtbl;
    ~Base_140065EC0() { pVtbl = g_000000014167F0C8; }
};

struct Metadata_140065EC0
{
    void* pData;                        // 0x08
    ~Metadata_140065EC0() { sub_0000000140A02FE0(this); }
};

struct Owned_1406B1570 : Base_140065EC0
{
    Metadata_140065EC0 tMetadata;       // 0x08
    char aUnk10[0x08];                  // 0x10
    IMessage_140065EC0* pChild;         // 0x18
    char aUnk20[0x18];                  // 0x20
    ~Owned_1406B1570();
};

extern Owned_1406B1570* BGSDisconnect_default_instance_;   // 0x0000000141CEDB50

inline Owned_1406B1570::~Owned_1406B1570()
{
    if (this == BGSDisconnect_default_instance_)
        pVtbl = g_000000014165DD98;
    else
    {
        pVtbl = g_000000014165DD98;
        if (pChild)
            pChild->DeletingDestructor(1);
    }
}

// Destroys every message in [pFirst, pLast).
// 0x0000000140065EC0
void sub_0000000140065EC0(Owned_1406B1570* pFirst, Owned_1406B1570* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Owned_1406B1570();
}
