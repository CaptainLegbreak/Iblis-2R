struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Speech_140173280
{
    unsigned short nId;                     // 0x00
    unsigned short unk0x02[7];
};
struct G
{
    void* unk0x00;
    Speech_140173280* pSpeeches;            // 0x08
    int nSpeeches;                          // 0x10
    int id;                                 // 0x14
    bool bRead;                             // 0x18
};
struct Entry_140172700
{
    char unk0x00[0x20];
};
extern G* g_0000000141EDAEB0;   // 0x0000000141EDAEB0
extern bool g_0000000141EDAEA0;   // 0x0000000141EDAEA0
extern bool g_0000000141EDAEA1;   // 0x0000000141EDAEA1
extern int g_0000000141EDAEA4;   // 0x0000000141EDAEA4
extern int g_0000000141EDAF5C;   // 0x0000000141EDAF5C
extern void* g_0000000141EDAFB8;   // 0x0000000141EDAFB8
extern void* g_0000000141EDB0C0;   // 0x0000000141EDB0C0
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
extern void* g_0000000141E148C8;   // 0x0000000141E148C8
extern unsigned long long g_0000000141E148D0;   // 0x0000000141E148D0

void sub_00000001400A1070(int nPanel, int nValue);   // 0x00000001400A1070
void sub_000000014017FEB0(int nNpcId);   // 0x000000014017FEB0
void sub_0000000140183680(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x0000000140183680
void* sub_0000000140172100();   // 0x0000000140172100
void sub_0000000140172700(Entry_140172700* pEntry);   // 0x0000000140172700
void sub_0000000140172B80();   // 0x0000000140172B80
// iblis: differs the same object, seen through the types this unit names
typedef void (*Callback_1401735E0)();
void sub_0000000140138340(void* pPanel, unsigned short nId, Callback_1401735E0 pfnCallback);   // 0x0000000140138340
void sub_0000000140138250(Callback_1401735E0 pfnCallback);   // 0x0000000140138250

// Clears what the current conversation remembers.
inline void ClearText()
{
    unsigned long long nValue = 0;
    sub_0000000140183680(g_0000000141EF6918, nullptr, &nValue);
}

// Plays one of the current NPC's texts in its panel, or leaves the conversation when there is no panel.
// 0x0000000140173280
void sub_0000000140173280(int id, bool b)
{
    if (!sub_0000000140172100())
    {
        g_0000000141EDAEA4 = 0;
        sub_000000014017FEB0(g_0000000141EDAF5C);
        sub_00000001400A1070(8, 0);
        return;
    }
    g_0000000141EDAEA0 = true;
    sub_0000000140138250(sub_0000000140172B80);
    sub_0000000140BB4BD0()->Free(g_0000000141EDB0C0);
    g_0000000141EDB0C0 = nullptr;
    ClearText();
    g_0000000141EDAFB8 = nullptr;
    g_0000000141EDAEB0->bRead = true;
    if (!g_0000000141EDAEA1)
    {
        for (unsigned long long i = 0; i < g_0000000141E148D0; ++i)
            sub_0000000140172700(&static_cast<Entry_140172700*>(g_0000000141E148C8)[i]);
        g_0000000141EDAEA1 = true;
        if (b)
            id = g_0000000141EDAEB0->id;
    }
    const unsigned short nId = g_0000000141EDAEB0->pSpeeches[id % g_0000000141EDAEB0->nSpeeches].nId;
    void* const pPanel = sub_0000000140172100();
    sub_0000000140138340(pPanel, nId, sub_0000000140172B80);
}
