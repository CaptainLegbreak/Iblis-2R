extern "C" unsigned long long __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)
extern const char g_00000001416515F0[];   // 0x00000001416515F0
void sub_000000014005CDB0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDB0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Object_1405F75A0
{
    const void* pVtbl;                      // 0x00
    char aName[0x28];                       // 0x08
    void* pOwner;                           // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    void* p48;                              // 0x48
    bool b50;                               // 0x50
    bool b51;                               // 0x51
    bool b52;                               // 0x52
    void* p58;                              // 0x58
    void* p60;                              // 0x60
    void* p68;                              // 0x68
    void* p70;                              // 0x70
    void* p78;                              // 0x78
    float f80;                              // 0x80
};

inline unsigned long long Length_1405F75A0(const char* sz)
{
    return *sz != 0 ? strlen(sz) : 0;
}

// Constructor: sets the vtable, copies the name, stores the owner and clears the rest.
// 0x00000001405F75A0
Object_1405F75A0* sub_00000001405F75A0(Object_1405F75A0* pThis, const char* szName, void* pOwner)
{
    pThis->pVtbl = g_00000001416515F0;
    void* pName = pThis->aName;
    unsigned long long nLength = Length_1405F75A0(szName);
    sub_000000014005CDB0(pName, szName, nLength);
    pThis->pOwner = pOwner;
    pThis->p38 = 0;
    pThis->p40 = 0;
    pThis->p48 = 0;
    pThis->b50 = true;
    pThis->b51 = true;
    pThis->b52 = false;
    pThis->p58 = 0;
    pThis->p60 = 0;
    pThis->p68 = 0;
    pThis->p70 = 0;
    pThis->p78 = 0;
    pThis->f80 = 1.0f;
    return pThis;
}
