struct IMessage_140C19EE0
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern const char g_00000001416B82A0[];   // 0x00000001416B82A0
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Base_140C19EE0
{
    const void* pVtbl;
    ~Base_140C19EE0() { pVtbl = g_000000014167F0C8; }
};

struct Metadata_140C19EE0
{
    void* pData;                        // 0x08
    ~Metadata_140C19EE0() { sub_0000000140A02FE0(this); }
};

struct Element_140C08580 : Base_140C19EE0
{
    Metadata_140C19EE0 tMetadata;       // 0x08
    char aUnk10[0x08];                  // 0x10
    IMessage_140C19EE0* pChild;         // 0x18
    char aUnk20[0x10];                  // 0x20
    ~Element_140C08580();
};

extern Element_140C08580* LobbyActivityChanged_default_instance_;   // 0x0000000141CFC6A0

inline Element_140C08580::~Element_140C08580()
{
    if (this == LobbyActivityChanged_default_instance_)
        pVtbl = g_00000001416B82A0;
    else
    {
        pVtbl = g_00000001416B82A0;
        if (pChild)
            pChild->DeletingDestructor(1);
    }
}

// Destroys every message in [pFirst, pLast).
// 0x0000000140C19EE0
void sub_0000000140C19EE0(Element_140C08580* pFirst, Element_140C08580* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_140C08580();
}
