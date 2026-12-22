#include <utility>

struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

struct Inner_1405A26B0
{
    char* data;
    unsigned long long size, capacity;
    char inlineBuffer[16];

    Inner_1405A26B0()
    {
        size = 0;
        data = inlineBuffer;
        capacity = 0x800000000000000Full;
        data[0] = 0;
    }
    ~Inner_1405A26B0()
    {
        if ((long long)capacity >= 0)
        {
            void* pMemory = data;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
void sub_0000000140088E90(Inner_1405A26B0* pDst, Inner_1405A26B0* pSrc);   // 0x0000000140088E90

// The selection: a value, whether it is set, and a name.
struct Selection_140686CC0
{
    float fValue;                           // 0x00
    bool bSet;                              // 0x08
    Inner_1405A26B0 sName;                  // 0x10

    Selection_140686CC0& operator=(Selection_140686CC0&& o)
    {
        fValue = o.fValue;
        if (!o.bSet)
        {
            if (bSet)
                bSet = false;
        }
        else
        {
            bSet = true;
        }
        sub_0000000140088E90(&sName, &o.sName);
        return *this;
    }
};

struct StringView_140686CC0
{
    const char* pText;
    unsigned long long nLength;
};

struct Span_140685D40
{
    void* pBegin;
    void* pEnd;
};
int sub_00000001404C52A0(Span_140685D40* pSpan, void* pContext);   // 0x00000001404C52A0

struct Owner_140686CC0;
void sub_0000000140682400(Owner_140686CC0* pOwner, StringView_140686CC0* pText);   // 0x0000000140682400
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct Owner_140686CC0
{
    unsigned char aUnknown000[0x558];
    Span_140685D40 tSpan;                   // 0x558
    unsigned char aUnknown568[0x18];
    void* pContext;                         // 0x580
    unsigned char aUnknown588[0x6A8 - 0x588];
    unsigned int nLow;                      // 0x6A8
    unsigned int nHigh;                     // 0x6AC
    unsigned char aUnknown6B0[0x750 - 0x6B0];
    int n750;                               // 0x750
    unsigned char aUnknown754[0x1248 - 0x754];
    Selection_140686CC0 tSelection;         // 0x1248

    void sub_0000000140686CC0(bool bClearCount);
};

// Resets the editor: clears the text, the context and (when asked) the count, sets both ends of the range to the
// span's value, and when a selection is set, clears it.
// 0x0000000140686CC0
void Owner_140686CC0::sub_0000000140686CC0(bool bClearCount)
{
    StringView_140686CC0 tEmpty = { g_00000001415F6C40, 0 };
    sub_0000000140682400(this, &tEmpty);
    if (bClearCount)
        n750 = 0;
    pContext = nullptr;
    Span_140685D40 tSpan2 = tSpan;
    nLow = nHigh = sub_00000001404C52A0(&tSpan2, nullptr);
    if (tSelection.bSet)
        tSelection = Selection_140686CC0{};
}
