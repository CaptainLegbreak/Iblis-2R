struct Handle_1400AF590
{
    int nId;    // 0x00
};

struct Entry_140087940
{
    unsigned char pad00[0x28];
    int nTarget;    // 0x28
};

void* sub_00000001400893F0(unsigned int nKey);   // 0x00000001400893F0
void sub_00000001400892B0(int nId);   // 0x00000001400892B0
void sub_0000000140064FB0();   // 0x0000000140064FB0

struct IResettable_1400AF590
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Reset() = 0;   // +0x10
};

extern char g_0000000141A24A90;   // 0x0000000141A24A90
extern char g_0000000141A04A30[];   // 0x0000000141A04A30
extern int g_0000000141D68240;   // 0x0000000141D68240

class Table_1400AF590
{
public:
    Handle_1400AF590 sub_00000001400AF590(Handle_1400AF590* pHandle);
};

// Takes the handle's id, resets both event objects (the second only in modes 0, 5 and 7), refreshes, then returns the id
// its entry forwards to, releasing both.
// 0x00000001400AF590
Handle_1400AF590 Table_1400AF590::sub_00000001400AF590(Handle_1400AF590* pHandle)
{
    int nId = pHandle->nId;
    pHandle->nId = 0;
    Handle_1400AF590 tResult;
    reinterpret_cast<IResettable_1400AF590*>(&g_0000000141A24A90)->Reset();
    if (g_0000000141D68240 == 0 || g_0000000141D68240 == 5 || g_0000000141D68240 == 7)
        reinterpret_cast<IResettable_1400AF590*>(g_0000000141A04A30)->Reset();
    sub_0000000140064FB0();
    Entry_140087940* pEntry = ((Entry_140087940*)sub_00000001400893F0(nId));
    if (pEntry == nullptr)
    {
        tResult.nId = 0;
    }
    else
    {
        int nTarget = pEntry->nTarget;
        pEntry->nTarget = 0;
        tResult.nId = nTarget;
        sub_00000001400892B0(0);
    }
    sub_00000001400892B0(nId);
    return tResult;
}
