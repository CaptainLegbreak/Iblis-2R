// The settings of a reflected number: limits and named values. The linker folded the destructors of the settings classes that end
// in such a list into this one.
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030

struct Entry;

// A callback of a member: the object and the function.
struct Handler
{
    void* pObject;                      // 0x00
    void* pfnCall;                      // 0x08
};

// What every kind of member's settings share.
struct Settings
{
    unsigned int nFlags;                // 0x00
    Handler tHandler08;                 // 0x08
    Handler tHandler18;                 // 0x18
    Handler tHandler28;                 // 0x28
    Handler tHandler38;                 // 0x38
    void* p48;                          // 0x48
    int n50;                            // 0x50
    const char* szCaption;              // 0x58
    void* p60;                          // 0x60
};

struct EntryArray
{
    Entry* pData;                       // 0x00
    unsigned int nSize;                 // 0x08
    unsigned int nCapacity;             // 0x0C

    __forceinline ~EntryArray()
    {
        if (pData)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pData, 0);
            else
                sub_00000001407E3030(pData, 0);
            pData = nullptr;
        }
    }
};

struct IntSettings : Settings
{
    int aLimits[3];                     // 0x68
    EntryArray tEntries;                // 0x78

    ~IntSettings();
};

// 0x00000001407EA2B0
IntSettings::~IntSettings()
{
}
