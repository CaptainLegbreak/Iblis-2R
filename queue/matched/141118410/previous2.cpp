struct Entry_141118410
{
    char _pad00[0x18];
    int nId;                        // 0x18
};

struct Source_141118410
{
    char _pad00[0x18];
    Entry_141118410* pEntry;        // 0x18
};

struct Owner_141118410
{
    char _pad000[0x2B8];
    unsigned int bFlag0 : 1;        // 0x2B8
    char _pad2BC[0x2C0 - 0x2BC];
    int nId;                        // 0x2C0
};

extern void* Identity_default_instance_;   // 0x0000000141E0F938
// iblis: differs this unit's own view of the types; same registers and sizes

// 0x0000000141118410
void sub_0000000141118410(Owner_141118410* pOwner, Source_141118410* pSource)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    [&]() -> void
    {
        Entry_141118410* pEntry = pSource->pEntry;
        if (!pEntry)
        {
            pEntry = ((Source_141118410*)Identity_default_instance_)->pEntry;
        }

        if (pEntry->nId == pOwner->nId)
        {
            pOwner->nId = 0;
            pOwner->bFlag0 = 0;
        }
    }();
}
