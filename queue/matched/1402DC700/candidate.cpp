#include <new>
#include <string.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct NameCheck
{
    virtual void Destroy(int nFlags);
    virtual bool Check(const String_1400357E0* pName);
};

// A callable kept inline or, with the tag bit set, on the heap.
struct Holder
{
    unsigned long long nValue;

    NameCheck* Get() { return nValue & 1 ? (NameCheck*)(nValue & ~1ull) : (NameCheck*)this; }
};
Holder* sub_00000001402DB2A0();   // 0x00000001402DB2A0
// iblis: differs the same objects under the type names this unit uses
extern "C" __declspec(thread) int _Init_thread_epoch;
// non-original: the guard of a function-local static, spelled out as the compiler writes it. The plain static was tried and isn't equal:
// the compiler moves the block behind a guard to the end of the function, where the retail build's profile left it in place. It knows the
// block by the header's plain name, so the two helpers stand in a namespace here.
namespace crt
{
void _Init_thread_header(int* pGuard);   // 0x00000001414DFC8C
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern "C" int atexit(void (*pfn)());   // 0x00000001414DFAEC
void sub_0000000141524FC0();   // 0x0000000141524FC0
extern unsigned long long g_0000000141E9E458;   // 0x0000000141E9E458
// iblis: differs the same objects under the type names this unit uses
extern int g_0000000141E9E5E4;   // 0x0000000141E9E5E4

// The check for names, built on first use.
inline Holder& GetNameCheck()
{
    if (g_0000000141E9E5E4 > _Init_thread_epoch)
    {
        crt::_Init_thread_header(&g_0000000141E9E5E4);
        if (g_0000000141E9E5E4 == -1)
        {
            sub_00000001402DB2A0();
            atexit(sub_0000000141524FC0);
            crt::_Init_thread_footer(&g_0000000141E9E5E4);
        }
    }
    return *(Holder*)&g_0000000141E9E458;
}

// Whether the text is a proper name: only letters of one script, at most fifteen.
// 0x00000001402DC700
bool sub_00000001402DC700(const char** ppName)
{
    const char* pName = *ppName;
    String_1400357E0 sName(pName, *pName ? strlen(pName) : 0);
    return GetNameCheck().Get()->Check(&sName);
}
