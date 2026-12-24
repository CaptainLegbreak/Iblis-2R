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
long sub_00000001414F3ABC(const char* pString, char** ppEnd, int nBase);   // 0x00000001414F3ABC

struct String_14061BED0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;   // top bit set: the buffer is not owned
    char aInline[0x10];
    String_14061BED0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    ~String_14061BED0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Text_14061BED0
{
    char* pData;
    unsigned long long nSize;
    String_14061BED0 Copy() const { return String_14061BED0(pData, nSize); }
    String_14061BED0 Substr(unsigned long long nPos, unsigned long long nCount) const
    {
        unsigned long long nLeft = nSize - nPos;
        return String_14061BED0(pData + nPos, nCount >= nLeft ? nLeft : nCount);
    }
};

struct Edit_14061BED0
{
    char unk0x000[0x558];
    Text_14061BED0 tText;                   // 0x558
    char unk0x568[0x6A8 - 0x568];
    unsigned int nSelectionStart;           // 0x6A8
    unsigned int nSelectionEnd;             // 0x6AC
    char unk0x6B0[0x12E8 - 0x6B0];
    bool bHasValue;                         // 0x12E8
};

void sub_000000014061BE10(Edit_14061BED0* pEdit, int nValue);   // 0x000000014061BE10

// Parses the text as a decimal number and passes it to 0x14061BE10; an empty text clears the value flag.
// 0x000000014061BED0
void sub_000000014061BED0(Edit_14061BED0* pEdit)
{
    String_14061BED0 tText = pEdit->tText.Copy();
    if (tText.nSize)
        sub_000000014061BE10(pEdit, sub_00000001414F3ABC(tText.pData, nullptr, 10));
    else
        pEdit->bHasValue = false;
}
