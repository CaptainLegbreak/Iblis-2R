#include <intrin.h>
#include <new>
#include "D2R/Allocator.h"

struct Array_1401048D0
{
    char* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    union
    {
        struct
        {
            unsigned long long nCapacity : 63;  // 0x10
            unsigned long long bNotOwned : 1;
        };
        unsigned long long nCapacityWord;
    };

    Array_1401048D0() : pData(nullptr), nCount(0), nCapacityWord(0) {}
};
void sub_000000014014C620(Array_1401048D0* pArray, unsigned long long nSize);   // 0x000000014014C620

// A decoded packet: the color data, the alpha data when the movie has any, its time and whether it is a key frame.
struct Packet_140CA6DA0
{
    Array_1401048D0 tColor;                 // 0x00
    Array_1401048D0 tAlpha;                 // 0x18
    unsigned long long nTime;               // 0x30
    bool bKey;                              // 0x38

    Packet_140CA6DA0() : nTime(0) {}
};

struct RefCount_140CA7FF0
{
    virtual ~RefCount_140CA7FF0() {}
    virtual void* GetDeleter() = 0;         // 0x08
    virtual void Destroy() = 0;             // 0x10
    virtual void DeleteThis() = 0;          // 0x18
    long nUses;                    // 0x08
    long nWeaks;                   // 0x0C

    RefCount_140CA7FF0() : nUses(1), nWeaks(1) {}

    bool AddRef()
    {
        long nSeen = nUses;
        while (nSeen != 0)
        {
            const long nWas = _InterlockedCompareExchange(&nUses, nSeen + 1, nSeen);
            if (nWas == nSeen)
                return true;
            nSeen = nWas;
        }
        return false;
    }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            const long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};
struct PacketCount_140CA6DA0 : RefCount_140CA7FF0
{
    Packet_140CA6DA0 tPacket;               // 0x10

    PacketCount_140CA6DA0() {}
    void* GetDeleter() override;            // 0x0000000140087430
    void Destroy() override;                // 0x0000000140CA8360
    void DeleteThis() override;             // 0x0000000140087400
};

struct Element_140CA8170
{
    Packet_140CA6DA0* pObject;              // 0x00
    RefCount_140CA7FF0* pCount;             // 0x08

    Element_140CA8170(Packet_140CA6DA0* p, RefCount_140CA7FF0* pRep) : pObject(p), pCount(pRep)
    {
        if (pCount > nullptr)
        {
            if (!pCount->AddRef())
                pObject = nullptr;
        }
    }
};
struct Deque_140CA8170
{
    Element_140CA8170** ppMap;
    unsigned long long nMapSize, nOffset, nSize;
};
Element_140CA8170* sub_0000000140CA8170(Deque_140CA8170* pThis);   // 0x0000000140CA8170

struct Shared_140CA6DA0
{
    Packet_140CA6DA0* pObject;
    RefCount_140CA7FF0* pCount;

    Shared_140CA6DA0()
    {
        void* pMemory = GetAllocator()->Allocate(sizeof(PacketCount_140CA6DA0), 16);
        PacketCount_140CA6DA0* pNew = !pMemory ? nullptr : new (pMemory) PacketCount_140CA6DA0;
        pCount = pNew;
        pObject = &pNew->tPacket;
    }
    ~Shared_140CA6DA0()
    {
        if (pCount > nullptr)
            pCount->Release();
    }
};

struct Frame_140CA6DA0
{
    long long pos;                          // 0x00
    int len;                                // 0x08
};
// mkvparser's block, with the alpha data that BlockAdditional brings.
struct Block_140CA6DA0
{
    char unk0x00[0x1A];
    signed char m_flags;                    // 0x1A  bit 7: a key frame
    Frame_140CA6DA0* m_frames;              // 0x20
    int m_frame_count;                      // 0x28
    char unk0x2C[0x14];
    long long nAddId;                       // 0x40
    long long nAddPos;                      // 0x48
    long long nAddLen;                      // 0x50

    bool IsKey() const { return (static_cast<unsigned char>(m_flags) & 0x80) != 0; }
};

struct Owner_140CA6C30
{
    char pad0[0x18];
    Deque_140CA8170 tQueue;                 // 0x18
};
void sub_0000000140CA6C30(Owner_140CA6C30* pThis);   // 0x0000000140CA6C30

struct Reader_140CA6DA0
{
    virtual int Read(long long nPos, int nLen, void* pBuffer);
};
extern Reader_140CA6DA0 g_0000000141A452C0;   // 0x0000000141A452C0

// The original spills its second argument and never reads it.
// Reads a block's frames into the player's queue; a key frame empties the queue first. False when a frame could not be read.
// 0x0000000140CA6DA0
bool sub_0000000140CA6DA0(Owner_140CA6C30* pThis, void* pUnused_p, const Block_140CA6DA0* pBlock, unsigned long long nTime)
{
    void* pUnused = pUnused_p;
    (void)pUnused;
    if (pBlock->m_flags < 0)
        sub_0000000140CA6C30(pThis);
    for (int i = 0; i < pBlock->m_frame_count; ++i)
    {
        Shared_140CA6DA0 tPacket;
        tPacket.pObject->nTime = nTime;
        Packet_140CA6DA0* pPacket = tPacket.pObject;
        pPacket->bKey = pBlock->IsKey();
        const Frame_140CA6DA0& tFrame = pBlock->m_frames[i];
        sub_000000014014C620(&pPacket->tColor, tFrame.len);
        const long long nAddLen = pBlock->nAddLen;
        if (nAddLen > 0 && pBlock->nAddId == 1)
        {
            sub_000000014014C620(&pPacket->tAlpha, nAddLen);
            (&g_0000000141A452C0)->Read(pBlock->nAddPos, static_cast<int>(nAddLen), pPacket->tAlpha.pData);
        }
        if ((&g_0000000141A452C0)->Read(tFrame.pos, tFrame.len, pPacket->tColor.pData) != 0)
            return false;
        new (sub_0000000140CA8170(&pThis->tQueue)) Element_140CA8170(tPacket.pObject, tPacket.pCount);
    }
    return true;
}
