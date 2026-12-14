struct Handle_140087940
{
    int nId;    // 0x00
};

struct Entry_140087940
{
    unsigned char pad00[0x28];
    int nTarget;    // 0x28
};

Entry_140087940* sub_00000001400893F0(int nId);   // 0x00000001400893F0
void sub_00000001400892B0(int nId);   // 0x00000001400892B0

extern int g_0000000141D684C8;   // 0x0000000141D684C8
extern int g_0000000141D684CC;   // 0x0000000141D684CC
extern int g_0000000141ECE2FC;   // 0x0000000141ECE2FC
extern int g_0000000141ECE414;   // 0x0000000141ECE414

struct OwnedId_140087610
{
    int nId;
    ~OwnedId_140087610() { sub_00000001400892B0(nId); }
};

class Table_140087610
{
public:
    Handle_140087940 sub_0000000140087610(Handle_140087940* pHandle);

    char pad00[0x08];
    int nDepth;     // 0x08
};

// Takes the handle's id. On the first, outermost call the id is returned as is; on a nested call the matching
// flag is raised and the id its entry forwards to is returned instead, releasing the id.
// 0x0000000140087610
Handle_140087940 Table_140087610::sub_0000000140087610(Handle_140087940* pHandle)
{
    OwnedId_140087610 tId;
    tId.nId = pHandle->nId;
    pHandle->nId = 0;
    Handle_140087940 tResult;
    if (nDepth++ == 0)
    {
        tResult.nId = tId.nId;
        tId.nId = 0;
        return tResult;
    }
    if (g_0000000141D684C8 != 0)
        g_0000000141ECE2FC = 1;
    else if (g_0000000141D684CC != 0)
        g_0000000141ECE414 = 1;
    Entry_140087940* pEntry = sub_00000001400893F0(tId.nId);
    if (pEntry == nullptr)
    {
        tResult.nId = 0;
    }
    else
    {
        OwnedId_140087610 tTarget;
        tTarget.nId = pEntry->nTarget;
        pEntry->nTarget = 0;
        tResult.nId = tTarget.nId;
        tTarget.nId = 0;
    }
    return tResult;
}
