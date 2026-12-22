// 0x0000000140BCFFD0  copy-assigns a block that keeps pointers into its own buffer: frees the old buffer, copies the
// other's buffer into a new one, and rebases each pointer into the new buffer (null stays null).
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

struct IAllocator_140BCFFD0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Block_140BCFFD0
{
    char* p00;                              // 0x00
    char* p08;                              // 0x08
    char* p10;                              // 0x10
    unsigned int n18;                       // 0x18
    char* p20;                              // 0x20
    char* p28;                              // 0x28
    char* p30;                              // 0x30
    char* pBuffer;                          // 0x38
    unsigned long long nSize;               // 0x40
    IAllocator_140BCFFD0* pAllocator;       // 0x48

    char* Rebase(const Block_140BCFFD0& tOther, char* p) const
    {
        return p ? pBuffer - tOther.pBuffer + p : 0;
    }
    void Assign(const Block_140BCFFD0& tOther);
};

// 0x0000000140BCFFD0
void Block_140BCFFD0::Assign(const Block_140BCFFD0& tOther)
{
    pAllocator->Free(pBuffer);
    nSize = tOther.nSize;
    if (tOther.pBuffer)
    {
        pBuffer = (char*)pAllocator->Alloc(nSize, 16);
        memcpy(pBuffer, tOther.pBuffer, nSize);
        p00 = Rebase(tOther, tOther.p00);
        p08 = Rebase(tOther, tOther.p08);
        p10 = Rebase(tOther, tOther.p10);
        n18 = tOther.n18;
        p20 = Rebase(tOther, tOther.p20);
        p28 = Rebase(tOther, tOther.p28);
        p30 = Rebase(tOther, tOther.p30);
    }
    else
    {
        pBuffer = 0;
        p00 = 0;
        p08 = 0;
        p10 = 0;
        n18 = 0;
        p20 = 0;
        p28 = 0;
        p30 = 0;
    }
}
