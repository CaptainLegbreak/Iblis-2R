struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_140C90F30
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity;           // 0x10, top bit set: buffer not owned
    char aInline[0x10];                     // 0x18

    ~String_140C90F30()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* pMemory = (void*)pText;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Panel_140607800
{
    void sub_0000000140607800();   // 0x0000000140607800
    char aUnk00[0x88];
    char tName[0x230 - 0x88];   // 0x88
    int nValue;                 // 0x230
};

String_140C90F30* sub_00000001400C03C0(String_140C90F30* pOut, int nValue);   // 0x00000001400C03C0
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// Sets the name at +0x88 to the text of the value at +0x230, then refreshes the object.
// 0x0000000140C90F30
void sub_0000000140C90F30(Panel_140607800* pThis)
{
    String_140C90F30 tText;
    String_140C90F30* pText = sub_00000001400C03C0(&tText, pThis->nValue);
    ((String_1400357E0*)(pThis->tName))->assign(pText->pText, pText->nLength);
    pThis->sub_0000000140607800();
}
