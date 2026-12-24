// Reads a message from a source into a string, parses it and hands it on; false if any step fails.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Blizzard's string: its storage goes back to the allocator unless the text is in its own buffer.
struct String_1410A2F90
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is aBuffer
    char aBuffer[16];               // 0x18

    String_1410A2F90() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { aBuffer[0] = 0; }
    ~String_1410A2F90()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

extern const char g_00000001416FC440[];   // 0x00000001416FC440
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_00000001406B4820(void* p0);   // 0x00000001406B4820
void sub_0000000140A02FE0(void* p0);   // 0x0000000140A02FE0

// The message (its deleting destructor is 0x1411E3F00), built and destroyed inline.
struct Message_1411E3F00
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

    Message_1411E3F00()
    {
        pVtbl = g_00000001416FC440;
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
    ~Message_1411E3F00()
    {
        pVtbl = g_00000001416FC440;
        sub_00000001406B4820(&pElements);
        sub_0000000140A02FE0(&pUnknownFields);
        pVtbl = g_000000014167F0C8;
    }
};

struct Source_1410A2F90;

void* sub_00000001410AF3D0(const Source_1410A2F90* pSource, int nUnused, String_1410A2F90* pText);   // 0x00000001410AF3D0
bool sub_0000000140A04120(const void* pData, int nSize, Message_1411E3F00* pMessage);   // 0x0000000140A04120
bool sub_00000001410A7B40(int nId, int nUnused, Message_1411E3F00* pMessage, int nValue);   // 0x00000001410A7B40

// 0x00000001410A2F90
bool sub_00000001410A2F90(int nId, const Source_1410A2F90* pSource, int nValue)
{
    bool bResult;
    String_1410A2F90 tText;
    if (!sub_00000001410AF3D0(pSource, 0, &tText))
        bResult = false;
    else
    {
        Message_1411E3F00 tMessage;
        if (!sub_0000000140A04120(tText.pData, (int)tText.nSize, &tMessage))
            bResult = false;
        else
            bResult = sub_00000001410A7B40(nId, 0, &tMessage, nValue);
    }
    return bResult;
}
