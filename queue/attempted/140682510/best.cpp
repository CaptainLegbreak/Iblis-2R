struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
class Heap_1406BD3D0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
void sub_00000001406736F0(void* pObject);   // 0x00000001406736F0
void sub_00000001401C8AB0(void* pMember);   // 0x00000001401C8AB0
extern const char g_000000014173FDC8[];   // 0x000000014173FDC8
struct Widget_140682510;
extern Widget_140682510* g_0000000141EF6968;   // 0x0000000141EF6968

struct String_140682510
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~String_140682510()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
    __forceinline void Release()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
            pData = nullptr;
        }
    }
};
struct Handler_140682510
{
    virtual void Destroy(int nFlags);
};
struct Function_140682510
{
    unsigned long long nWord;

    __forceinline void Clear()
    {
        Handler_140682510* p = (*reinterpret_cast<const unsigned char*>(&nWord) & 1) ? reinterpret_cast<Handler_140682510*>(nWord & ~1ULL) : reinterpret_cast<Handler_140682510*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

inline void Free_140682510(void* p)
{
    if (p)
        ((Heap_1406BD3D0*)g_0000000141A87F18)->Free(p);
}

#define AT(T, o) (*reinterpret_cast<T*>(reinterpret_cast<char*>(pThis) + (o)))

// Destructor body of a panel: lets go of the focus, its optional texts, its callback and buffers, then runs the base
// destructor.
// 0x0000000140682510
void sub_0000000140682510(Widget_140682510* pThis)
{
    AT(const void*, 0) = g_000000014173FDC8;
    Widget_140682510* pFocus = g_0000000141EF6968;
    AT(bool, 0x12C4) = false;
    g_0000000141EF6968 = pFocus == pThis ? nullptr : pFocus;
    if (AT(bool, 0x12B8))
        AT(String_140682510, 0x1290).~String_140682510();
    AT(bool, 0x12B8) = false;
    AT(String_140682510, 0x1258).~String_140682510();
    AT(bool, 0x1250) = false;
    AT(String_140682510, 0xA28).Release();
    AT(Function_140682510, 0x9F8).Clear();
    Free_140682510(AT(void*, 0x9E8));
    Free_140682510(AT(void*, 0x9C8));
    sub_00000001401C8AB0(&AT(char, 0x788));
    AT(String_140682510, 0x558).~String_140682510();
    sub_00000001406736F0(pThis);
}
