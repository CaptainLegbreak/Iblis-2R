struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

struct String_0000000140037770;
String_140088E90* sub_0000000140BC5040(String_0000000140037770* pResult, int nValue);   // 0x0000000140BC5040
// iblis: differs returns pResult in rax, which the caller hands on

double sub_0000000141584370(const char* szText);   // 0x0000000141584370
// iblis: differs atof: the verified unit declares it as a void forwarder; here its double result is read
int sub_00000001415762C0(const char* szText);   // 0x00000001415762C0

struct CVar_1407CEAA0
{
    const char* szName;                     // 0x00
    char unk0x08[0x78 - 0x08];
    unsigned int nFlags;                    // 0x78
    int nRevision;                          // 0x7C
    float fMin;                             // 0x80
    float fMax;                             // 0x84
    String_140088E90 tValue;                // 0x88
    float fValue;                           // 0xB0
    int nValue;                             // 0xB4
};

// Sets a cvar from an int: clamps it to the cvar's range when it has one, stores its text as the value, reparses
// the text as a float and an int and marks the cvar changed.
// 0x00000001407CEAA0
void sub_00000001407CEAA0(CVar_1407CEAA0* pCVar, int nValue)
{
    if (pCVar->fMin != pCVar->fMax)
    {
        int nMin = (int)pCVar->fMin;
        int nMax = (int)pCVar->fMax;
        if (nValue < nMin)
            nValue = nMin;
        else if (nMax < nValue)
            nValue = nMax;
    }
    String_140088E90 tText;
    pCVar->tValue.MoveFrom(*sub_0000000140BC5040((String_0000000140037770*)&tText, nValue));
    if ((tText.nCapacity & 0x8000000000000000ULL) == 0)
    {
        void* pMemory = tText.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
    pCVar->fValue = (float)sub_0000000141584370(pCVar->tValue.pData);
    pCVar->nValue = sub_00000001415762C0(pCVar->tValue.pData);
    pCVar->nFlags |= 0x10000;
}
