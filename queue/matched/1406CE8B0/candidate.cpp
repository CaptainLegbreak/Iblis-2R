struct Handle_1406CE8B0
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
extern bool g_0000000141EF6941;   // 0x0000000141EF6941
extern bool g_0000000141EF6943;   // 0x0000000141EF6943

class Table_1406CE8B0
{
public:
    Handle_1406CE8B0 sub_00000001406CE8B0(Handle_1406CE8B0* pHandle);
};

void sub_00000001406548F0(Table_1406CE8B0* pThis);   // 0x00000001406548F0
void sub_00000001406CE1C0();   // 0x00000001406CE1C0

// Takes the handle's id, refreshes the table, keeps the flag only while the other flag is set, then returns the id its entry forwards to, releasing both.
// 0x00000001406CE8B0
Handle_1406CE8B0 Table_1406CE8B0::sub_00000001406CE8B0(Handle_1406CE8B0* pHandle)
{
    int nId = pHandle->nId;
    pHandle->nId = 0;
    Handle_1406CE8B0 tResult;
    sub_00000001406548F0(this);
    sub_00000001406CE1C0();
    g_0000000141EF6943 = !g_0000000141EF6941 ? false : g_0000000141EF6943;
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
