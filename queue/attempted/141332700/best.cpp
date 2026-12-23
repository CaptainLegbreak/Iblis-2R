// iblis: std:c++17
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

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    static unsigned long long Length(const char* pText) { return *pText ? strlen(pText) : 0; }
    __forceinline String_140035890(const char* pText)
    {
        sub_000000014005CDA0(this, pText, Length(pText));
    }
    __forceinline ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
    __forceinline String_140035890& operator=(const char* pText) { return assign(pText, Length(pText)); }
};

struct Map_140C03CC0;
struct String_140CA9E50;
struct String_140C03CC0;
String_140C03CC0* sub_0000000140C03CC0(Map_140C03CC0* pMap, const String_140CA9E50* pKey);   // 0x0000000140C03CC0

struct ILock_141332700
{
    virtual void Slot0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};
struct LockGuard_141332700
{
    ILock_141332700* pLock;
    explicit LockGuard_141332700(ILock_141332700* pTarget) : pLock(pTarget) { pLock->Lock(false); }
    ~LockGuard_141332700() { pLock->Unlock(); }
};

struct IBackend_141332700
{
    virtual void Slot0();
    virtual bool Set(const String_140035890& sKey, const String_140035890& sValue);
};

struct Settings_141332700
{
    char unk00[0x20];
    ILock_141332700* pLock;                 // 0x20
    IBackend_141332700* pBackend;           // 0x28
    char unk30[0x30];
    char tValues[0x20];                     // 0x60
};

// Hands a named value to the backend; one it doesn't take is kept here instead.
// 0x0000000141332700
bool sub_0000000141332700(Settings_141332700* pThis, const char* szKey, const char* szValue)
{
    LockGuard_141332700 tGuard(pThis->pLock);
    if (!szKey || !szValue)
        return false;
    IBackend_141332700* const pBackend = pThis->pBackend;
    if (pBackend->Set(String_140035890(szKey), String_140035890(szValue)))
        return true;
    {
        const String_140035890 sKey(szKey);
        String_140035890* const pValue = (String_140035890*)sub_0000000140C03CC0((Map_140C03CC0*)pThis->tValues, (const String_140CA9E50*)&sKey);
        *pValue = szValue;
    }
    return false;
}
