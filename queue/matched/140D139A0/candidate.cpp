struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140D139A0
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity;           // 0x10, top bit set: buffer not owned
    char aInline[0x10];                     // 0x18

    ~String_140D139A0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* pMemory = (void*)pText;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Panel_1406770C0
{
    void sub_00000001406770C0();   // 0x00000001406770C0
    char aUnk00[0x88];
    char tName[0x230 - 0x88];   // 0x88
    int nValue;                 // 0x230
};

String_140D139A0* sub_00000001400D7BD0(String_140D139A0* pOut, int nValue);   // 0x00000001400D7BD0
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

// Sets the name at +0x88 to the text of the value at +0x230, then refreshes the object.
// 0x0000000140D139A0
void sub_0000000140D139A0(Panel_1406770C0* pThis)
{
    String_140D139A0 tText;
    String_140D139A0* pText = sub_00000001400D7BD0(&tText, pThis->nValue);
    ((String_140035890*)(pThis->tName))->assign(pText->pText, pText->nLength);
    pThis->sub_00000001406770C0();
}
