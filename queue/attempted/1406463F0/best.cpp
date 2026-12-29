#include <new>
void sub_00000001405F42B0(void* pBuffer, void* pSource, void* pExtra);   // 0x00000001405F42B0

struct Allocator_1405FC5E0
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
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[16];                       // 0x18

    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    void Init()
    {
        pData = aInline; nSize = 0; nCapacity = 0x800000000000000Full; pData[0] = 0;
    }
};

#pragma pack(push, 4)
struct Object_1405FC5E0
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x88 - 0x8];
    void* pActiveBuffer;                    // 0x088
    char unk0x090[0x108 - 0x90];
    String_1400357E0 t108;                  // 0x108
    void* p130;                             // 0x130
    void* p138;                             // 0x138
    template <class T> void Set(const T& t) { t108.assign(t.pImage, t.nImage); }
    void Select(void* p) { sub_00000001405F42B0(&p130, p, nullptr); pActiveBuffer = &p130; }
};
#pragma pack(pop)

inline Object_1405FC5E0* Construct_1405FC5E0(Object_1405FC5E0* pThis, void* pFirst, void* pSecond)
{
    ((void*)new (pThis) Owner_1401AFA50(pFirst, pSecond));
    pThis->pVtbl = g_00000001416338B0;
    pThis->t108.Init();
    pThis->p130 = 0;
    pThis->p138 = 0;
    return pThis;
}

struct sub_00000001405FC700_Panel;
struct Context_1405F7B30;
struct Node_1405F7B30;
void sub_00000001405FC1C0(sub_00000001405FC700_Panel* pThis);   // 0x00000001405FC1C0
void sub_00000001405F7710(Context_1405F7B30* pContext, Node_1405F7B30* pClone);   // 0x00000001405F7710
struct Slider_1406463F0
{
    char pad000[0x558];
    char* pImage;                           // 0x558
    unsigned long long nImage;              // 0x560
    char pad568[0x18];
    Object_1405FC5E0* pIndicator;           // 0x580
};
void sub_00000001406464F0(Slider_1406463F0* pSlider);   // 0x00000001406464F0
inline Object_1405FC5E0* CreateImage(const char* szName, void* pOwner)
{
    void* pMemory = reinterpret_cast<Allocator_1405FC5E0*>((char*)&g_0000000141998D18)->Alloc(0x140, 4);
    Object_1405FC5E0* p = (Object_1405FC5E0*)pMemory;
    if (p) p = Construct_1405FC5E0(p, (void*)szName, pOwner); else p = nullptr; return p;
}

inline Object_1405FC5E0* Keep(Object_1405FC5E0*& p, Object_1405FC5E0* pNew) { p = pNew; return pNew; }
struct View_1406463F0 { char* p; unsigned long long n; };

// Gives the slider the picture that marks its place.
// 0x00000001406463F0
void sub_00000001406463F0(Slider_1406463F0* pSlider)
{
    pSlider->pIndicator = CreateImage("Indicator", pSlider); Object_1405FC5E0* pImage = pSlider->pIndicator; pImage->t108.assign(pSlider->pImage, pSlider->nImage);
    sub_00000001405F42B0(&pImage->p130, pSlider->pImage, nullptr);
    pImage->pActiveBuffer = &pImage->p130;
    sub_00000001405FC1C0(reinterpret_cast<sub_00000001405FC700_Panel*>(pImage));
    sub_00000001406464F0(pSlider);
    sub_00000001405F7710(reinterpret_cast<Context_1405F7B30*>(pSlider), reinterpret_cast<Node_1405F7B30*>(pSlider->pIndicator));
}
