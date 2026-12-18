// Source/D2BackendServices/BGS/BGSAccountStorage.cpp
// Forwarder: passes the 16-byte key and the 8-byte handle by value to 0x1413C76F0 with the storage at +0x08. Written
// from the disassembly.

struct BGSAccountStorageKey
{
    // member-wise copy constructor: the by-value copy is made field by field (two qword moves), not with movups
    BGSAccountStorageKey(const BGSAccountStorageKey& tOther) : szData(tOther.szData), nLength(tOther.nLength) {}

    const char* szData;                              // +0x00
    unsigned long long nLength;                      // +0x08
};

struct BGSAccountStorageHandle
{
    void* pData;                                     // +0x00
};

struct sub_00000001413C7C20_Self
{
    char _unk0x00[0x8];
    void* pStorage;                                  // +0x08
};

void sub_00000001413C76F0(void* pStorage, BGSAccountStorageKey tKey, BGSAccountStorageHandle tHandle);   // 0x00000001413C76F0

// 0x00000001413C7C20
void sub_00000001413C7C20(sub_00000001413C7C20_Self* pSelf, const BGSAccountStorageKey& tKey, const BGSAccountStorageHandle& tHandle)
{
    sub_00000001413C76F0(pSelf->pStorage, tKey, tHandle);
}
