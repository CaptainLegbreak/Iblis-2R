// iblis: tls:exe
// Changes how many values each element of the owner's object carries: when the object's width differs from the
// owner's, its value rows (and its key rows, two per value row) are copied into new arrays of the new width and
// handed back to the owner, then the object's listeners are told.
struct Array_140EF7E50;
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

typedef void* (*Realloc_0000000140FBD9C0)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000140FBD9C0 g_0000000141CF8050;   // 0x0000000141CF8050
void* sub_0000000140771CE0(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771CE0

inline void* Reallocate(void* pMemory, unsigned long long nSize)
{
    if (!nSize)
    {
        if (pMemory)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pMemory, (int)nSize);
            else
                sub_0000000140771F10(pMemory, (int)nSize);
        }
        return nullptr;
    }
    if (g_0000000141CF8050)
        return g_0000000141CF8050(pMemory, nSize, 16, 0);
    return sub_0000000140771CE0(pMemory, nSize, 16, 0);
}

struct Array_140EF7E50
{
    float* pData;                           // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline Array_140EF7E50() : pData(nullptr), nSize(0), nCapacity(0) {}
    __forceinline ~Array_140EF7E50()
    {
        if (pData)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pData, 0);
            else
                sub_0000000140771F10(pData, 0);
        }
    }
};

struct Span_140EF7E50
{
    float* pData;                           // 0x00
    unsigned int nSize;                     // 0x08
};

struct Listeners_140EF7E50
{
    void sub_0000000140EFB820(void* pArgument);   // 0x0000000140EFB820
};

struct Object_140EF7E50
{
    char _pad00[0x14];
    unsigned int nWidth;                    // 0x14
    Span_140EF7E50 tTimes;                  // 0x18
    Span_140EF7E50 tValues;                 // 0x28
    Span_140EF7E50 tKeys;                   // 0x38
    char _pad48[0x68 - 0x48];
    Listeners_140EF7E50 tListeners;         // 0x68
};

struct Class_140EF7E50
{
    char _pad00[0x30];
    void** ppFields;                        // 0x30
};

struct Owner_140EF7E50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual Class_140EF7E50* GetClass();    // slot 5
    char _pad008[0x144 - 8];
    unsigned int nWidth;                    // 0x144
    char _pad148[0x178 - 0x148];
    const float* pOldTimes;                 // 0x178
    unsigned long long nOldTimes;           // 0x180
    const float* pOldValues;                // 0x188
    unsigned long long nOldValues;          // 0x190
    const float* pOldKeys;                  // 0x198
};

struct View_140EE30B0
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08
};
struct Object_140EF8280;
struct Object_140EF8190;
unsigned sub_0000000140EF5DB0(const View_140EE30B0* pName);   // 0x0000000140EF5DB0
void sub_0000000140789B10(Array_140EF7E50* pTarget, const Array_140EF7E50* pSource);   // 0x0000000140789B10
void sub_00000001407854A0(Object_140EF8280* pObject, void* pField, int* pValue);   // 0x00000001407854A0
bool sub_0000000140EF8190(Object_140EF8190* pThis);   // 0x0000000140EF8190

// 0x0000000140EF8770
void sub_0000000140EF8770(Owner_140EF7E50* pOwner, const Array_140EF7E50* pTimes, const Array_140EF7E50* pValues, const Array_140EF7E50* pKeys)
{
    if (pOwner->pOldTimes != pTimes->pData)
    {
        Array_140EF7E50 tCopy;
        sub_0000000140789B10(&tCopy, pTimes);
        static unsigned s_nIndex = [] { View_140EE30B0 tName; tName.nLength = 5; tName.pText = "Times"; return sub_0000000140EF5DB0(&tName); }();
        unsigned nIndex = s_nIndex;
        sub_00000001407854A0(reinterpret_cast<Object_140EF8280*>(pOwner), pOwner->GetClass()->ppFields[nIndex], reinterpret_cast<int*>(&tCopy));
    }
    if (pOwner->pOldValues != pValues->pData)
    {
        Array_140EF7E50 tCopy;
        sub_0000000140789B10(&tCopy, pValues);
        static unsigned s_nIndex = [] { View_140EE30B0 tName; tName.nLength = 11; tName.pText = "FloatValues"; return sub_0000000140EF5DB0(&tName); }();
        unsigned nIndex = s_nIndex;
        sub_00000001407854A0(reinterpret_cast<Object_140EF8280*>(pOwner), pOwner->GetClass()->ppFields[nIndex], reinterpret_cast<int*>(&tCopy));
    }
    if (pOwner->pOldKeys != pKeys->pData)
    {
        Array_140EF7E50 tCopy;
        sub_0000000140789B10(&tCopy, pKeys);
        static unsigned s_nIndex = [] { View_140EE30B0 tName; tName.nLength = 13; tName.pText = "FloatTangents"; return sub_0000000140EF5DB0(&tName); }();
        unsigned nIndex = s_nIndex;
        sub_00000001407854A0(reinterpret_cast<Object_140EF8280*>(pOwner), pOwner->GetClass()->ppFields[nIndex], reinterpret_cast<int*>(&tCopy));
    }
    sub_0000000140EF8190(reinterpret_cast<Object_140EF8190*>(pOwner));
}

