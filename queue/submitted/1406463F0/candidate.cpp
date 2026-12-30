#include <new>

struct Allocator_1406463F0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_00000001416338B0[];   // 0x00000001416338B0
struct Owner_1401AFA50
{
    Owner_1401AFA50(void* pFirst, void* pSecond);   // 0x00000001401AFA50
};

// A string with a 16-byte inline buffer; the top bit of its capacity says the storage is its own buffer.
struct String_1406463F0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[16];                       // 0x18

    void Init()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }
};

#pragma pack(push, 4)
struct Object_1406463F0
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x88 - 0x8];
    void* pFormatted;                       // 0x088
    char unk0x090[0x108 - 0x90];
    String_1406463F0 tText;                 // 0x108
    void* p130;                             // 0x130
    void* p138;                             // 0x138
};
#pragma pack(pop)

inline Object_1406463F0* Construct_1406463F0(Object_1406463F0* pThis, void* pFirst, void* pSecond)
{
    ((void*)new (pThis) Owner_1401AFA50(pFirst, pSecond));
    pThis->pVtbl = g_00000001416338B0;
    pThis->tText.Init();
    pThis->p130 = 0;
    pThis->p138 = 0;
    return pThis;
}

struct sub_00000001405FC700_Panel;
struct Context_1405F7B30;
struct Node_1405F7B30;
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
void sub_00000001405F42B0(void* pBuffer, void* pSource, void* pExtra);   // 0x00000001405F42B0
void sub_00000001405FC1C0(sub_00000001405FC700_Panel* pThis);   // 0x00000001405FC1C0
void sub_00000001405F7710(Context_1405F7B30* pContext, Node_1405F7B30* pClone);   // 0x00000001405F7710
extern char g_0000000141651988[];   // 0x0000000141651988

// Characters and how many there are.
struct TextView_1406463F0
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
};
inline void Assign_1406463F0(void* pString, const TextView_1406463F0& tText) { ((String_1400357E0*)pString)->assign(tText.pText, tText.nLength); }

struct Panel_1406463F0
{
    char unk0x000[0x558];
    TextView_1406463F0 tText;               // 0x558
    char unk0x568[0x580 - 0x568];
    Object_1406463F0* pLabel;               // 0x580

    void Place();   // 0x00000001406464F0
    void CreateLabel();
};

// Makes the panel's label, gives it the panel's text and adds it to the panel.
// 0x00000001406463F0
void Panel_1406463F0::CreateLabel()
{
    void* pMemory = reinterpret_cast<Allocator_1406463F0*>((char*)&g_0000000141998D18)->Alloc(0x140, 4);
    pLabel = pMemory ? Construct_1406463F0((Object_1406463F0*)pMemory, g_0000000141651988, this) : 0;
    Object_1406463F0* pNew = pLabel;
    Object_1406463F0* const& pNewCopy = pNew;
    Assign_1406463F0(&pNew->tText, tText);
    sub_00000001405F42B0(&pNew->p130, (void*)tText.pText, 0);
    pNewCopy->pFormatted = &pNewCopy->p130;
    sub_00000001405FC1C0((sub_00000001405FC700_Panel*)pNewCopy);
    Place();
    sub_00000001405F7710((Context_1405F7B30*)this, (Node_1405F7B30*)pLabel);
}
