extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

void sub_00000001401619A0();   // 0x00000001401619A0
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415B0A60();   // 0x00000001415B0A60

struct Initializer_0000000140157A00
{
    Initializer_0000000140157A00()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0

struct Registry_140670C80;
extern Registry_140670C80 g_0000000141F892A0;   // 0x0000000141F892A0
extern int g_0000000141EBE5EC;   // 0x0000000141EBE5EC
int sub_00000001401620A0(Registry_140670C80* pRegistry, int nGroup, int nValue);   // 0x00000001401620A0

struct StringView_140670C80
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// A string with a 16-byte inline buffer; a negative capacity marks storage it does not own.
struct String_140670C80
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    String_140670C80(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0(this, pText, nLength);
    }
    ~String_140670C80()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Request_140670C80
{
    int nId = 0;                            // 0x00
    int n04 = 0;                            // 0x04
    int nKind = 0;                          // 0x08
    String_140670C80 sName;                 // 0x10
    void* p38 = nullptr;                    // 0x38

    explicit Request_140670C80(const StringView_140670C80* pName)
        : sName(pName->pData, pName->nSize)
    {
    }
};

struct Handler_140670C80;
void sub_0000000140670EA0(Handler_140670C80* pThis, Request_140670C80* pRequest);   // 0x0000000140670EA0

// Sends a kind-1 request named by the view, with the id the registry gives the value.
// 0x0000000140670C80
void sub_0000000140670C80(Handler_140670C80* pThis, int nValue, const StringView_140670C80* pName)
{
    Request_140670C80 tRequest(pName);
    static Initializer_0000000140157A00 s_tInit;
    tRequest.nId = sub_00000001401620A0(&g_0000000141F892A0, g_0000000141EBE5EC, nValue);
    tRequest.nKind = 1;
    sub_0000000140670EA0(pThis, &tRequest);
}
