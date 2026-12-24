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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    static unsigned long long Length(const char* pText) { return *pText ? strlen(pText) : 0; }
    __forceinline String_1400357E0(const char* pText)
    {
        sub_000000014005CDB0(this, pText, Length(pText));
    }
    __forceinline ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    __forceinline String_1400357E0& operator=(const char* pText) { return assign(pText, Length(pText)); }
};

struct Map_140B89240;
struct String_140C2E2D0;
struct String_140B89240;
String_140B89240* sub_0000000140B89240(Map_140B89240* pMap, const String_140C2E2D0* pKey);   // 0x0000000140B89240

struct ILock_1412ABBD0
{
    virtual void Slot0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};
struct LockGuard_1412ABBD0
{
    ILock_1412ABBD0* pLock;
    explicit LockGuard_1412ABBD0(ILock_1412ABBD0* pTarget) : pLock(pTarget) { pLock->Lock(false); }
    ~LockGuard_1412ABBD0() { pLock->Unlock(); }
};

struct IBackend_1412ABBD0
{
    virtual void Slot0();
    virtual bool Set(const String_1400357E0& sKey, const String_1400357E0& sValue);
};

struct Settings_1412ABBD0
{
    char unk00[0x20];
    ILock_1412ABBD0* pLock;                 // 0x20
    IBackend_1412ABBD0* pBackend;           // 0x28
    char unk30[0x30];
    char tValues[0x20];                     // 0x60
};

// Hands a named value to the backend; one it doesn't take is kept here instead.
// 0x00000001412ABBD0
bool sub_00000001412ABBD0(Settings_1412ABBD0* pThis, const char* szKey, const char* szValue)
{
    LockGuard_1412ABBD0 tGuard(pThis->pLock);
    if (!szKey || !szValue)
        return false;
    IBackend_1412ABBD0* const pBackend = pThis->pBackend;
    if (pBackend->Set(String_1400357E0(szKey), String_1400357E0(szValue)))
        return true;
    {
        const String_1400357E0 sKey(szKey);
        String_1400357E0* const pValue = (String_1400357E0*)sub_0000000140B89240((Map_140B89240*)pThis->tValues, (const String_140C2E2D0*)&sKey);
        *pValue = szValue;
    }
    return false;
}
