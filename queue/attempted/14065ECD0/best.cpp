struct Handle_14065ECD0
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
extern bool g_0000000141E076D9;   // 0x0000000141E076D9
extern bool g_0000000141E076DB;   // 0x0000000141E076DB

class Table_14065ECD0
{
public:
    Handle_14065ECD0 sub_000000014065ECD0(Handle_14065ECD0* pHandle);
};

void sub_00000001405E4FD0(Table_14065ECD0* pThis);   // 0x00000001405E4FD0
void sub_0000000140C0A3F0();   // 0x0000000140C0A3F0

// Takes the handle's id, refreshes the table, keeps the flag only while the other flag is set, then returns the id its entry forwards to, releasing both.
// 0x000000014065ECD0
Handle_14065ECD0 Table_14065ECD0::sub_000000014065ECD0(Handle_14065ECD0* pHandle)
{
    int nId = pHandle->nId;
    pHandle->nId = 0;
    Handle_14065ECD0 tResult;
    sub_00000001405E4FD0(this);
    sub_0000000140C0A3F0();
    g_0000000141E076DB = !g_0000000141E076D9 ? false : g_0000000141E076DB;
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
