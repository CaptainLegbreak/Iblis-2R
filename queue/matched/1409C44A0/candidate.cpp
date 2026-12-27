inline void* operator new(unsigned long long, void* p) { return p; }
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern long g_0000000141C1DD88;   // 0x0000000141C1DD88

inline int NextId_1409C44A0()
{
    const long nOld = _InterlockedExchangeAdd(&g_0000000141C1DD88, 1);
    return nOld + 1;
}

struct Handle_1409C44A0
{
    bool abData[8] = {};                    // 0x00
};
struct Range_1409C44A0
{
    Handle_1409C44A0 tHandle;                     // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10

    Range_1409C44A0() : p08(nullptr), p10(nullptr) { new (&tHandle) Handle_1409C44A0; }
};
struct Part0_1409C44A0
{
    int nId = NextId_1409C44A0();                 // 0x00
    void* p08 = nullptr;                    // 0x08
    bool ab10[13] = {};                     // 0x10
    int n20 = 0;                            // 0x20
    void* p28 = nullptr;                    // 0x28
    void* p30 = nullptr;                    // 0x30
    void* p38 = nullptr;                    // 0x38
    void* p40 = nullptr;                    // 0x40
    Range_1409C44A0 t48;                          // 0x48
    void* p60 = nullptr;                    // 0x60
};
struct Part1_1409C44A0
{
    int nId = NextId_1409C44A0();                 // 0x00
    void* ap08[2] = {};                     // 0x08
    void* p18 = nullptr;                    // 0x18
    char aUnknown20[0xC];
    int n2C = 0;                            // 0x2C
    void* p30 = nullptr;                    // 0x30
};
struct Part2_1409C44A0
{
    int nId = NextId_1409C44A0();                 // 0x00
    void* ap08[2] = {};                     // 0x08
    char aUnknown18[8];
    void* p20 = nullptr;                    // 0x20
};
struct Slots_1409C44A0
{
    void* p00 = nullptr;                    // 0x00
    void* ap08[4] = {};                     // 0x08
};
struct Part3_1409C44A0
{
    int nId = NextId_1409C44A0();                 // 0x00
    Slots_1409C44A0 tSlots;                       // 0x08
    bool b30 = false;                       // 0x30
    void* p38 = nullptr;                    // 0x38
    void* p40 = nullptr;                    // 0x40
};
struct Object_1409C44A0
{
    Part0_1409C44A0 tPart0;                       // 0x00
    Part1_1409C44A0 tPart1;                       // 0x68
    Part2_1409C44A0 tPart2;                       // 0xA0
    Part3_1409C44A0 tPart3;                       // 0xC8

    Object_1409C44A0();
};

// An object in four parts, each with an id of its own from the counter that all of the device's objects share.
// 0x00000001409C44A0
Object_1409C44A0::Object_1409C44A0()
{
}
