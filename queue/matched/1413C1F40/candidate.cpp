extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct String
{
    char* pData;                // 0x00
    long long nLength;          // 0x08

    void Clear()
    {
        pData[0] = 0;
        nLength = 0;
    }
};

struct Message
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Clear();
};

template <typename T>
struct PtrArray
{
    T** ppElements;             // 0x00
    int nSize;                  // 0x08
    int nCapacity;              // 0x0C
    void* pReserved;            // 0x10

    void Clear()
    {
        for (int i = 0; i < nSize; i++)
            ppElements[i]->Clear();
        nSize = 0;
    }
};

struct Object_1413C1F40
{
    void* pVtbl;                // 0x00
    String tName;               // 0x08
    char pad18[0x18];           // 0x18
    int n30;                    // 0x30
    PtrArray<String> tStrings;  // 0x38
    PtrArray<Message> tMessages;    // 0x50

    void Clear();
};

// 0x00000001413C1F40
void Object_1413C1F40::Clear()
{
    tStrings.Clear();
    tMessages.Clear();
    memset(&n30, 0, sizeof(n30));
    tName.Clear();
}
