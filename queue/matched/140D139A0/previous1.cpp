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

struct Target_0000000140CB3B10
{
    char aUnk00[0x88];
    char tName[0x230 - 0x88];   // 0x88
    int nValue;                 // 0x230
};

String_140D139A0* sub_00000001400D7BD0(String_140D139A0* pOut, int nValue);   // 0x00000001400D7BD0
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
void sub_00000001406770C0(Target_0000000140CB3B10* pTarget);   // 0x00000001406770C0

// Sets the name at +0x88 to the text of the value at +0x230, then refreshes the object.
// 0x0000000140D139A0
void sub_0000000140D139A0(Target_0000000140CB3B10* pThis)
{
    String_140D139A0 tText;
    String_140D139A0* pText = sub_00000001400D7BD0(&tText, pThis->nValue);
    sub_0000000140069E00(pThis->tName, pText->pText, pText->nLength);
    sub_00000001406770C0(pThis);
}
