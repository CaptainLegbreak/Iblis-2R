// iblis: std:c++17
extern "C" int __cdecl memcmp(const void*, const void*, unsigned long long);   // 0x00000001414E2DA0
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
[[noreturn]] void sub_0000000141307F90();   // 0x0000000141307F90
void sub_0000000140B46FA0(void* pMember, const void* pSource);   // 0x0000000140B46FA0
struct Text_141309C80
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
    int Compare(const Text_141309C80& t) const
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
inline bool operator<(const Text_141309C80& a, const Text_141309C80& b) { return a.Compare(b) < 0; }
struct Node_141309C20
{
    Node_141309C20* pLeft;                  // 0x00
    Node_141309C20* pParent;                // 0x08
    Node_141309C20* pRight;                 // 0x10
    char nColor;                            // 0x18
    char bIsNil;                            // 0x19
};
struct Node_141309C80 : Node_141309C20
{
    Text_141309C80 tKey;                    // 0x20
    int nValue;                             // 0x40
};
struct TreeVal_141309F00
{
    Node_141309C20* pHead;                  // 0x00
    unsigned long long nSize;               // 0x08
};
struct TreeId_141309F00
{
    Node_141309C20* pParent;                // 0x00
    int nChild;                             // 0x08  0: right, 1: left
};
Node_141309C20* sub_0000000141309F00(TreeVal_141309F00* pTree, TreeId_141309F00 loc, Node_141309C20* pNew);   // 0x0000000141309F00
struct Found_141309C80
{
    TreeId_141309F00 tPlace;                // 0x00
    Node_141309C20* pBound;                 // 0x10
};
struct Result_141309C80
{
    Node_141309C20* pNode;                  // 0x00
    bool bNew;                              // 0x08
};
struct TempNode_141309C80
{
    Node_141309C80* p;                      // 0x00

    TempNode_141309C80(Node_141309C20* pHead, const Text_141309C80& tKey) : p(static_cast<Node_141309C80*>(GetAllocator()->Allocate(sizeof(Node_141309C80), 16)))
    {
        sub_0000000140B46FA0(&p->tKey, &tKey);
        p->nValue = 0;
        p->pLeft = pHead;
        p->pParent = pHead;
        p->pRight = pHead;
        p->nColor = 0;
        p->bIsNil = 0;
    }
    Node_141309C80* Release()
    {
        Node_141309C80* const pResult = p;
        p = nullptr;
        return pResult;
    }
};
struct Map_141309C80 : TreeVal_141309F00
{
    static const Text_141309C80& Key(Node_141309C20* p) { return static_cast<Node_141309C80*>(p)->tKey; }
    Found_141309C80 FindLowerBound(const Text_141309C80& tKey) const
    {
        Found_141309C80 t = {{pHead->pParent, 0}, pHead};
        Node_141309C20* p = t.tPlace.pParent;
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
    bool IsThere(Node_141309C20* pBound, const Text_141309C80& tKey) const { return !pBound->bIsNil && !(tKey < Key(pBound)); }
    Result_141309C80 TryEmplace(const Text_141309C80& tKey);
};

// Finds a text in the map, or puts it in with the value 0.
// 0x0000000141309C80
Result_141309C80 Map_141309C80::TryEmplace(const Text_141309C80& tKey)
{
    const Found_141309C80 tFound = FindLowerBound(tKey);
    if (!(tFound.pBound->bIsNil || tKey < Key(tFound.pBound)))
        return {tFound.pBound, false};
    if (nSize != 0x38E38E38E38E38Eull)
    {
        Node_141309C20* const pNew = TempNode_141309C80(pHead, tKey).Release();
        return {sub_0000000141309F00(this, tFound.tPlace, pNew), true};
    }
    sub_0000000141307F90();
}
