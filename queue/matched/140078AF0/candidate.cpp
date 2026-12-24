struct Handle_140078AF0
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

class Table_140078AF0
{
public:
    Handle_140078AF0 sub_0000000140078AF0(Handle_140078AF0* pHandle);
};

// Takes the handle's id, then returns the id its entry forwards to, releasing both.
// 0x0000000140078AF0
Handle_140078AF0 Table_140078AF0::sub_0000000140078AF0(Handle_140078AF0* pHandle)
{
    int nId = pHandle->nId;
    pHandle->nId = 0;
    Handle_140078AF0 tResult;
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
