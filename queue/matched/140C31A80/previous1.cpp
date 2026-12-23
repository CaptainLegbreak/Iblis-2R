struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;           // 0x10  top bit: pData is the local buffer
    unsigned long long bInline : 1;
};
void sub_000000014005CEC0(String_140035890* pString, unsigned long long nCapacity);   // 0x000000014005CEC0

struct Slot_140C31A80
{
    unsigned long long nScale;              // 0x00
    char unk0x08[0x20];
};

struct Object_140C31A80
{
    String_140035890 tName;                 // 0x00
    char aInline[0x40];                     // 0x18
    Slot_140C31A80 aSlots[4];               // 0x58
    int nCount;                             // 0xF8
};

// Constructs the object: an empty name with a 64-byte local buffer, four slots with scale 1, and a zero count.
// 0x0000000140C31A80
Object_140C31A80* sub_0000000140C31A80(Object_140C31A80* pThis)
{
    pThis->tName.nSize = 0;
    pThis->tName.pData = pThis->aInline;
    pThis->tName.nCapacity = 15;
    pThis->tName.bInline = 1;
    pThis->tName.pData[0] = '\0';
    pThis->tName.nCapacity |= 0x3F;
    sub_000000014005CEC0(&pThis->tName, 0);
    pThis->tName.pData[0] = '\0';
    pThis->tName.nSize = 0;
    pThis->aSlots[0].nScale = 1;
    pThis->aSlots[1].nScale = 1;
    pThis->aSlots[2].nScale = 1;
    pThis->aSlots[3].nScale = 1;
    pThis->nCount = 0;
    return pThis;
}
