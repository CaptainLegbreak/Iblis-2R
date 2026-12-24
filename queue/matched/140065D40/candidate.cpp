struct IMessage_140065D40
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern const char g_000000014165DB40[];   // 0x000000014165DB40
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Base_140065D40
{
    const void* pVtbl;
    ~Base_140065D40() { pVtbl = g_000000014167F0C8; }
};

struct Metadata_140065D40
{
    void* pData;                        // 0x08
    ~Metadata_140065D40() { sub_0000000140A02FE0(this); }
};

struct Owned_1406B0350 : Base_140065D40
{
    Metadata_140065D40 tMetadata;       // 0x08
    char aUnk10[0x08];                  // 0x10
    IMessage_140065D40* pChild;         // 0x18
    char aUnk20[0x28];                  // 0x20
    ~Owned_1406B0350();
};

extern Owned_1406B0350* BGSUtilQueryAttempt_default_instance_;   // 0x0000000141CEDB48

inline Owned_1406B0350::~Owned_1406B0350()
{
    if (this == BGSUtilQueryAttempt_default_instance_)
        pVtbl = g_000000014165DB40;
    else
    {
        pVtbl = g_000000014165DB40;
        if (pChild)
            pChild->DeletingDestructor(1);
    }
}

// Destroys every message in [pFirst, pLast).
// 0x0000000140065D40
void sub_0000000140065D40(Owned_1406B0350* pFirst, Owned_1406B0350* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Owned_1406B0350();
}
