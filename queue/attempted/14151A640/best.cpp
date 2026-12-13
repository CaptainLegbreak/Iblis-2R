// A constructor: an empty name string, a registration call, then a cleared field, the shared empty-string
// pointer and a cleared count.
extern const char g_0000000141820B10[];   // 0x0000000141820B10
extern void* g_0000000141DEAF58;   // 0x0000000141DEAF58

void sub_0000000140713320();   // 0x0000000140713320

struct String_14151A640
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_14151A640()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_14151A640
{
    const void* pVtbl;

    Base_14151A640() { pVtbl = g_0000000141820B10; }
};

struct Message_14151A640 : Base_14151A640
{
    String_14151A640 tName;                 // 0x08

    Message_14151A640() { sub_0000000140713320(); }
};

struct Object_14151A640 : Message_14151A640
{
    void* pUnk30;                           // 0x30
    void* pName;                            // 0x38
    int nUnk40;                             // 0x40

    Object_14151A640();
};

// 0x000000014151A640
Object_14151A640::Object_14151A640()
{
    pName = g_0000000141DEAF58;
    pUnk30 = nullptr;
    nUnk40 = 0;
}
