struct Allocator_1406B5BA0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern void* g_000000014171FB28[];   // 0x000000014171FB28
void* Owner_1401F2170(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001401F2170

// A string with a 16-byte inline buffer; the top bit of its capacity says the storage is its own buffer.
struct String_1406B5BA0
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
struct Object_1406B5BA0
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x88 - 0x8];
    void* pFormatted;                       // 0x088
    char unk0x090[0x108 - 0x90];
    String_1406B5BA0 tText;                 // 0x108
    void* p130;                             // 0x130
    void* p138;                             // 0x138
};
#pragma pack(pop)

inline Object_1406B5BA0* Construct_1406B5BA0(Object_1406B5BA0* pThis, void* pFirst, void* pSecond)
{
    Owner_1401F2170(pThis, pFirst, pSecond);
    pThis->pVtbl = g_000000014171FB28;
    pThis->tText.Init();
    pThis->p130 = 0;
    pThis->p138 = 0;
    return pThis;
}

struct sub_000000014066C040_Panel;
struct Context_140667470;
struct Node_140667470;
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
void sub_0000000140663BF0(void* pBuffer, void* pSource, void* pExtra);   // 0x0000000140663BF0
void sub_000000014066BB00(sub_000000014066C040_Panel* pThis);   // 0x000000014066BB00
void sub_0000000140667050(Context_140667470* pContext, Node_140667470* pClone);   // 0x0000000140667050
extern char g_000000014173E640[];   // 0x000000014173E640

struct Panel_1406B5BA0
{
    char unk0x000[0x558];
    const char* pText;                      // 0x558
    unsigned long long nTextLength;         // 0x560
    char unk0x568[0x580 - 0x568];
    Object_1406B5BA0* pLabel;               // 0x580

    void Place();   // 0x00000001406B5CA0
    void CreateLabel();
};

// Makes the panel's label, gives it the panel's text and adds it to the panel.
// 0x00000001406B5BA0
void Panel_1406B5BA0::CreateLabel()
{
    void* pMemory = reinterpret_cast<Allocator_1406B5BA0*>(g_0000000141A87F18)->Alloc(0x140, 4);
    pLabel = pMemory ? Construct_1406B5BA0((Object_1406B5BA0*)pMemory, g_000000014173E640, this) : 0;
    Object_1406B5BA0* pNew = pLabel;
    sub_0000000140069E00(&pNew->tText, pText, nTextLength);
    sub_0000000140663BF0(&pNew->p130, (void*)pText, 0);
    pNew->pFormatted = &pNew->p130;
    sub_000000014066BB00((sub_000000014066C040_Panel*)pNew);
    Place();
    sub_0000000140667050((Context_140667470*)this, (Node_140667470*)pLabel);
}
