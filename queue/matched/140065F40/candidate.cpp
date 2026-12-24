struct IMessage_140065F40
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern const char g_000000014165BE20[];   // 0x000000014165BE20
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Base_140065F40
{
    const void* pVtbl;
    ~Base_140065F40() { pVtbl = g_000000014167F0C8; }
};

struct Metadata_140065F40
{
    void* pData;                        // 0x08
    ~Metadata_140065F40() { sub_0000000140A02FE0(this); }
};

struct Owned_1406A2690 : Base_140065F40
{
    Metadata_140065F40 tMetadata;       // 0x08
    char aUnk10[0x20];                  // 0x10
    IMessage_140065F40* pChild;         // 0x30
    char aUnk38[0x08];                  // 0x38
    ~Owned_1406A2690();
};

extern Owned_1406A2690* BGSLoginAttempt_default_instance_;   // 0x0000000141CEDB00

inline Owned_1406A2690::~Owned_1406A2690()
{
    if (this == BGSLoginAttempt_default_instance_)
        pVtbl = g_000000014165BE20;
    else
    {
        pVtbl = g_000000014165BE20;
        if (pChild)
            pChild->DeletingDestructor(1);
    }
}

// Destroys every message in [pFirst, pLast).
// 0x0000000140065F40
void sub_0000000140065F40(Owned_1406A2690* pFirst, Owned_1406A2690* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Owned_1406A2690();
}
