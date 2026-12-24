#include <string.h>
struct UI{char prefix[0xB9];bool textEnabled;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
extern float g_0000000141DEF328; // 0x0000000141DEF328
inline bool Enabled(){auto ui=g_0000000141E076A8;if(ui)return ui->textEnabled;return g_0000000141DEF328>0.f;}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Size_140660170
{
    int nWidth;                         // 0x00
    int nHeight;                        // 0x04
};

struct Box_140660170
{
    char pad00[0x08];
    Size_140660170 tSize;               // 0x08
};

struct TextView_140660170
{
    const char* pText;                  // 0x00
    unsigned long long nLength;         // 0x08
};

// A buffer that owns its memory unless its capacity is negative.
struct Lines_140660170
{
    void* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10

    Lines_140660170() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~Lines_140660170()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

void sub_0000000140664370(const char* szText, Box_140660170* pBox, void* pOut);   // 0x0000000140664370
void sub_0000000140667C00(TextView_140660170* pText, void* pOut, Lines_140660170* pLines, Size_140660170* pSize);   // 0x0000000140667C00
void sub_0000000140668260(Lines_140660170* pLines, Box_140660170* pBox, void* pOut);   // 0x0000000140668260

// Lays out text in a box: through the new text renderer when it is on, otherwise by breaking it into lines for the box's size.
// 0x0000000140660170
void sub_0000000140660170(const char* szText, Box_140660170* pBox, void* pOut)
{
    if (Enabled())
    {
        sub_0000000140664370(szText, pBox, pOut);
    }
    else
    {
        Size_140660170 tSize;
        tSize.nWidth = pBox->tSize.nWidth;
        tSize.nHeight = pBox->tSize.nHeight;
        Lines_140660170 tLines;
        TextView_140660170 tText;
        tText.pText = szText;
        tText.nLength = *szText ? strlen(szText) : 0;
        sub_0000000140667C00(&tText, pOut, &tLines, &tSize);
        sub_0000000140668260(&tLines, pBox, pOut);
    }
}
