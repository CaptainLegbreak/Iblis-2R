inline void* operator new(size_t, void* pWhere) noexcept { return pWhere; }
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A0CB8[];   // 0x00000001416A0CB8
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct Text_140BB2AF0
{
    const char* pData;
    unsigned long long nSize;
    Text_140BB2AF0(const Text_140BB2AF0& other) { sub_000000014005CDB0((String_1400357E0*)this, (const char*)other.pData, other.nSize); }
};
struct Capture_140BB2AF0 { void* pObject; Text_140BB2AF0 tText; };
struct FuncImpl_140BB2AF0 { const void* pVtable; Capture_140BB2AF0 tCapture; };
// 0x0000000140BB2AF0
FuncImpl_140BB2AF0* sub_0000000140BB2AF0(const FuncImpl_140BB2AF0* pThis, FuncImpl_140BB2AF0* pWhere)
{
    pWhere->pVtable = g_000000014162B7F8;
    new (&pWhere->tCapture) Capture_140BB2AF0(pThis->tCapture);
    pWhere->pVtable = g_00000001416A0CB8;
    return pWhere;
}
