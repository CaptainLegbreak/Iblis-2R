struct D2Interface14092C060Strc
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

extern D2Interface14092C060Strc* g_0000000141F25B80;   // 0x0000000141F25B80

struct Text_1409B6ED0
{
    char* pData;                    // 0x00
    long long nLength;              // 0x08
    long long nCapacity;            // 0x10, negative when the text is not owned
};

// Frees a heap text object and its buffer.
// 0x00000001409B6ED0
void sub_00000001409B6ED0(Text_1409B6ED0* pText)
{
    if (pText->nCapacity >= 0)
    {
        g_0000000141F25B80->Free(pText->pData);
        pText->pData = nullptr;
    }
    g_0000000141F25B80->Free(pText);
}
