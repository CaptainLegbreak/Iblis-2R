// Constructor: an empty name string, a registration call, then the string fields set to the shared empty string and the rest cleared.
extern const char g_0000000141820E88[];   // 0x0000000141820E88

void sub_0000000140713320();   // 0x0000000140713320

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct String_14151D090
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_14151D090()
    {
        nSize = 0;
        pData = szBuffer;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_14151D090
{
    const void* pVtbl;

    Base_14151D090() { pVtbl = g_0000000141820E88; }
};

struct Object_14151D090 : Base_14151D090
{
    String_14151D090 tName;                 // 0x08
    void* pUnk30;                           // 0x30
    ProtoString_1413B9650* pString38;       // 0x38
    ProtoString_1413B9650* pString40;       // 0x40
    ProtoString_1413B9650* pString48;       // 0x48
    ProtoString_1413B9650* pString50;       // 0x50
    void* pUnk58;                           // 0x58
    void* pUnk60;                           // 0x60
    ProtoString_1413B9650* pString68;       // 0x68
    void* pUnk70;                           // 0x70
    void* pUnk78;                           // 0x78

    Object_14151D090();
};

// 0x000000014151D090
Object_14151D090::Object_14151D090()
{
    sub_0000000140713320();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    pUnk30 = nullptr;
    pString38 = pEmpty;
    pString40 = pEmpty;
    pString48 = pEmpty;
    pString50 = pEmpty;
    pUnk58 = nullptr;
    pUnk60 = nullptr;
    pString68 = pEmpty;
    pUnk70 = nullptr;
    pUnk78 = nullptr;
}
