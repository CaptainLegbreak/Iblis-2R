struct IMessage_14006B560
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern const char g_000000014174A718[];   // 0x000000014174A718
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Base_14006B560
{
    const void* pVtbl;
    ~Base_14006B560() { pVtbl = g_000000014176C5F0; }
};

struct Metadata_14006B560
{
    void* pData;                        // 0x08
    ~Metadata_14006B560() { sub_0000000140A7CCF0(this); }
};

struct Owned_140720050 : Base_14006B560
{
    Metadata_14006B560 tMetadata;       // 0x08
    char aUnk10[0x08];                  // 0x10
    IMessage_14006B560* pChild;         // 0x18
    char aUnk20[0x28];                  // 0x20
    ~Owned_140720050();
};

extern Owned_140720050* BGSUtilQueryAttempt_default_instance_;   // 0x0000000141DDCD58
// iblis: differs only compared by address against each element here; typed as this message so the comparison needs no cast

inline Owned_140720050::~Owned_140720050()
{
    if (this == BGSUtilQueryAttempt_default_instance_)
        pVtbl = g_000000014174A718;
    else
    {
        pVtbl = g_000000014174A718;
        if (pChild)
            pChild->DeletingDestructor(1);
    }
}

// Destroys every message in [pFirst, pLast).
// 0x000000014006B560
void sub_000000014006B560(Owned_140720050* pFirst, Owned_140720050* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Owned_140720050();
}
