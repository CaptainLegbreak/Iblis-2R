// The settings of a reflected number: limits and named values. The linker folded the destructors of the settings classes that end
// in such a list into this one.
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10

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
            if (g_0000000141CF8068)
                g_0000000141CF8068(pData, 0);
            else
                sub_0000000140771F10(pData, 0);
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

// 0x0000000140779190
IntSettings::~IntSettings()
{
}
