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

struct Object_140D73900 : Base_140C95810
{
    Metadata_140C95810 tMetadata;       // 0x08
    char aUnk10[0x08];                  // 0x10
    IMessage_140C95810* pChild;         // 0x18
    char aUnk20[0x10];                  // 0x20
    ~Object_140D73900();
};

extern Object_140D73900* LobbyActivityChanged_default_instance_;   // 0x0000000141DEB8D0
// iblis: differs only compared by address against each element here; typed as this message so the comparison needs no cast

inline Object_140D73900::~Object_140D73900()
{
    if (this == LobbyActivityChanged_default_instance_)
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
void sub_0000000140C95810(Object_140D73900* pFirst, Object_140D73900* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Object_140D73900();
}
