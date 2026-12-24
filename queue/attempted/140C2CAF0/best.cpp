#include <cstring>
#include <new>

struct Allocator_140C2CAF0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416A6470[];   // 0x00000001416A6470
void* Object_1405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10
// iblis: differs the same object under the type this unit uses

struct InlineString16
{
    char aData[0x28];

    InlineString16();   // 0x000000014005EDF0
};

struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};

// A string with room for 49 characters; the capacity's top bit marks storage it does not own.
struct String_1407496C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x38];                     // 0x18

    template<unsigned long long N> void Init(const char (&szText)[N])
    {
        for (int nOnce = 1; nOnce; --nOnce) {}   // not original: an empty loop, only there to keep the stores around it in the image's order
        nSize = 0;
        pData = aBuffer;
        aBuffer[0] = 0;
        nCapacity = 0x8000000000000031ull;
        reinterpret_cast<String_1400357E0*>(this)->reserve(N - 1);
        memcpy(pData, szText, N - 1);
        pData[N - 1] = 0;
        nSize = N - 1;
    }
};

struct Table_140C2E500
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Table_140C2E500() : nBuckets(8)
    {
        nSize = 0;
        ppBuckets = 0;
        fMaxLoadFactor = 1.0f;
    }
};

struct ChronicleMenuPanel_140C2CAF0
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x160];
    void* aWidgets[7];                      // 0x168
    bool b1A0;                              // 0x1A0
    bool b1A1;                              // 0x1A1
    int n1A4;                               // 0x1A4
    int n1A8;                               // 0x1A8
    bool b1AC;                              // 0x1AC
    int n1B0;                               // 0x1B0
    int n1B4;                               // 0x1B4
    InlineString16 aEntries[10];            // 0x1B8
    Table_140C2E500 tPanelIndex;            // 0x348
    String_1407496C0 tUniquesPanel;         // 0x368
    String_1407496C0 tRunewordsPanel;       // 0x3B8
    String_1407496C0 tSetsPanel;            // 0x408
};

inline ChronicleMenuPanel_140C2CAF0* Construct(ChronicleMenuPanel_140C2CAF0* pThis, void* pFirst, void* pSecond)
{
    Object_1405FEA10(pThis, pFirst, pSecond);
    pThis->aWidgets[0] = 0;
    pThis->aWidgets[1] = 0;
    pThis->aWidgets[2] = 0;
    pThis->aWidgets[3] = 0;
    pThis->aWidgets[4] = 0;
    pThis->aWidgets[5] = 0;
    pThis->aWidgets[6] = 0;
    pThis->b1A0 = false;
    pThis->b1A1 = true;
    pThis->pVtbl = g_00000001416A6470;
    pThis->n1A8 = 3;
    pThis->b1AC = false;
    pThis->n1B0 = 0;
    new (pThis->aEntries) InlineString16[10];
    new (&pThis->tPanelIndex) Table_140C2E500;
    pThis->tUniquesPanel.Init("ChronicleUniquesListPanel");
    pThis->tRunewordsPanel.Init("ChronicleRunewordsListPanel");
    pThis->tSetsPanel.Init("ChronicleSetsListPanel");
    return pThis;
}

// Allocates the 0x458-byte chronicle menu panel from the shared allocator, runs the base constructor with the two arguments, then sets the
// vtable and members. Null when the allocation fails.
// 0x0000000140C2CAF0
ChronicleMenuPanel_140C2CAF0* sub_0000000140C2CAF0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140C2CAF0*>((char*)&g_0000000141998D18)->Alloc(0x458, 4);
    return pMemory ? Construct(static_cast<ChronicleMenuPanel_140C2CAF0*>(pMemory), pFirst, pSecond) : 0;
}
