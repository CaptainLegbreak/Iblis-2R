// iblis: std:c++17
extern "C" int __cdecl memcmp(const void*, const void*, unsigned long long);   // 0x00000001415713E0
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
[[noreturn]] void sub_0000000141396DF0();   // 0x0000000141396DF0
void sub_0000000140BC12E0(void* pMember, const void* pSource);   // 0x0000000140BC12E0
struct Text_141398AE0
{
    union
    {
        char aBuffer[16];                   // 0x00
        char* pText;                        // 0x00
    };
    unsigned long long nSize;               // 0x10
    unsigned long long nCapacity;           // 0x18

    const char* c_str() const
    {
        const char* p = aBuffer;
        if (nCapacity >= 16)
            p = pText;
        return p;
    }
    int Compare(const Text_141398AE0& t) const
    {
        return Compare(c_str(), nSize, t.c_str(), t.nSize);
    }
    static int Compare(const char* pA, unsigned long long nA, const char* pB, unsigned long long nB)
    {
        const int nResult = memcmp(pA, pB, nB < nA ? nB : nA);
        if (nResult != 0)
            return nResult;
        if (nA < nB)
            return -1;
        if (nA > nB)
            return 1;
        return 0;
    }
};
inline bool operator<(const Text_141398AE0& a, const Text_141398AE0& b) { return a.Compare(b) < 0; }
struct Node_141398A80
{
    Node_141398A80* pLeft;                  // 0x00
    Node_141398A80* pParent;                // 0x08
    Node_141398A80* pRight;                 // 0x10
    char nColor;                            // 0x18
    char bIsNil;                            // 0x19
};
struct Node_141398AE0 : Node_141398A80
{
    Text_141398AE0 tKey;                    // 0x20
    int nValue;                             // 0x40
};
struct TreeVal_141398D60
{
    Node_141398A80* pHead;                  // 0x00
    unsigned long long nSize;               // 0x08
};
struct TreeId_141398D60
{
    Node_141398A80* pParent;                // 0x00
    int nChild;                             // 0x08  0: right, 1: left
};
Node_141398A80* sub_0000000141398D60(TreeVal_141398D60* pTree, TreeId_141398D60 loc, Node_141398A80* pNew);   // 0x0000000141398D60
struct Found_141398AE0
{
    TreeId_141398D60 tPlace;                // 0x00
    Node_141398A80* pBound;                 // 0x10
};
struct Result_141398AE0
{
    Node_141398A80* pNode;                  // 0x00
    bool bNew;                              // 0x08
};
struct TempNode_141398AE0
{
    Node_141398AE0* p;                      // 0x00

    TempNode_141398AE0(Node_141398A80* pHead, const Text_141398AE0& tKey) : p(static_cast<Node_141398AE0*>(GetAllocator()->Allocate(sizeof(Node_141398AE0), 16)))
    {
        sub_0000000140BC12E0(&p->tKey, &tKey);
        p->nValue = 0;
        p->pLeft = pHead;
        p->pParent = pHead;
        p->pRight = pHead;
        p->nColor = 0;
        p->bIsNil = 0;
    }
    Node_141398AE0* Release()
    {
        Node_141398AE0* const pResult = p;
        p = nullptr;
        return pResult;
    }
};
struct Map_141398AE0 : TreeVal_141398D60
{
    static const Text_141398AE0& Key(Node_141398A80* p) { return static_cast<Node_141398AE0*>(p)->tKey; }
    Found_141398AE0 FindLowerBound(const Text_141398AE0& tKey) const
    {
        Found_141398AE0 t = {{pHead->pParent, 0}, pHead};
        Node_141398A80* p = t.tPlace.pParent;
        while (!p->bIsNil)
        {
            t.tPlace.pParent = p;
            if (Key(p) < tKey)
            {
                t.tPlace.nChild = 0;
                p = p->pRight;
            }
            else
            {
                t.tPlace.nChild = 1;
                t.pBound = p;
                p = p->pLeft;
            }
        }
        return t;
    }
    bool IsThere(Node_141398A80* pBound, const Text_141398AE0& tKey) const { return !pBound->bIsNil && !(tKey < Key(pBound)); }
    Result_141398AE0 TryEmplace(const Text_141398AE0& tKey);
};

// Finds a text in the map, or puts it in with the value 0.
// 0x0000000141398AE0
Result_141398AE0 Map_141398AE0::TryEmplace(const Text_141398AE0& tKey)
{
    const Found_141398AE0 tFound = FindLowerBound(tKey);
    if (!(tFound.pBound->bIsNil || tKey < Key(tFound.pBound)))
        return {tFound.pBound, false};
    if (nSize != 0x38E38E38E38E38Eull)
    {
        Node_141398A80* const pNew = TempNode_141398AE0(pHead, tKey).Release();
        return {sub_0000000141398D60(this, tFound.tPlace, pNew), true};
    }
    sub_0000000141396DF0();
}
