inline void* operator new(size_t, void* pWhere) noexcept { return pWhere; }
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014178E1D0[];   // 0x000000014178E1D0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct Text_140C2DA80
{
    const char* pData;
    unsigned long long nSize;
    Text_140C2DA80(const Text_140C2DA80& other) { sub_000000014005CDA0((String_140035890*)this, (const char*)other.pData, other.nSize); }
};
struct Capture_140C2DA80 { void* pObject; Text_140C2DA80 tText; };
struct FuncImpl_140C2DA80 { const void* pVtable; Capture_140C2DA80 tCapture; };
// 0x0000000140C2DA80
FuncImpl_140C2DA80* sub_0000000140C2DA80(const FuncImpl_140C2DA80* pThis, FuncImpl_140C2DA80* pWhere)
{
    pWhere->pVtable = g_0000000141717548;
    new (&pWhere->tCapture) Capture_140C2DA80(pThis->tCapture);
    pWhere->pVtable = g_000000014178E1D0;
    return pWhere;
}
