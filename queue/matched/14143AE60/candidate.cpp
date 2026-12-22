// reads every certificate of the peer's chain into a list
#include <new>
extern "C" __declspec(dllimport) const struct Certificate_14143AE60* CertGetIssuerCertificateFromStore(void* hStore, const struct Certificate_14143AE60* pSubject, const struct Certificate_14143AE60* pPrevious, unsigned long* pnFlags);
extern "C" __declspec(dllimport) int CertFreeCertificateContext(const struct Certificate_14143AE60* pContext);
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Certificate_14143AE60
{
    unsigned long nEncoding;                // 0x00
    unsigned char* pEncoded;                // 0x08
    unsigned long nEncoded;                 // 0x10
    void* pInfo;                            // 0x18
    void* hStore;                           // 0x20
};
struct Text_14143AE60
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nBits;               // 0x10
    char aRoom[0x10];                       // 0x18

    __forceinline Text_14143AE60() : pData(aRoom), nSize(0), nBits(0x800000000000000F) { *pData = 0; }
};
struct Buffer_14143AE60
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nBits : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Buffer_14143AE60() : pData(nullptr), nSize(0), nBits(0), bNotOwned(0) {}
};
struct Info_14143AE60
{
    Text_14143AE60 aTexts[3];               // 0x00
    Buffer_14143AE60 aBuffers[3];           // 0x78
    void* pLists;                           // 0xC0

    __forceinline Info_14143AE60() : pLists(nullptr) {}
    Info_14143AE60(Info_14143AE60&& t);   // 0x0000000141439980
    ~Info_14143AE60();   // 0x000000014143B1B0
};
typedef Info_14143AE60 Item_14143AE60;
struct Vector_14143AE60
{
    Item_14143AE60* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Vector_14143AE60() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    __declspec(noalias) Vector_14143AE60(Vector_14143AE60&& t);   // 0x000000014143B920
    __forceinline ~Vector_14143AE60()
    {
        DestroyRange(pData, pData + nSize);
        if (!bNotOwned)
        {
            void* const pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
    static __forceinline void MoveRange(Item_14143AE60* p, Item_14143AE60* pEnd, Item_14143AE60* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_14143AE60(static_cast<Item_14143AE60&&>(*p));
    }
    static __forceinline void DestroyRange(Item_14143AE60* p, Item_14143AE60* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Info_14143AE60();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_14143AE60* const pNew = static_cast<Item_14143AE60*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Item_14143AE60), 16));
            MoveRange(pData, pData + nSize, pNew);
            DestroyRange(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void Add(Item_14143AE60&& t)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        new (pData + nSize) Item_14143AE60(static_cast<Item_14143AE60&&>(t));
        ++nSize;
    }
};
struct Held_14143AE60
{
    const Certificate_14143AE60* p;         // 0x00

    __forceinline Held_14143AE60(const Certificate_14143AE60* pNew) : p(pNew) {}
    __forceinline ~Held_14143AE60() { if (p) CertFreeCertificateContext(p); }
};
struct Peer_14143AE60
{
    const Certificate_14143AE60* sub_000000014143AC00();   // 0x000000014143AC00
    // The first argument is never read; the original leaves whatever rcx holds.
    static bool sub_000000014143D940(unsigned long long, const Certificate_14143AE60* pContext, Info_14143AE60* pInfo);   // 0x000000014143D940
    Vector_14143AE60 GetChain();
};

// 0x000000014143AE60
Vector_14143AE60 Peer_14143AE60::GetChain()
{
    Vector_14143AE60 tAll;
    const Certificate_14143AE60* pContext = sub_000000014143AC00();
    if (!pContext)
        return static_cast<Vector_14143AE60&&>(tAll);
    void* const hStore = pContext->hStore;
    while (pContext)
    {
        const Held_14143AE60 tHeld(pContext);
        Info_14143AE60 tInfo;
        if (sub_000000014143D940(0x800000000000000F, pContext, &tInfo))
            tAll.Add(static_cast<Info_14143AE60&&>(tInfo));
        unsigned long nFlags = 0;
        pContext = CertGetIssuerCertificateFromStore(hStore, pContext, nullptr, &nFlags);
    }
    return static_cast<Vector_14143AE60&&>(tAll);
}
