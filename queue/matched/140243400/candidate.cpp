// For a record of type 4, returns the pointer at +0x10 of the block at +0xA0 of its data, or null.
struct Block140243400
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

// 0x0000000140243400
void* sub_0000000140243400(const Rec14028A4F0* pRec)
{
    if (pRec && pRec->nType == 4 && pRec->pData)
    {
        Block140243400* pBlock = (Block140243400*)(pRec->pData + 0xa0);
        if (pBlock)
            return pBlock->pValue;
    }
    return nullptr;
}
