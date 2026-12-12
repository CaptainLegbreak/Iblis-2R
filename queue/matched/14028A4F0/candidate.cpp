// For a record of type 4, returns the pointer at +0x10 of the block at +0xA0 of its data, or null.
struct Block14028A4F0
{
    char unk0x00[0x10];
    void* pValue;   // +0x10
};

struct Rec14028A4F0
{
    int nType;
    int nUnk4;
    long long nUnk8;
    char* pData;    // +0x10
};

// 0x000000014028A4F0
void* sub_000000014028A4F0(const Rec14028A4F0* pRec)
{
    if (pRec && pRec->nType == 4 && pRec->pData)
    {
        Block14028A4F0* pBlock = (Block14028A4F0*)(pRec->pData + 0xa0);
        if (pBlock)
            return pBlock->pValue;
    }
    return nullptr;
}
