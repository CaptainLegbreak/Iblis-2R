struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
void sub_000000014005CDB0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDB0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140B40520(const char* szText);   // 0x0000000140B40520
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct String_140615DA0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;   // top bit set: the buffer is not owned
    char aInline[0x10];
    String_140615DA0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    ~String_140615DA0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Text_140615DA0
{
    char* pData;
    unsigned long long nSize;
    String_140615DA0 Substr(unsigned long long nPos, unsigned long long nCount) const
    {
        unsigned long long nLeft = nSize - nPos;
        return String_140615DA0(pData + nPos, nCount >= nLeft ? nLeft : nCount);
    }
};

struct Edit_140615DA0
{
    char unk0x000[0x558];
    Text_140615DA0 tText;                   // 0x558
    char unk0x568[0x6A8 - 0x568];
    unsigned int nSelectionStart;           // 0x6A8
    unsigned int nSelectionEnd;             // 0x6AC
};

// Passes the selected part of the text to 0x140B40520.
// 0x0000000140615DA0
void sub_0000000140615DA0(Edit_140615DA0* pEdit)
{
    String_140615DA0 tSelection = pEdit->tText.Substr(pEdit->nSelectionStart, pEdit->nSelectionEnd - pEdit->nSelectionStart + 1);
    sub_0000000140B40520(tSelection.pData);
}
