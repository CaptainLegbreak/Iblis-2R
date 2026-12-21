// Default constructor: an empty qword, an empty inline-buffer string, six entries that start at 1 with four
// empty qwords each, and a cleared flag.
struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_140035890()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000F;
        pData[0] = 0;
    }
};

struct Entry_1413526D0
{
    unsigned long long nValue;              // 0x00
    unsigned long long n08 = 0;             // 0x08
    unsigned long long n10 = 0;             // 0x10
    unsigned long long n18 = 0;             // 0x18
    unsigned long long n20 = 0;             // 0x20

    Entry_1413526D0() { nValue = 1; }
};

struct Object_1413526D0
{
    unsigned long long n00 = 0;             // 0x000
    String_140035890 tName;                 // 0x008
    Entry_1413526D0 aEntries[6];            // 0x030
    bool b120 = false;                      // 0x120

    Object_1413526D0();
};

// 0x00000001413526D0
Object_1413526D0::Object_1413526D0() = default;
