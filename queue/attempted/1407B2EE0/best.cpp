// iblis: std:c++17
// The slot of a listener: bit 0 set means that it holds a pointer to the heap (0 when there is none), otherwise the listener
// lives in the slot itself.
struct TextListener_1407B2EE0
{
    virtual void Slot0();
    virtual void Invoke(const char* const& szName, const char* const& tOld, const char* const& tNew);
};
struct NumberListener_1407B2EE0
{
    virtual void Slot0();
    virtual void Invoke(const char* const& szName, int const& tOld, int const& tNew);
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
extern Tagged14005F1C0 g_0000000141C1C288;   // 0x0000000141C1C288
extern Tagged14005F1C0 g_0000000141C1C338;   // 0x0000000141C1C338

// A callable that may be empty.
template<typename T, typename V>
struct Function_1407B2EE0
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

bool sub_000000014075BA50(const char* szName, char* szBuffer, unsigned int nBufferSize);   // 0x000000014075BA50
bool sub_000000014075BBB0(const char* szName, const char* szValue);   // 0x000000014075BBB0
bool sub_000000014075BE60(const char* szName, int* pValue);   // 0x000000014075BE60
bool sub_000000014075BF80(const char* szName, unsigned int nValue);   // 0x000000014075BF80

// The number saved under a name, 0 when there is none.
inline int GetSavedNumber(const char* szName)
{
    int nValue = 0;
    sub_000000014075BE60(szName, &nValue);
    return nValue;
}

struct Setting_1407B2EE0
{
    void* pVtbl;                            // 0x00
    bool bText;                             // 0x08
    int nValue;                             // 0x0C
    char szValue[0x38];                     // 0x10
    const char* szName;                     // 0x48

    void Save();
};

// Tells the listener about the setting's new value, then stores it.
// 0x00000001407B2EE0
void Setting_1407B2EE0::Save()
{
    if (bText)
    {
        char szOld[32] = {};
        sub_000000014075BA50(szName, szOld, sizeof(szOld));
        const Function_1407B2EE0<TextListener_1407B2EE0, const char*>& tListener = reinterpret_cast<const Function_1407B2EE0<TextListener_1407B2EE0, const char*>&>(g_0000000141C1C288);
        if (tListener)
            tListener(szName, szOld, szValue);
        sub_000000014075BBB0(szName, szValue);
    }
    else
    {
        const int nOld = GetSavedNumber(szName);
        const Function_1407B2EE0<NumberListener_1407B2EE0, int>& tListener = reinterpret_cast<const Function_1407B2EE0<NumberListener_1407B2EE0, int>&>(g_0000000141C1C338);
        if (tListener)
            tListener(szName, nOld, nValue);
        sub_000000014075BF80(szName, nValue);
    }
}
