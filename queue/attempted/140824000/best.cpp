// iblis: std:c++17
// The slot of a listener: bit 0 set means that it holds a pointer to the heap (0 when there is none), otherwise the listener
// lives in the slot itself.
struct TextListener_140824000
{
    virtual void Slot0();
    virtual void Invoke(const char* const& szName, const char* const& tOld, const char* const& tNew);
};
struct NumberListener_140824000
{
    virtual void Slot0();
    virtual void Invoke(const char* const& szName, int const& tOld, int const& tNew);
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
extern Tagged14005F1C0 g_0000000141D0AD98;   // 0x0000000141D0AD98
extern Tagged14005F1C0 g_0000000141D0B3E8;   // 0x0000000141D0B3E8

// A callable that may be empty.
template<typename T, typename V>
struct Function_140824000
{
    Tagged14005F1C0 tTagged;                // 0x00

    T* Get() const
    {
        return tTagged.bHeap ? reinterpret_cast<T*>(tTagged.nValue & ~1ull) : reinterpret_cast<T*>(const_cast<Tagged14005F1C0*>(&tTagged));
    }
    explicit operator bool() const
    {
        return Get() != nullptr;
    }
    void operator()(const char* const& szName, const V& tOld, const V& tNew) const
    {
        T* pListener = Get();
        V tNewCopy = tNew;
        V tOldCopy = tOld;
        const char* szCopy = szName;
        pListener->Invoke(szCopy, tOldCopy, tNewCopy);
    }
};

bool sub_00000001407CC970(const char* szName, char* szBuffer, unsigned int nBufferSize);   // 0x00000001407CC970
bool sub_00000001407CCAD0(const char* szName, const char* szValue);   // 0x00000001407CCAD0
bool sub_00000001407CCD80(const char* szName, int* pValue);   // 0x00000001407CCD80
bool sub_00000001407CCEB0(const char* szName, unsigned int nValue);   // 0x00000001407CCEB0

// The number saved under a name, 0 when there is none.
inline int GetSavedNumber(const char* szName)
{
    int nValue = 0;
    sub_00000001407CCD80(szName, &nValue);
    return nValue;
}

struct Setting_140824000
{
    void* pVtbl;                            // 0x00
    bool bText;                             // 0x08
    int nValue;                             // 0x0C
    char szValue[0x38];                     // 0x10
    const char* szName;                     // 0x48

    void Save();
};

// Tells the listener about the setting's new value, then stores it.
// 0x0000000140824000
void Setting_140824000::Save()
{
    if (bText)
    {
        char szOld[32] = {};
        sub_00000001407CC970(szName, szOld, sizeof(szOld));
        const Function_140824000<TextListener_140824000, const char*>& tListener = reinterpret_cast<const Function_140824000<TextListener_140824000, const char*>&>(g_0000000141D0AD98);
        if (tListener)
            tListener(szName, szOld, szValue);
        sub_00000001407CCAD0(szName, szValue);
    }
    else
    {
        const int nOld = GetSavedNumber(szName);
        const Function_140824000<NumberListener_140824000, int>& tListener = reinterpret_cast<const Function_140824000<NumberListener_140824000, int>&>(g_0000000141D0B3E8);
        if (tListener)
            tListener(szName, nOld, nValue);
        sub_00000001407CCEB0(szName, nValue);
    }
}
