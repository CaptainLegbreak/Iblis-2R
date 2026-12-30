// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
#include <new>
struct Array_A2CEF0
{
    wchar_t* pData;                             // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    wchar_t aBuffer[16];                        // 0x18
};
void sub_00000001409B9FE0(Array_A2CEF0* pString, const wchar_t* pText, unsigned long long nLength);   // 0x00000001409B9FE0
struct WideText : Array_A2CEF0
{
    __forceinline WideText(const WideText& t) { sub_00000001409B9FE0(this, t.pData, t.nSize); }
};
template <class T>
struct Vector
{
    T* pData;                                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Vector(const Vector& t) : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) { Append(t.pData, t.pData + t.nSize); }
    __forceinline T* begin() const { return pData; }
    __forceinline T* end() const { return pData + nSize; }
    __forceinline void Append(const T* pFirst, const T* pLast)
    {
        const unsigned long long n = pLast - pFirst;
        pData = static_cast<T*>(sub_0000000140B3AC60()->Allocate(n * sizeof(T), 0x10));
        nCapacity = n;
        T* p = pData;
        for (; pFirst != pLast; ++pFirst, ++p)
            new (p) T(*pFirst);
        nSize = n;
    }
};
struct Node_1407529F0;
void sub_00000001407529F0(void* pTree, Node_1407529F0* pNode);   // 0x00000001407529F0
struct Node_14147EE30;
struct Tree_14147EE30;
Node_14147EE30* sub_000000014147EE30(Tree_14147EE30* pTree, const Node_14147EE30* pSource, Node_14147EE30* pParent);   // 0x000000014147EE30
struct Node_14147EE30
{
    Node_14147EE30* pParent;                    // 0x00
    Node_14147EE30* pLeft;                      // 0x08
    Node_14147EE30* pRight;                     // 0x10
    unsigned char nColor;                       // 0x18
};
// Values by name.
struct Tree
{
    Node_14147EE30* pRoot;                      // 0x00
    Node_14147EE30* pFirst;                     // 0x08
    Node_14147EE30* pLast;                      // 0x10
    unsigned char nColor;                       // 0x18
    unsigned long long nCount;                  // 0x20

    __forceinline Node_14147EE30* Header() { return reinterpret_cast<Node_14147EE30*>(this); }
    __forceinline Tree() : pRoot(nullptr), pFirst(Header()), pLast(Header()), nColor(0), nCount(0) {}
    __forceinline Tree(const Tree& t) : Tree() { *this = t; }
    __forceinline void Clear()
    {
        sub_00000001407529F0(this, reinterpret_cast<Node_1407529F0*>(pRoot));
        pRoot = nullptr;
        nCount = 0;
        pFirst = Header();
        pLast = Header();
    }
    __forceinline Tree& operator=(const Tree& t)
    {
        if (this != &t)
        {
            Clear();
            if (t.pRoot)
            {
                pRoot = sub_000000014147EE30(reinterpret_cast<Tree_14147EE30*>(this), t.pRoot, Header());
                Node_14147EE30* p = pRoot;
                while (p->pLeft)
                    p = p->pLeft;
                pFirst = p;
                p = pRoot;
                while (p->pRight)
                    p = p->pRight;
                pLast = p;
                nCount = t.nCount;
            }
        }
        return *this;
    }
};
// Lists of texts, with the values that go with them.
struct Batch
{
    Tree tValues;                               // 0x00
    Vector<Vector<WideText>> aaTexts;           // 0x28

    Batch(const Vector<Vector<WideText>>& a, const Tree& t);
};
// 0x000000014147F080
Batch::Batch(const Vector<Vector<WideText>>& a, const Tree& t) : tValues(t), aaTexts(a) {}
