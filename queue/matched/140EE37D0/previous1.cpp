extern "C" __declspec(dllimport) void* __stdcall CreateEventW(void* pAttributes, int bManualReset, int bInitialState,
                                                              const wchar_t* pszName);

struct List_140EE37D0
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
    int nUnk10;                             // 0x10
    int nUnk14;                             // 0x14

    List_140EE37D0() : pData(0), nCount(0), nCapacity(0), nUnk14(0) {}
};

struct Buffer_140EE37D0
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    Buffer_140EE37D0() : pData(0), nCount(0), nCapacity(0) {}
};

struct Object_140EE37D0
{
    List_140EE37D0 tFirst;                  // 0x00
    List_140EE37D0 tSecond;                 // 0x18
    bool bEnabled;                          // 0x30
    void* p38;                              // 0x38
    int n40;                                // 0x40
    int n44;                                // 0x44
    int n48;                                // 0x48
    Buffer_140EE37D0 tThird;                // 0x50
    bool b60;                               // 0x60
    Buffer_140EE37D0 tFourth;               // 0x68
    void* p78;                              // 0x78
    void* hEvent;                           // 0x80
    int n88;                                // 0x88

    Object_140EE37D0();
};

// Sets up the object with empty lists, an auto-reset event and every counter cleared.
// 0x0000000140EE37D0
Object_140EE37D0::Object_140EE37D0()
    : bEnabled(true), p38(0), n40(0), p78(0)
{
    hEvent = CreateEventW(0, 0, 0, 0);
    n88 = 1;
    p38 = 0;
    n40 = 0;
    n48 = 0;
    b60 = false;
    tThird.nCount = 0;
    tFourth.nCount = 0;
    tFirst.nCount = 0;
    tSecond.nCount = 0;
}
