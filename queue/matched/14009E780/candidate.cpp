struct Handle_14009E780
{
    int nId;    // 0x00
};

struct Entry_140078AF0
{
    unsigned char pad00[0x28];
    int nTarget;    // 0x28
};

void* sub_000000014007A5A0(unsigned int nKey);   // 0x000000014007A5A0
void sub_000000014007A460(int nId);   // 0x000000014007A460
void sub_00000001400600B0();   // 0x00000001400600B0

struct IResettable_14009E780
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Reset() = 0;   // +0x10
};

extern char g_0000000141935890;   // 0x0000000141935890
extern char g_0000000141915830[];   // 0x0000000141915830
extern int g_0000000141C7909C;   // 0x0000000141C7909C

class Table_14009E780
{
public:
    Handle_14009E780 sub_000000014009E780(Handle_14009E780* pHandle);
};

// Takes the handle's id, resets both event objects (the second only in modes 0, 5 and 7), refreshes, then returns the id
// its entry forwards to, releasing both.
// 0x000000014009E780
Handle_14009E780 Table_14009E780::sub_000000014009E780(Handle_14009E780* pHandle)
{
    int nId = pHandle->nId;
    pHandle->nId = 0;
    Handle_14009E780 tResult;
    reinterpret_cast<IResettable_14009E780*>(&g_0000000141935890)->Reset();
    if (g_0000000141C7909C == 0 || g_0000000141C7909C == 5 || g_0000000141C7909C == 7)
        reinterpret_cast<IResettable_14009E780*>(g_0000000141915830)->Reset();
    sub_00000001400600B0();
    Entry_140078AF0* pEntry = ((Entry_140078AF0*)sub_000000014007A5A0(nId));
    if (pEntry == nullptr)
    {
        tResult.nId = 0;
    }
    else
    {
        int nTarget = pEntry->nTarget;
        pEntry->nTarget = 0;
        tResult.nId = nTarget;
        sub_000000014007A460(0);
    }
    sub_000000014007A460(nId);
    return tResult;
}
