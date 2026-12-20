struct IMessage_140C95810
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern const char g_00000001417A5818[];   // 0x00000001417A5818
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Base_140C95810
{
    const void* pVtbl;
    ~Base_140C95810() { pVtbl = g_000000014176C5F0; }
};

struct Metadata_140C95810
{
    void* pData;                        // 0x08
    ~Metadata_140C95810() { sub_0000000140A7CCF0(this); }
};

struct Element_140C83EB0 : Base_140C95810
{
    Metadata_140C95810 tMetadata;       // 0x08
    char aUnk10[0x08];                  // 0x10
    IMessage_140C95810* pChild;         // 0x18
    char aUnk20[0x10];                  // 0x20
    ~Element_140C83EB0();
};

extern Element_140C83EB0* g_0000000141DEB8D0;   // 0x0000000141DEB8D0
// iblis: differs only compared by address against each element here; typed as this message so the comparison needs no cast

inline Element_140C83EB0::~Element_140C83EB0()
{
    if (this == g_0000000141DEB8D0)
        pVtbl = g_00000001417A5818;
    else
    {
        pVtbl = g_00000001417A5818;
        if (pChild)
            pChild->DeletingDestructor(1);
    }
}

// Destroys every message in [pFirst, pLast).
// 0x0000000140C95810
void sub_0000000140C95810(Element_140C83EB0* pFirst, Element_140C83EB0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_140C83EB0();
}
