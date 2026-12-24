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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct Text_1412E4730 : String_1400357E0
{
    Text_1412E4730(const char* szText) { sub_000000014005CDB0(this, szText, *szText ? strlen(szText) : 0); }
    ~Text_1412E4730()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
extern Tagged14005F1C0 g_0000000142532588;   // 0x0000000142532588
struct Handler_1412E4730
{
    virtual void Destroy(int nFlags);
    virtual bool Handle(const String_1400357E0& tText);   // 0x08
};
void sub_00000001412E43D0();   // 0x00000001412E43D0
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_000000014154C920();   // 0x000000014154C920
struct Initializer_1412E4730
{
    Initializer_1412E4730()
    {
        sub_00000001412E43D0();
        atexit(sub_000000014154C920);
    }
};
inline Handler_1412E4730* Get_1(Tagged14005F1C0* p)
{
    Handler_1412E4730* q = (Handler_1412E4730*)p;
    if (p->bHeap)
        q = (Handler_1412E4730*)(p->nValue & ~1ull);
    return q;
}
// Hands the text to the installed handler, which is made on first use.
// 0x00000001412E4730
bool sub_00000001412E4730(void* pUnused, const char* szText)
{
    // iblis: std:c++17
    static Initializer_1412E4730 s_tInit;
    Text_1412E4730 tText(szText);
    return Get_1(&g_0000000142532588)->Handle(tText);
}
