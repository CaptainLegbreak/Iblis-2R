// Ported by tools/clone_port.py from the verified 0x00000001413C4040 (Node1413C4040::UpdateTotalSize): the same code once relocations are masked.
int sub_00000001413F6E80(void* pChild); // 0x00000001413F6E80

struct Node1413C4040
{
    char unk0x00[0x10];
    int nOwnSize;            // 0x10
    char unk0x14[0x20];
    int nTotalSize;          // 0x34
    void** ppChildren;       // 0x38
    int nChildren;           // 0x40

    int sub_0000000141421FB0();
};

// 0x0000000141421FB0
int Node1413C4040::sub_0000000141421FB0()
{
    int nTotal = nChildren;
    for (int i = 0; i < nChildren; ++i)
    {
        void* pChild = ppChildren[i];
        nTotal += sub_00000001413F6E80(pChild);
    }
    nTotal += nOwnSize;
    nTotalSize = nTotal;
    return nTotal;
}
