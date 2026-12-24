// 0x0000000140628E10  send a request for a path and, once it is accepted, remember the path
#include <new>
#include <string.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0 { char* pData; unsigned long long nSize, nCapacity; char aBuffer[16]; };
struct View_1400F2880 { const char* pText; unsigned long long nLength; };
String_1400357E0* sub_00000001400F2880(String_1400357E0* pString, const View_1400F2880* pView);   // 0x00000001400F2880
union Storage_14050DEF0
{
    unsigned long long nTagged;             // heap pointer | 1, or the object itself
    unsigned char aBuffer[0x48];
};
Storage_14050DEF0* sub_000000014050DEF0(Storage_14050DEF0* pThis, const Storage_14050DEF0* pOther);   // 0x000000014050DEF0
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs the same code serves as a (text, length) assign here; 0x140BCACF0 names its folded copy operator=
extern char g_0000000141D39D90[];   // 0x0000000141D39D90

// A string with a 0x9A-character buffer of its own; a negative capacity means the storage is not owned.
struct String_140064800
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0xA0];                     // 0x18

    String_140064800(const char* pText);   // 0x0000000140064800
    String_140064800(const String_140064800& t)
    {
        sub_00000001400F2880((String_1400357E0*)this, (const View_1400F2880*)&t);
    }
    ~String_140064800()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Handler_1404D62D0
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap; tag 1 alone is no callable.
struct Function_1404D62D0
{
    unsigned long long aWords[10];

    Function_1404D62D0()
    {
        aWords[0] = 1;
    }
    Function_1404D62D0(const Function_1404D62D0& t)
    {
        sub_000000014050DEF0((Storage_14050DEF0*)this, (const Storage_14050DEF0*)&t);
    }
    ~Function_1404D62D0()
    {
        Handler_1404D62D0* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Handler_1404D62D0*>(aWords[0] & ~1ULL) : reinterpret_cast<Handler_1404D62D0*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct Request_1404D62D0
{
    String_140064800 sPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_1404D62D0 tOnLoaded;           // 0xC0

    Request_1404D62D0(const char* t) : sPath(t), nPriority(100) {}
    Request_1404D62D0(const Request_1404D62D0& t) : sPath(t.sPath), nPriority(t.nPriority), tOnLoaded(t.tOnLoaded) {}
};

struct Client_140628E10
{
    bool sub_0000000140757D50(Request_1404D62D0 tRequest);   // 0x0000000140757D50
    bool sub_0000000140628E10(const char* szPath);
};

// 0x0000000140628E10
bool Client_140628E10::sub_0000000140628E10(const char* szPath)
{
    Request_1404D62D0 tRequest(szPath);
    bool bAccepted = sub_0000000140757D50(tRequest);
    if (bAccepted)
        sub_00000001400648B0(g_0000000141D39D90, szPath, *szPath ? strlen(szPath) : 0);
    return bAccepted;
}
