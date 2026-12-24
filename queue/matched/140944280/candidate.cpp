struct D2Interface14092C060Strc
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

extern D2Interface14092C060Strc* g_0000000141E36910;   // 0x0000000141E36910

struct Text_140944280
{
    char* pData;                    // 0x00
    long long nLength;              // 0x08
    long long nCapacity;            // 0x10, negative when the text is not owned
};

// Frees a heap text object and its buffer.
// 0x0000000140944280
void sub_0000000140944280(Text_140944280* pText)
{
    if (pText->nCapacity >= 0)
    {
        g_0000000141E36910->Free(pText->pData);
        pText->pData = nullptr;
    }
    g_0000000141E36910->Free(pText);
}
