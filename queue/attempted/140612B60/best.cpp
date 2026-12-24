struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
class Heap_14064DC20
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141998D18[];   // 0x0000000141998D18
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
void sub_0000000140603E40(void* pObject);   // 0x0000000140603E40
void sub_0000000140186690(void* pMember);   // 0x0000000140186690
extern const char g_0000000141653140[];   // 0x0000000141653140
struct Widget_140612B60;
extern Widget_140612B60* g_0000000141E07B00;   // 0x0000000141E07B00

struct String_140612B60
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~String_140612B60()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    __forceinline void Release()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
            pData = nullptr;
        }
    }
};
struct Handler_140612B60
{
    virtual void Destroy(int nFlags);
};
struct Function_140612B60
{
    unsigned long long nWord;

    __forceinline void Clear()
    {
        Handler_140612B60* p = (*reinterpret_cast<const unsigned char*>(&nWord) & 1) ? reinterpret_cast<Handler_140612B60*>(nWord & ~1ULL) : reinterpret_cast<Handler_140612B60*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

inline void Free_140612B60(void* p)
{
    if (p)
        ((Heap_14064DC20*)g_0000000141998D18)->Free(p);
}

#define AT(T, o) (*reinterpret_cast<T*>(reinterpret_cast<char*>(pThis) + (o)))

// Destructor body of a panel: lets go of the focus, its optional texts, its callback and buffers, then runs the base
// destructor.
// 0x0000000140612B60
void sub_0000000140612B60(Widget_140612B60* pThis)
{
    AT(const void*, 0) = g_0000000141653140;
    Widget_140612B60* pFocus = g_0000000141E07B00;
    AT(bool, 0x12C4) = false;
    g_0000000141E07B00 = pFocus == pThis ? nullptr : pFocus;
    if (AT(bool, 0x12B8))
        AT(String_140612B60, 0x1290).~String_140612B60();
    AT(bool, 0x12B8) = false;
    AT(String_140612B60, 0x1258).~String_140612B60();
    AT(bool, 0x1250) = false;
    AT(String_140612B60, 0xA28).Release();
    AT(Function_140612B60, 0x9F8).Clear();
    Free_140612B60(AT(void*, 0x9E8));
    Free_140612B60(AT(void*, 0x9C8));
    sub_0000000140186690(&AT(char, 0x788));
    AT(String_140612B60, 0x558).~String_140612B60();
    sub_0000000140603E40(pThis);
}
