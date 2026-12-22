struct D2Object140C60C80Strc
{
    char pad0x00[0x18];
    void* p18;                          // 0x18
};

extern D2Object140C60C80Strc* g_0000000141E0F9C0;   // 0x0000000141E0F9C0

class IReady_1411A7AA0
{
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual bool IsReady();
};

struct Entry_1411A7AA0
{
    char pad_0000[0x10];            // 0x00
    unsigned char nFlags;           // 0x10
    char pad_0011[0x7];             // 0x11
    IReady_1411A7AA0* pSource;      // 0x18
    char pad_0020[0x30];            // 0x20
    IReady_1411A7AA0* pTarget;      // 0x50
    int nType;                      // 0x58
};

// 0x00000001411A7AA0
bool sub_00000001411A7AA0(Entry_1411A7AA0* pEntry)
{
    if (pEntry->nFlags & 1)
    {
        IReady_1411A7AA0* pSource = pEntry->pSource;
        if (!pSource)
        {
            pSource = (IReady_1411A7AA0*)g_0000000141E0F9C0->p18;
        }
        if (!pSource->IsReady())
        {
            return false;
        }
    }
    if (pEntry->nType == 0x6E && !pEntry->pTarget->IsReady())
    {
        return false;
    }
    return true;
}
