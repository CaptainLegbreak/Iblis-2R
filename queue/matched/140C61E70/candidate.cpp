struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // 0x20
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[16];                       // 0x18

    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
struct Text_140C61E70 : String_1400357E0
{
    Text_140C61E70()
    {
        pData = aInline;
        nSize = 0;
        nCapacity = 0x800000000000000Full;
        aInline[0] = 0;
    }
    ~Text_140C61E70() { Free(this); }
    static __forceinline void Free(String_1400357E0* p)
    {
        if (!(p->nCapacity & 0x8000000000000000ull))
        {
            char* const pText = p->pData;
            sub_0000000140B3AC60()->Free(pText);
        }
    }
};
struct Object_140C6BCA0;
String_1400357E0* sub_0000000140C6BCA0(Object_140C6BCA0* pThis, String_1400357E0* pOut);   // 0x0000000140C6BCA0
struct Result_140C61E70 : String_1400357E0
{
    Result_140C61E70() {}
    ~Result_140C61E70() { Text_140C61E70::Free(this); }
};
struct StringView_1401A9400
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
};
struct StringView_0000000140077380;
const char* StrGetStringByKey(const StringView_0000000140077380& tKey);   // 0x0000000140477D70
void* sub_0000000140084AD0(void* pThis, const char* szFormat, ...);   // 0x0000000140084AD0
struct StringView_140C714D0
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
};
struct Label_140C714D0;
void sub_0000000140612A50(Label_140C714D0* pLabel, const StringView_140C714D0* pText);   // 0x0000000140612A50

struct Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pValue);   // 0x000000014005EF70
struct IP { virtual void Destroy(int nFlags); };
extern void* g_000000014162E3E8[];   // 0x000000014162E3E8
bool sub_00000001402DCD20(int nValue);   // 0x00000001402DCD20
struct Storage_14006E5A0
{
    unsigned long long aWords[5];
};
Storage_14006E5A0* sub_00000001404A1050(Storage_14006E5A0* pTo, const Storage_14006E5A0* pFrom);   // 0x00000001404A1050
struct Callable_140C61E70
{
    union { void* pVtbl; unsigned long long nWord; };   // 0x00
    bool (*pfnTest)(int);                   // 0x08
    void* p10;
    void* p18;
    void* p20;

    Callable_140C61E70(bool (*pfn)(int)) { pfnTest = pfn; pVtbl = g_000000014162E3E8; }
    ~Callable_140C61E70()
    {
        IP* p = nWord & 1 ? (IP*)(nWord & ~1ull) : (IP*)this;
        if (!p)
            return;
        p->Destroy(0);
        sub_000000014005EF70((Tagged14005F1C0*)this);
    }
};
struct Label_140C61E70
{
    char pad000[0x88];
    String_1400357E0 tText;                 // 0x088

    void sub_0000000140607800();   // 0x0000000140607800
    void SetText(const StringView_140C714D0& t)
    {
        tText.assign(t.pText, t.nLength);
        sub_0000000140607800();
    }
};
struct Input_140C61E70
{
    char pad000[0x9F8];
    Storage_14006E5A0 tFilter;              // 0x9F8
};
struct Panel_140C62290;
void sub_0000000140C62290(Panel_140C62290* pThis);   // 0x0000000140C62290
struct Dialog_140C61E70
{
    char pad000[0x1B0];
    Label_140C61E70* pTitle;                // 0x1B0
    Input_140C61E70* pInput;                // 0x1B8
    char pad1C0[8];
    String_14007A040 tName;                 // 0x1C8

    void sub_0000000140605FC0();   // 0x0000000140605FC0
};

inline StringView_140C714D0 View(const String_1400357E0& t) { StringView_140C714D0 r = { t.pData, t.nSize }; return r; }
inline StringView_140C714D0 View(const String_14007A040& t) { StringView_140C714D0 r = { t.pData, t.nSize }; return r; }
inline const char* GetText(const StringView_1401A9400& tKey) { return StrGetStringByKey(reinterpret_cast<const StringView_0000000140077380&>(tKey)); }

// Fills the dialog that gives a loot filter profile another name.
// 0x0000000140C61E70
void sub_0000000140C61E70(Dialog_140C61E70* pDialog)
{
    pDialog->sub_0000000140605FC0();
    {
        Result_140C61E70 tName;
        pDialog->tName.MoveFrom(*reinterpret_cast<String_14007A040*>(sub_0000000140C6BCA0(reinterpret_cast<Object_140C6BCA0*>(pDialog), &tName)));
    }
    if (pDialog->pTitle)
    {
        Text_140C61E70 tTitle;
        const char* szName = pDialog->tName.pData;
        const StringView_1401A9400 tKey = { "RenameProfileLabel", 18 };
        const char* szFormat = GetText(tKey);
        sub_0000000140084AD0(&tTitle, szFormat, szName);
        pDialog->pTitle->SetText(View(tTitle));
    }
    if (pDialog->pInput)
    {
        sub_00000001404A1050(&pDialog->pInput->tFilter, reinterpret_cast<const Storage_14006E5A0*>(&static_cast<const Callable_140C61E70&>(Callable_140C61E70(sub_00000001402DCD20))));
        const StringView_140C714D0 tText = View(pDialog->tName);
        sub_0000000140612A50(reinterpret_cast<Label_140C714D0*>(pDialog->pInput), &tText);
    }
    sub_0000000140C62290(reinterpret_cast<Panel_140C62290*>(pDialog));
}
