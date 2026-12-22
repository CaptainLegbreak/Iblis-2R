extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
extern "C" unsigned long long __cdecl strlen(const char* szText);
#pragma intrinsic(strlen)
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct Text_141373400 : String_140035890
{
    Text_141373400(const char* szText) { sub_000000014005CDA0(this, szText, *szText ? strlen(szText) : 0); }
    ~Text_141373400()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
extern Tagged14005F1C0 g_00000001426220F0;   // 0x00000001426220F0
struct Handler_141373400
{
    virtual void Destroy(int nFlags);
    virtual bool Handle(const String_140035890& tText);   // 0x08
};
void sub_00000001413730A0();   // 0x00000001413730A0
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415DB140();   // 0x00000001415DB140
struct Initializer_141373400
{
    Initializer_141373400()
    {
        sub_00000001413730A0();
        atexit(sub_00000001415DB140);
    }
};
inline Handler_141373400* Get_1(Tagged14005F1C0* p)
{
    Handler_141373400* q = (Handler_141373400*)p;
    if (p->bHeap)
        q = (Handler_141373400*)(p->nValue & ~1ull);
    return q;
}
// Hands the text to the installed handler, which is made on first use.
// 0x0000000141373400
bool sub_0000000141373400(void* pUnused, const char* szText)
{
    // iblis: std:c++17
    static Initializer_141373400 s_tInit;
    Text_141373400 tText(szText);
    return Get_1(&g_00000001426220F0)->Handle(tText);
}
