typedef struct HKEY__* HKEY;
extern "C" __declspec(dllimport) long __stdcall RegQueryValueExW(HKEY hKey, const wchar_t* szName, unsigned long* pReserved, unsigned long* pType, unsigned char* pData, unsigned long* pSize);
extern "C" void __cdecl free(void* pMemory);   // 0x00000001414E8158
// iblis: differs a few files declare it without its argument
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_A2CEF0;
void sub_00000001409B9FE0(Array_A2CEF0* pString, const wchar_t* pText, unsigned long long nLength);   // 0x00000001409B9FE0

struct String_14147FE40
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// ATL's conversion from narrow to wide text, with room for 260 characters in the object.
struct Wide_141478670
{
    wchar_t* m_psz;                         // 0x000
    wchar_t m_szBuffer[260];                // 0x008

    Wide_141478670(const char* szText) : m_psz(m_szBuffer) { Init(szText); }
    void Init(const char* szText);          // 0x0000000141478670
    ~Wide_141478670()
    {
        if (m_psz != m_szBuffer)
            free(m_psz);
    }
    operator const wchar_t*() const { return m_psz; }
};

inline unsigned long long Length(const wchar_t* szText)
{
    if (*szText != 0)
    {
        unsigned long long n = ~0ull;
        do
            ++n;
        while (szText[n] != 0);
        return n;
    }
    return 0;
}

struct WideString_14147FE40
{
    wchar_t* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    wchar_t aBuffer[16];                    // 0x18

    WideString_14147FE40(const wchar_t* szText) { sub_00000001409B9FE0((Array_A2CEF0*)this, szText, Length(szText)); }
    ~WideString_14147FE40()
    {
        if (!bNotOwned)
        {
            wchar_t* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
inline WideString_14147FE40 ToWide(const char* szText)
{
    return WideString_14147FE40(Wide_141478670(szText));
}

// An open registry key.
struct Key_14147FE40
{
    HKEY hKey;                              // 0x00

    long Query(const String_14147FE40& tName, unsigned long& nType, unsigned long& nValue, unsigned long& nSize) const
    {
        return RegQueryValueExW(hKey, ToWide(tName.pData).pData, nullptr, &nType, (unsigned char*)&nValue, &nSize);
    }
    unsigned long sub_000000014147FE40(const String_14147FE40& tName) const;   // 0x000000014147FE40
};

// The number stored under this name, or 0.
// 0x000000014147FE40
unsigned long Key_14147FE40::sub_000000014147FE40(const String_14147FE40& tName) const
{
    unsigned long nResult = 0;
    if (hKey)
    {
        unsigned long nType = 4;
        unsigned long nSize = 4;
        unsigned long nValue = 0;
        if (Query(tName, nType, nValue, nSize) == 0)
            nResult = nValue;
    }
    return nResult;
}
