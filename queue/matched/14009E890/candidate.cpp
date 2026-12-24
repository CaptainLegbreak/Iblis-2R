extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

struct Handle_14009E890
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

// 0x0000000141DDF148
extern int g_0000000141DDF148;
// 0x0000000141DDF14C
extern unsigned long g_0000000141DDF14C;

class Table_14009E890
{
public:
    Handle_14009E890 sub_000000014009E890(Handle_14009E890* pHandle);
};

// Takes the handle's id, resets the stored tick pair, then returns the id its entry forwards to, releasing both.
// 0x000000014009E890
Handle_14009E890 Table_14009E890::sub_000000014009E890(Handle_14009E890* pHandle)
{
    int nId = pHandle->nId;
    pHandle->nId = 0;
    unsigned long nTick = GetTickCount();
    g_0000000141DDF148 = 0;
    g_0000000141DDF14C = nTick;
    Handle_14009E890 tResult;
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
