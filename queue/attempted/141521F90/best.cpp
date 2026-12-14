struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_0000000141821378[];   // 0x0000000141821378
void sub_0000000140713320();   // 0x0000000140713320

// A string with a 16-byte inline buffer; the capacity's top bit marks the buffer as not owned.
struct String_141521F90
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aInline[0x10];             // 0x18

    String_141521F90()
    {
        nSize = 0;
        unsigned long long nInline = 0x800000000000000FULL;
        pData = aInline;
        nCapacity = nInline;
        *pData = 0;
    }
};

// A text field: its pointer and two string slots that start out as the shared empty string.
struct Field_141521F90
{
    void* p00;                      // 0x00
    ProtoString_1413B9650* pFirst;  // 0x08
    ProtoString_1413B9650* pSecond; // 0x10
};

struct List_141521F90
{
    void* pData;                    // 0x00
    void* pEnd;                     // 0x08
    int nCount;                     // 0x10

    List_141521F90() : pData(0), pEnd(0), nCount(0) {}
};

struct Object_141521F90
{
    const void* pVtbl;              // 0x00
    String_141521F90 tName;         // 0x08
    Field_141521F90 aFields[3];     // 0x30
    List_141521F90 tList;           // 0x78
    ProtoString_1413B9650* pLast;   // 0x90

    Object_141521F90();
};

// 0x0000000141521F90
Object_141521F90::Object_141521F90() : pVtbl(g_0000000141821378)
{
    sub_0000000140713320();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    aFields[0].p00 = 0;
    aFields[0].pFirst = pEmpty;
    aFields[0].pSecond = pEmpty;
    aFields[1].pFirst = pEmpty;
    aFields[1].pSecond = pEmpty;
    aFields[2].pFirst = pEmpty;
    aFields[2].pSecond = pEmpty;
    pLast = pEmpty;
    aFields[1].p00 = 0;
    aFields[2].p00 = 0;
}
