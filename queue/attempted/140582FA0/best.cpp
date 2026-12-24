void sub_0000000140589D90(void* pRegistry, unsigned short nId);   // 0x0000000140589D90
extern void* g_0000000141D26EF0;   // 0x0000000141D26EF0
extern void* g_0000000141D26EF8;   // 0x0000000141D26EF8

struct Entry_140582FA0
{
    char unk0x00[0x04];
    short nId;                              // 0x04
    char unk0x06[0x14 - 0x06];
};

struct Object_140582FA0
{
    char unk0x00[0x42];
    unsigned short nId;                     // 0x42
    char unk0x44[0x50 - 0x44];
    int nEntries;                           // 0x50
    Entry_140582FA0* pEntries;              // 0x58
};

// Passes the object's id to the registry at 0x141D26EF8, then each positive entry id to the one at 0x141D26EF0.
// 0x0000000140582FA0
void sub_0000000140582FA0(Object_140582FA0* pObject)
{
    if (g_0000000141D26EF8)
        sub_0000000140589D90(g_0000000141D26EF8, pObject->nId);
    for (int i = 0; i < pObject->nEntries; ++i)
    {
        short nId = pObject->pEntries[i].nId;
        if (nId > 0)
            sub_0000000140589D90(g_0000000141D26EF0, nId);
    }
}
