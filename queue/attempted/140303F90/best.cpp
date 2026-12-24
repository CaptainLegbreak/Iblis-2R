// Client packet 0x35, repair: works out where the item sits (inventory, body location, or all items) and has the
// townsperson repair it.
#include "D2Assert.h"




template<class T> struct ArgClass_E { T n; __forceinline ArgClass_E(const ArgClass_E& o) : n(o.n) {} };
template<class T> __forceinline T ArgCopy_E(const T& r) { return ArgClass_E<T>((const ArgClass_E<T>&)r).n; }
template<class T> __forceinline T ArgValue_E(T v) { return v; }
template<class T> struct Par_E { T n; __forceinline Par_E(T x) : n(x) {} };
template<class T> __forceinline T SampleA_E(const T& r) { const T n = r; _ReadWriteBarrier(); return n; }
template<class T> __forceinline T SampleB_E(const T& r) { _ReadWriteBarrier(); return r; }extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
struct D2GameStrc;
struct D2UnitStrc;
#pragma pack(push, 1)
struct D2GSPacketClt35
{
    unsigned char nHeader;                  // 0x00
    unsigned char nMode;                    // 0x01
    unsigned char nX;                       // 0x02
    unsigned char nY;                       // 0x03
    int nNpcGUID;                           // 0x04
    unsigned int nCost;                     // 0x08
    int nItemGUID;                          // 0x0C
};
#pragma pack(pop)
struct D2RepairTargetStrc
{
    int nMode;                              // 0x00
    int nBodyLoc;                           // 0x04
    unsigned short nX;                      // 0x08
    unsigned short nY;                      // 0x0A
    int nIndex;                             // 0x0C

    D2RepairTargetStrc() : nMode(4), nBodyLoc(0xFF), nX(0), nY(0), nIndex(0) {}
 long long aPad_E[1]; };

D2UnitStrc* sub_0000000140377F60(D2UnitStrc* pUnit, int nUnitId);   // 0x0000000140377F60
int D2GAME_NPC_Repair(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pNpc, int nItemGUID, void* pContext, unsigned int nCost);   // 0x0000000140375900

// 0x0000000140303F90
int D2GAME_PACKETCALLBACK_Rcv0x35_RepairItem(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned char* pPacket, int nPacketSize)
{ D2GameStrc*& l_pGame = pGame;
    { auto t_2191 = nPacketSize == sizeof(D2GSPacketClt35); D2_ASSERT(ArgCopy_E(t_2191)); }
    const D2GSPacketClt35 tPacket = *reinterpret_cast<D2GSPacketClt35*>(pPacket);

    D2RepairTargetStrc tTarget;

    if (tPacket.nItemGUID != -1)
    {
        if (tPacket.nMode == 0)
        {
            tTarget.nMode = 0;
            tTarget.nBodyLoc = 0;
            tTarget.nX = tPacket.nX;
            tTarget.nY = tPacket.nY;
            for (int nTwice = 0; nTwice < 2; ++nTwice) {}
            tTarget.nIndex = 0;
        }
        else if (tPacket.nMode == 1 && tPacket.nY == 0)
        {
            for (int nTwice = 0; nTwice < 2; ++nTwice) {}

            tTarget.nX = (tPacket.nX < 11 ? tPacket.nX : 0);
            tTarget.nMode = 1;
            tTarget.nIndex = (tPacket.nX < 11 ? tPacket.nX : 0);
        }
        else
        {
            for (int nTwice = 0; nTwice < 2; ++nTwice) {}
            for (int nNone = 0; nNone < 0; ++nNone) {}
            return 1;
        }
    }
    else if (tPacket.nMode != 4 || tPacket.nX || tPacket.nY)
    {
        return 1;
    }


    { auto r_ = D2GAME_NPC_Repair(ArgCopy_E(l_pGame), pPlayer, (sub_0000000140377F60(pPlayer, tPacket.nNpcGUID)), tPacket.nItemGUID, &tTarget, tPacket.nCost); return r_; }
}
