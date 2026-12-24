// Default constructor: an empty qword, an empty inline-buffer string, six entries that start at 1 with four
// empty qwords each, and a cleared flag.
struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000F;
        pData[0] = 0;
    }
};

struct Entry_1412C7030
{
    unsigned long long nValue;              // 0x00
    unsigned long long n08 = 0;             // 0x08
    unsigned long long n10 = 0;             // 0x10
    unsigned long long n18 = 0;             // 0x18
    unsigned long long n20 = 0;             // 0x20

    Entry_1412C7030() { nValue = 1; }
};

struct Object_1412C7030
{
    unsigned long long n00 = 0;             // 0x000
    String_1400357E0 tName;                 // 0x008
    Entry_1412C7030 aEntries[6];            // 0x030
    bool b120 = false;                      // 0x120

    Object_1412C7030();
};

// 0x00000001412C7030
Object_1412C7030::Object_1412C7030() = default;
