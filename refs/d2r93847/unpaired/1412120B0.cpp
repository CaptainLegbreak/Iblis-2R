struct sub_00000001412120B0_Holder
{
    void* pMemory;                                   // +0x00
    void* pEnd;                                      // +0x08
};

void operator delete(void* pMemory) noexcept;   // 0x00000001407E63C0
// iblis: differs the unsized operator delete folds into the sized one's address; this caller passes no size

// 0x00000001412120B0
void sub_00000001412120B0(sub_00000001412120B0_Holder* pHolder)
{
    if (pHolder->pMemory)
    {
        operator delete(pHolder->pMemory);
    }

    pHolder->pMemory = nullptr;
    pHolder->pEnd = nullptr;
}
