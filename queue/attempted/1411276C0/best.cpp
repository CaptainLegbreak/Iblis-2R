// Reads a message from a source into a string, parses it and hands it on; false if any step fails.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Blizzard's string: its storage goes back to the allocator unless the text is in its own buffer.
struct String_1411276C0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is aBuffer
    char aBuffer[16];               // 0x18

    String_1411276C0() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { aBuffer[0] = 0; }
    ~String_1411276C0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

extern const char g_00000001417E9970[];   // 0x00000001417E9970
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140724520(void* p0);   // 0x0000000140724520
void sub_0000000140A7CCF0(void* p0);   // 0x0000000140A7CCF0

// The message (its deleting destructor is 0x1412688A0), built and destroyed inline.
struct Message_1412688A0
{
    const void* pVtbl;                  // 0x00
    void* pUnknownFields;               // 0x08
    unsigned int nHasBits;              // 0x10
    int nCachedSize;                    // 0x14
    void* pElements;                    // 0x18
    int nCurrentSize;                   // 0x20
    int nAllocatedSize;                 // 0x24
    int nTotalSize;                     // 0x28
    unsigned long long nField30;        // 0x30
    unsigned int nField38;              // 0x38
    float fField3C;                     // 0x3C

    Message_1412688A0()
    {
        pVtbl = g_00000001417E9970;
        pUnknownFields = nullptr;
        pElements = nullptr;
        nCurrentSize = 0;
        nAllocatedSize = 0;
        nTotalSize = 0;
        nHasBits = 0;
        nCachedSize = 0;
        nField30 = 1;
        nField38 = 0;
        fField3C = 0.0f;
    }
    ~Message_1412688A0()
    {
        pVtbl = g_00000001417E9970;
        sub_0000000140724520(&pElements);
        sub_0000000140A7CCF0(&pUnknownFields);
        pVtbl = g_000000014176C5F0;
    }
};

struct Source_1411276C0;

void* sub_0000000141133A10(const Source_1411276C0* pSource, int nUnused, String_1411276C0* pText);   // 0x0000000141133A10
bool sub_0000000140A7DEB0(const void* pData, int nSize, Message_1412688A0* pMessage);   // 0x0000000140A7DEB0
bool sub_000000014112C270(int nId, int nUnused, Message_1412688A0* pMessage, int nValue);   // 0x000000014112C270

// 0x00000001411276C0
bool sub_00000001411276C0(int nId, const Source_1411276C0* pSource, int nValue)
{
    bool bResult;
    String_1411276C0 tText;
    if (!sub_0000000141133A10(pSource, 0, &tText))
        bResult = false;
    else
    {
        Message_1412688A0 tMessage;
        if (!sub_0000000140A7DEB0(tText.pData, (int)tText.nSize, &tMessage))
            bResult = false;
        else
            bResult = sub_000000014112C270(nId, 0, &tMessage, nValue);
    }
    return bResult;
}
