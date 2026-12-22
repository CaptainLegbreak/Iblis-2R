// 0x00000001406989A0  send a request for a path and, once it is accepted, remember the path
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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890 { char* pData; unsigned long long nSize, nCapacity; char aBuffer[16]; };
struct View_140111C30 { const char* pText; unsigned long long nLength; };
String_140035890* sub_0000000140111C30(String_140035890* pString, const View_140111C30* pView);   // 0x0000000140111C30
union Storage_14057C900
{
    unsigned long long nTagged;             // heap pointer | 1, or the object itself
    unsigned char aBuffer[0x48];
};
Storage_14057C900* sub_000000014057C900(Storage_14057C900* pThis, const Storage_14057C900* pOther);   // 0x000000014057C900
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs the same code serves as a (text, length) assign here; 0x140C46120 names its folded copy operator=
extern char g_0000000141E29010[];   // 0x0000000141E29010

// A string with a 0x9A-character buffer of its own; a negative capacity means the storage is not owned.
struct String_140069D50
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0xA0];                     // 0x18

    String_140069D50(const char* pText);   // 0x0000000140069D50
    String_140069D50(const String_140069D50& t)
    {
        sub_0000000140111C30((String_140035890*)this, (const View_140111C30*)&t);
    }
    ~String_140069D50()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Handler_140544B70
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap; tag 1 alone is no callable.
struct Function_140544B70
{
    unsigned long long aWords[10];

    Function_140544B70()
    {
        aWords[0] = 1;
    }
    Function_140544B70(const Function_140544B70& t)
    {
        sub_000000014057C900((Storage_14057C900*)this, (const Storage_14057C900*)&t);
    }
    ~Function_140544B70()
    {
        Handler_140544B70* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Handler_140544B70*>(aWords[0] & ~1ULL) : reinterpret_cast<Handler_140544B70*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct Request_140544B70
{
    String_140069D50 sPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_140544B70 tOnLoaded;           // 0xC0

    Request_140544B70(const char* t) : sPath(t), nPriority(100) {}
    Request_140544B70(const Request_140544B70& t) : sPath(t.sPath), nPriority(t.nPriority), tOnLoaded(t.tOnLoaded) {}
};

struct Client_1406989A0
{
    bool sub_00000001407C88C0(Request_140544B70 tRequest);   // 0x00000001407C88C0
    bool sub_00000001406989A0(const char* szPath);
};

// 0x00000001406989A0
bool Client_1406989A0::sub_00000001406989A0(const char* szPath)
{
    Request_140544B70 tRequest(szPath);
    bool bAccepted = sub_00000001407C88C0(tRequest);
    if (bAccepted)
        sub_0000000140069E00(g_0000000141E29010, szPath, *szPath ? strlen(szPath) : 0);
    return bAccepted;
}
