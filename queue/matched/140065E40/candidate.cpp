struct IMessage_140065E40
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern const char g_000000014165C948[];   // 0x000000014165C948
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Base_140065E40
{
    const void* pVtbl;
    ~Base_140065E40() { pVtbl = g_000000014167F0C8; }
};

struct Metadata_140065E40
{
    void* pData;                        // 0x08
    ~Metadata_140065E40() { sub_0000000140A02FE0(this); }
};

struct Owned_1406A91E0 : Base_140065E40
{
    Metadata_140065E40 tMetadata;       // 0x08
    char aUnk10[0x08];                  // 0x10
    IMessage_140065E40* pChild;         // 0x18
    char aUnk20[0x20];                  // 0x20
    ~Owned_1406A91E0();
};

extern Owned_1406A91E0* D2RServicesLoginAttempt_default_instance_;   // 0x0000000141CEDB18

inline Owned_1406A91E0::~Owned_1406A91E0()
{
    if (this == D2RServicesLoginAttempt_default_instance_)
        pVtbl = g_000000014165C948;
    else
    {
        pVtbl = g_000000014165C948;
        if (pChild)
            pChild->DeletingDestructor(1);
    }
}

// Destroys every message in [pFirst, pLast).
// 0x0000000140065E40
void sub_0000000140065E40(Owned_1406A91E0* pFirst, Owned_1406A91E0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Owned_1406A91E0();
}
