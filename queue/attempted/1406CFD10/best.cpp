#include <string.h>
struct UI{char prefix[0xB9];bool textEnabled;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern float g_0000000141EDE590; // 0x0000000141EDE590
inline bool Enabled(){auto ui=g_0000000141EF6910;if(ui)return ui->textEnabled;return g_0000000141EDE590>0.f;}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Size_1406CFD10
{
    int nWidth;                         // 0x00
    int nHeight;                        // 0x04
};

struct Box_1406CFD10
{
    char pad00[0x08];
    Size_1406CFD10 tSize;               // 0x08
};

struct TextView_1406CFD10
{
    const char* pText;                  // 0x00
    unsigned long long nLength;         // 0x08
};

// A buffer that owns its memory unless its capacity is negative.
struct Lines_1406CFD10
{
    void* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10

    Lines_1406CFD10() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~Lines_1406CFD10()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

void sub_00000001406D3FA0(const char* szText, Box_1406CFD10* pBox, void* pOut);   // 0x00000001406D3FA0
void sub_00000001406D7830(TextView_1406CFD10* pText, void* pOut, Lines_1406CFD10* pLines, Size_1406CFD10* pSize);   // 0x00000001406D7830
void sub_00000001406D7E90(Lines_1406CFD10* pLines, Box_1406CFD10* pBox, void* pOut);   // 0x00000001406D7E90

// Lays out text in a box: through the new text renderer when it is on, otherwise by breaking it into lines for the box's size.
// 0x00000001406CFD10
void sub_00000001406CFD10(const char* szText, Box_1406CFD10* pBox, void* pOut)
{
    if (Enabled())
    {
        sub_00000001406D3FA0(szText, pBox, pOut);
    }
    else
    {
        Size_1406CFD10 tSize;
        tSize.nWidth = pBox->tSize.nWidth;
        tSize.nHeight = pBox->tSize.nHeight;
        Lines_1406CFD10 tLines;
        TextView_1406CFD10 tText;
        tText.pText = szText;
        tText.nLength = *szText ? strlen(szText) : 0;
        sub_00000001406D7830(&tText, pOut, &tLines, &tSize);
        sub_00000001406D7E90(&tLines, pBox, pOut);
    }
}
