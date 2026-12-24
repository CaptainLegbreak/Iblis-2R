// reads every certificate of the peer's chain into a list
#include <new>
extern "C" __declspec(dllimport) const struct Certificate_1413AC030* CertGetIssuerCertificateFromStore(void* hStore, const struct Certificate_1413AC030* pSubject, const struct Certificate_1413AC030* pPrevious, unsigned long* pnFlags);
extern "C" __declspec(dllimport) int CertFreeCertificateContext(const struct Certificate_1413AC030* pContext);
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Certificate_1413AC030
{
    unsigned long nEncoding;                // 0x00
    unsigned char* pEncoded;                // 0x08
    unsigned long nEncoded;                 // 0x10
    void* pInfo;                            // 0x18
    void* hStore;                           // 0x20
};
struct Text_1413AC030
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nBits;               // 0x10
    char aRoom[0x10];                       // 0x18

    __forceinline Text_1413AC030() : pData(aRoom), nSize(0), nBits(0x800000000000000F) { *pData = 0; }
};
struct Buffer_1413AC030
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nBits : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Buffer_1413AC030() : pData(nullptr), nSize(0), nBits(0), bNotOwned(0) {}
};
struct Info_1413AC030
{
    Text_1413AC030 aTexts[3];               // 0x00
    Buffer_1413AC030 aBuffers[3];           // 0x78
    void* pLists;                           // 0xC0

    __forceinline Info_1413AC030() : pLists(nullptr) {}
    Info_1413AC030(Info_1413AC030&& t);   // 0x00000001413AAB50
    ~Info_1413AC030();   // 0x00000001413AC380
};
typedef Info_1413AC030 Item_1413AC030;
struct Vector_1413AC030
{
    Item_1413AC030* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Vector_1413AC030() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    __declspec(noalias) Vector_1413AC030(Vector_1413AC030&& t);   // 0x00000001413ACAF0
    __forceinline ~Vector_1413AC030()
    {
        DestroyRange(pData, pData + nSize);
        if (!bNotOwned)
        {
            void* const pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    static __forceinline void MoveRange(Item_1413AC030* p, Item_1413AC030* pEnd, Item_1413AC030* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1413AC030(static_cast<Item_1413AC030&&>(*p));
    }
    static __forceinline void DestroyRange(Item_1413AC030* p, Item_1413AC030* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Info_1413AC030();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1413AC030* const pNew = static_cast<Item_1413AC030*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Item_1413AC030), 16));
            MoveRange(pData, pData + nSize, pNew);
            DestroyRange(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void Add(Item_1413AC030&& t)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        new (pData + nSize) Item_1413AC030(static_cast<Item_1413AC030&&>(t));
        ++nSize;
    }
};
struct Held_1413AC030
{
    const Certificate_1413AC030* p;         // 0x00

    __forceinline Held_1413AC030(const Certificate_1413AC030* pNew) : p(pNew) {}
    __forceinline ~Held_1413AC030() { if (p) CertFreeCertificateContext(p); }
};
struct Peer_1413AC030
{
    const Certificate_1413AC030* sub_00000001413ABDD0();   // 0x00000001413ABDD0
    // The first argument is never read; the original leaves whatever rcx holds.
    static bool sub_00000001413AEAB0(unsigned long long, const Certificate_1413AC030* pContext, Info_1413AC030* pInfo);   // 0x00000001413AEAB0
    Vector_1413AC030 GetChain();
};

// 0x00000001413AC030
Vector_1413AC030 Peer_1413AC030::GetChain()
{
    Vector_1413AC030 tAll;
    const Certificate_1413AC030* pContext = sub_00000001413ABDD0();
    if (!pContext)
        return static_cast<Vector_1413AC030&&>(tAll);
    void* const hStore = pContext->hStore;
    while (pContext)
    {
        const Held_1413AC030 tHeld(pContext);
        Info_1413AC030 tInfo;
        if (sub_00000001413AEAB0(0x800000000000000F, pContext, &tInfo))
            tAll.Add(static_cast<Info_1413AC030&&>(tInfo));
        unsigned long nFlags = 0;
        pContext = CertGetIssuerCertificateFromStore(hStore, pContext, nullptr, &nFlags);
    }
    return static_cast<Vector_1413AC030&&>(tAll);
}
