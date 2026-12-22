extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

struct Handle_1400AF6A0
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

// 0x0000000141ECE420
extern int g_0000000141ECE420;
// 0x0000000141ECE424
extern unsigned long g_0000000141ECE424;

class Table_1400AF6A0
{
public:
    Handle_1400AF6A0 sub_00000001400AF6A0(Handle_1400AF6A0* pHandle);
};

// Takes the handle's id, resets the stored tick pair, then returns the id its entry forwards to, releasing both.
// 0x00000001400AF6A0
Handle_1400AF6A0 Table_1400AF6A0::sub_00000001400AF6A0(Handle_1400AF6A0* pHandle)
{
    int nId = pHandle->nId;
    pHandle->nId = 0;
    unsigned long nTick = GetTickCount();
    g_0000000141ECE420 = 0;
    g_0000000141ECE424 = nTick;
    Handle_1400AF6A0 tResult;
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
