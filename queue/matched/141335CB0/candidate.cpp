int sub_0000000141336810(void* pChild); // 0x0000000141336810

struct Node1413C4040
{
    char unk0x00[0x10];
    int nOwnSize;            // 0x10
    char unk0x14[0x20];
    int nTotalSize;          // 0x34
    void** ppChildren;       // 0x38
    int nChildren;           // 0x40

    int UpdateTotalSize();
};

// 0x0000000141335CB0
int Node1413C4040::UpdateTotalSize()
{
    int nTotal = nChildren;
    for (int i = 0; i < nChildren; ++i)
    {
        void* pChild = ppChildren[i];
        nTotal += sub_0000000141336810(pChild);
    }
    nTotal += nOwnSize;
    nTotalSize = nTotal;
    return nTotal;
}
