struct Handle_140087940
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

class Table_140087940
{
public:
    Handle_140087940 sub_0000000140087940(Handle_140087940* pHandle);
};

// Takes the handle's id, then returns the id its entry forwards to, releasing both.
// 0x0000000140087940
Handle_140087940 Table_140087940::sub_0000000140087940(Handle_140087940* pHandle)
{
    int nId = pHandle->nId;
    pHandle->nId = 0;
    Handle_140087940 tResult;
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
