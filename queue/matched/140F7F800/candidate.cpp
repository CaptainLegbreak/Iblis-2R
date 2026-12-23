// iblis: tls:exe
// Changes how many values each element of the owner's object carries: when the object's width differs from the
// owner's, its value rows (and its key rows, two per value row) are copied into new arrays of the new width and
// handed back to the owner, then the object's listeners are told.
struct Array_140F7C180;
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

typedef void* (*Realloc_0000000141041C90)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000141041C90 g_0000000141DE7260;   // 0x0000000141DE7260
void* sub_00000001407E2E00(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2E00

inline void* Reallocate(void* pMemory, unsigned long long nSize)
{
    if (!nSize)
    {
        if (pMemory)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pMemory, (int)nSize);
            else
                sub_00000001407E3030(pMemory, (int)nSize);
        }
        return nullptr;
    }
    if (g_0000000141DE7260)
        return g_0000000141DE7260(pMemory, nSize, 16, 0);
    return sub_00000001407E2E00(pMemory, nSize, 16, 0);
}

struct Array_140F7C180
{
    float* pData;                           // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline Array_140F7C180() : pData(nullptr), nSize(0), nCapacity(0) {}
    __forceinline ~Array_140F7C180()
    {
        if (pData)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pData, 0);
            else
                sub_00000001407E3030(pData, 0);
        }
    }
};

struct Span_140F7C180
{
    float* pData;                           // 0x00
    unsigned int nSize;                     // 0x08
};

struct Listeners_140F7C180
{
    void sub_0000000140F7FB50(void* pArgument);   // 0x0000000140F7FB50
};

struct Object_140F7C180
{
    char _pad00[0x14];
    unsigned int nWidth;                    // 0x14
    Span_140F7C180 tTimes;                  // 0x18
    Span_140F7C180 tValues;                 // 0x28
    Span_140F7C180 tKeys;                   // 0x38
    char _pad48[0x68 - 0x48];
    Listeners_140F7C180 tListeners;         // 0x68
};

struct Class_140F7C180
{
    char _pad00[0x30];
    void** ppFields;                        // 0x30
};

struct Owner_140F7C180
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual Class_140F7C180* GetClass();    // slot 5
    char _pad008[0x144 - 8];
    unsigned int nWidth;                    // 0x144
    char _pad148[0x170 - 0x148];
    const float* pOldTimes;                 // 0x170
    unsigned long long nOldTimes;           // 0x178
    const float* pOldValues;                // 0x180
    unsigned long long nOldValues;          // 0x188
    const float* pOldKeys;                  // 0x190
};

struct View_140F673E0
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08
};
struct Object_140F7C5B0;
struct Object_140F7ECD0;
unsigned sub_0000000140F7D770(const View_140F673E0* pName);   // 0x0000000140F7D770
void sub_00000001407FAC30(Array_140F7C180* pTarget, const Array_140F7C180* pSource);   // 0x00000001407FAC30
void sub_00000001407F65C0(Object_140F7C5B0* pObject, void* pField, int* pValue);   // 0x00000001407F65C0
bool sub_0000000140F7ECD0(Object_140F7ECD0* pThis);   // 0x0000000140F7ECD0

// 0x0000000140F7F800
void sub_0000000140F7F800(Owner_140F7C180* pOwner, const Array_140F7C180* pTimes, const Array_140F7C180* pValues, const Array_140F7C180* pKeys)
{
    if (pOwner->pOldTimes != pTimes->pData)
    {
        Array_140F7C180 tCopy;
        sub_00000001407FAC30(&tCopy, pTimes);
        static unsigned s_nIndex = [] { View_140F673E0 tName; tName.nLength = 5; tName.pText = "Times"; return sub_0000000140F7D770(&tName); }();
        unsigned nIndex = s_nIndex;
        sub_00000001407F65C0(reinterpret_cast<Object_140F7C5B0*>(pOwner), pOwner->GetClass()->ppFields[nIndex], reinterpret_cast<int*>(&tCopy));
    }
    if (pOwner->pOldValues != pValues->pData)
    {
        Array_140F7C180 tCopy;
        sub_00000001407FAC30(&tCopy, pValues);
        static unsigned s_nIndex = [] { View_140F673E0 tName; tName.nLength = 11; tName.pText = "FloatValues"; return sub_0000000140F7D770(&tName); }();
        unsigned nIndex = s_nIndex;
        sub_00000001407F65C0(reinterpret_cast<Object_140F7C5B0*>(pOwner), pOwner->GetClass()->ppFields[nIndex], reinterpret_cast<int*>(&tCopy));
    }
    if (pOwner->pOldKeys != pKeys->pData)
    {
        Array_140F7C180 tCopy;
        sub_00000001407FAC30(&tCopy, pKeys);
        static unsigned s_nIndex = [] { View_140F673E0 tName; tName.nLength = 13; tName.pText = "FloatTangents"; return sub_0000000140F7D770(&tName); }();
        unsigned nIndex = s_nIndex;
        sub_00000001407F65C0(reinterpret_cast<Object_140F7C5B0*>(pOwner), pOwner->GetClass()->ppFields[nIndex], reinterpret_cast<int*>(&tCopy));
    }
    sub_0000000140F7ECD0(reinterpret_cast<Object_140F7ECD0*>(pOwner));
}

