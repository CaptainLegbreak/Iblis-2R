struct Entry_141093CB0
{
    char _pad00[0x18];
    int nId;                        // 0x18
};

struct Source_141093CB0
{
    char _pad00[0x18];
    Entry_141093CB0* pEntry;        // 0x18
};

struct Owner_141093CB0
{
    char _pad000[0x2B8];
    unsigned int bFlag0 : 1;        // 0x2B8
    char _pad2BC[0x2C0 - 0x2BC];
    int nId;                        // 0x2C0
};

extern void* Identity_default_instance_;   // 0x0000000141D20718

// 0x0000000141093CB0
void sub_0000000141093CB0(Owner_141093CB0* pOwner, Source_141093CB0* pSource)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    [&]() -> void
    {
        Entry_141093CB0* pEntry = pSource->pEntry;
        if (!pEntry)
        {
            pEntry = ((Source_141093CB0*)Identity_default_instance_)->pEntry;
        }

        if (pEntry->nId == pOwner->nId)
        {
            pOwner->nId = 0;
            pOwner->bFlag0 = 0;
        }
    }();
}
