 
 
struct CRITICAL_SECTION { void* p[5]; };
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
extern int g_0000000141C48F60;   // 0x0000000141C48F60
void sub_0000000140EE72F0(char* pThis);   // 0x0000000140EE72F0
// iblis: differs called with the pool alone; the other arguments only pass through to the lock

inline void FreeMemory(void* p)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(p, 0);
    else
        sub_0000000140771F10(p, 0);
}
template <class T> inline void Delete(T* p) { p->~T(); FreeMemory(p); }
struct View_140EE6D10
{
    char a00[0x8];
    unsigned int nUsed;                     // 0x08
    char a0C[0xC];
};
struct Block_140EE6D10
{
    virtual ~Block_140EE6D10();             // 0x00

    long nReferences;                       // 0x08
    char a0C[0x4];
    unsigned int nUsed;                     // 0x10
    unsigned int nBytes;                    // 0x14
    char a18[0x10];
    View_140EE6D10* pViews;                 // 0x28
    unsigned int nViews;                    // 0x30

    __forceinline int Take(unsigned int& nWanted)
    {
        const unsigned int nOld = nUsed;
        const unsigned int nFree = Free();
        nWanted = nFree < nWanted ? nFree : nWanted;
        nUsed = nOld + nWanted;
        for (unsigned int i = 0; i < nViews; ++i)
            pViews[i].nUsed = nOld + nWanted;
        return nOld;
    }
    unsigned int Free() const { return nBytes - nUsed; }
    void AddRef() { _InterlockedIncrement(&nReferences); }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nReferences, -1) == 1)
        {
            this->~Block_140EE6D10();
            FreeMemory(this);
        }
    }
};
struct BlockRef_140EE6D10
{
    Block_140EE6D10* p;                     // 0x00

    BlockRef_140EE6D10() : p(nullptr) {}
    enum Own { OWN };
    BlockRef_140EE6D10(Block_140EE6D10* q, Own) : p(q) {}
    BlockRef_140EE6D10(Block_140EE6D10* q) : p(q) { if (p) p->AddRef(); }
    BlockRef_140EE6D10(const BlockRef_140EE6D10& o) : p(o.p) { if (p) p->AddRef(); }
    BlockRef_140EE6D10(BlockRef_140EE6D10&& o) : p(o.p) { o.p = nullptr; }
    BlockRef_140EE6D10& operator=(BlockRef_140EE6D10&& o)
    {
        Block_140EE6D10* const q = o.p;
        o.p = p;
        p = q;
        return *this;
    }
    Block_140EE6D10* Detach()
    {
        Block_140EE6D10* const q = p;
        p = nullptr;
        return q;
    }
    ~BlockRef_140EE6D10() { if (p) p->Release(); }
};
// A new block whose first reference goes to the caller.
struct NewBlock_140EE6D10
{
    Block_140EE6D10* p;                     // 0x00

    NewBlock_140EE6D10(Block_140EE6D10* q) : p(q) {}
};
// A piece of a block.
struct Piece_140EE6D10
{
    BlockRef_140EE6D10 pBlock;              // 0x00
    unsigned int nOffset;                   // 0x08
    unsigned int nSize;                     // 0x0C

    Piece_140EE6D10() : nOffset(0), nSize(0) {}
    Piece_140EE6D10(unsigned int o) : nOffset(o), nSize(0) {}
    Piece_140EE6D10(BlockRef_140EE6D10&& p, unsigned int o, unsigned int n) : pBlock(static_cast<BlockRef_140EE6D10&&>(p)), nOffset(o), nSize(n) {}
    Piece_140EE6D10(const BlockRef_140EE6D10& p, unsigned int o, unsigned int n) : pBlock(p), nOffset(o), nSize(n) {}
};
struct Pool_140EE6D10
{
    char a00[0x8];
    unsigned int n08;                       // 0x08
    unsigned int n0C;                       // 0x0C
    char a10[0x28];
    Block_140EE6D10** pBlocks;              // 0x38
    unsigned int nBlocks;                   // 0x40
    char a44[0x4];
    CRITICAL_SECTION tLock;                 // 0x48
    char a70[0x4];
    long nTotal;                            // 0x74

    NewBlock_140EE6D10 sub_0000000140EE6E90(unsigned int n1, unsigned int n2, bool bAdd);   // 0x0000000140EE6E90
    Piece_140EE6D10 sub_0000000140EE6D10(unsigned int nSize, unsigned int nWanted);   // 0x0000000140EE6D10
    __forceinline Block_140EE6D10* Find(unsigned int nWanted)
    {
        for (unsigned int i = 0; i < nBlocks; ++i)
        {
            Block_140EE6D10* const p = pBlocks[i];
            if (p->Free() >= nWanted)
            {
                p->AddRef();
                return p;
            }
        }
        const NewBlock_140EE6D10 tNew = sub_0000000140EE6E90(n08, n0C, true);
        return tNew.p;
    }
};
inline Piece_140EE6D10 MakePiece(const BlockRef_140EE6D10& pBlock, unsigned int nOffset, unsigned int nSize) { if (nOffset != g_0000000141C48F60) return Piece_140EE6D10(pBlock, nOffset, nSize); return Piece_140EE6D10(); }
struct Guard_140EE6D10
{
    Pool_140EE6D10* p;

    Guard_140EE6D10(Pool_140EE6D10* q) : p(q) { sub_0000000140EE72F0((char*)p); }
    ~Guard_140EE6D10() { LeaveCriticalSection(&p->tLock); }
};

// Takes nSize bytes, or what is left of a block that still has nWanted free; makes a new block when none has.
// 0x0000000140EE6D10
Piece_140EE6D10 Pool_140EE6D10::sub_0000000140EE6D10(unsigned int nSize, unsigned int nWanted)
{
    if (nWanted > nSize || nWanted == 0)
        nWanted = nSize;
    sub_0000000140EE72F0((char*)this);
    Piece_140EE6D10 t(BlockRef_140EE6D10(Find(nWanted), BlockRef_140EE6D10::OWN), 0xFFFFFFFF, nSize);
#ifndef SIZE
#define SIZE t.nSize
#endif
    if (t.pBlock.p)
    {
        t.nOffset = t.pBlock.p->Take(SIZE);
        _InterlockedExchangeAdd(&nTotal, SIZE);
    }
    LeaveCriticalSection(&tLock);
    if (t.nOffset != g_0000000141C48F60)
        return Piece_140EE6D10(t.pBlock, t.nOffset, SIZE);
    return Piece_140EE6D10();
}
