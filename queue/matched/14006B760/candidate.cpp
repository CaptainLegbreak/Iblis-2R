struct IMessage_14006B760
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern const char g_0000000141748A20[];   // 0x0000000141748A20
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Base_14006B760
{
    const void* pVtbl;
    ~Base_14006B760() { pVtbl = g_000000014176C5F0; }
};

struct Metadata_14006B760
{
    void* pData;                        // 0x08
    ~Metadata_14006B760() { sub_0000000140A7CCF0(this); }
};

struct Owned_140712390 : Base_14006B760
{
    Metadata_14006B760 tMetadata;       // 0x08
    char aUnk10[0x20];                  // 0x10
    IMessage_14006B760* pChild;         // 0x30
    char aUnk38[0x08];                  // 0x38
    ~Owned_140712390();
};

extern Owned_140712390* BGSLoginAttempt_default_instance_;   // 0x0000000141DDCD10
// iblis: differs only compared by address against each element here; typed as this message so the comparison needs no cast

inline Owned_140712390::~Owned_140712390()
{
    if (this == BGSLoginAttempt_default_instance_)
        pVtbl = g_0000000141748A20;
    else
    {
        pVtbl = g_0000000141748A20;
        if (pChild)
            pChild->DeletingDestructor(1);
    }
}

// Destroys every message in [pFirst, pLast).
// 0x000000014006B760
void sub_000000014006B760(Owned_140712390* pFirst, Owned_140712390* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Owned_140712390();
}
