// A component's type id: the first call takes the next number from the shared counter.
extern int g_0000000141F6C978;   // 0x0000000141F6C978

struct Slot_1408B8A00
{
    char _unk0x00[0x20];
    void* pComponent;                   // 0x20
};

struct Components_1408B8A00
{
    Slot_1408B8A00* pBegin;             // 0x00
    Slot_1408B8A00* pEnd;               // 0x08

    void* Get();
};

// Returns this component type's slot entry, or null when the store has no slot for it.
// 0x00000001408B8A00
void* Components_1408B8A00::Get()
{
    static int s_nId = g_0000000141F6C978++;
    unsigned long long nIndex = static_cast<unsigned int>(s_nId);
    if (nIndex < static_cast<unsigned long long>(pEnd - pBegin))
    {
        if (void* p = pBegin[nIndex].pComponent)
            return p;
    }
    return nullptr;
}
