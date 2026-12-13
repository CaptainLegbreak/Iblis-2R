void sub_00000001405F8BC0(void* pRegistry, unsigned short nId);   // 0x00000001405F8BC0
extern void* g_0000000141E16170;   // 0x0000000141E16170
extern void* g_0000000141E16178;   // 0x0000000141E16178

struct Entry_1405F1DA0
{
    char unk0x00[0x04];
    short nId;                              // 0x04
    char unk0x06[0x14 - 0x06];
};

struct Object_1405F1DA0
{
    char unk0x00[0x42];
    unsigned short nId;                     // 0x42
    char unk0x44[0x50 - 0x44];
    int nEntries;                           // 0x50
    Entry_1405F1DA0* pEntries;              // 0x58
};

// Passes the object's id to the registry at 0x141E16178, then each positive entry id to the one at 0x141E16170.
// 0x00000001405F1DA0
void sub_00000001405F1DA0(Object_1405F1DA0* pObject)
{
    if (g_0000000141E16178)
        sub_00000001405F8BC0(g_0000000141E16178, pObject->nId);
    for (int i = 0; i < pObject->nEntries; ++i)
    {
        short nId = pObject->pEntries[i].nId;
        if (nId > 0)
            sub_00000001405F8BC0(g_0000000141E16170, nId);
    }
}
