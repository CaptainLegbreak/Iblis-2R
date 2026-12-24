#include "D2Assert.h"
extern "C" int abs(int);
#pragma intrinsic(abs)
extern "C" void* memset(void*,int,unsigned long long);
struct Room;struct Coord{int nX,nY;};struct Field{int nX,nY;};
Room* Lookup(Room*,int,int); // 0x140255D60
// iblis: differs same actual Room pointer identity, no helper body model.
unsigned short CheckSize(Room*,int,int,int,int); // 0x140264600
// iblis: differs canonical Room alias, actual DWORD mask retained.
unsigned short CellMask(Room*,int,int,int); // 0x140263330
unsigned short CrossMask(Room*,int,int,int); // 0x140263A70
struct Rect{int left,top,right,bottom;Rect(){}};
// non-original explicit real16B bounding-box value lifetime, actual four fields initialized beforeuse.
unsigned short RectMask(Room*,Rect*,int); // 0x140263540
// iblis: differs same actual Room/Rect views as verified recursive collision predicate.
int FieldBlocked(Field*,Room*,int,int,int); // 0x1402A4D30
// iblis: differs actual source-known Field origin8B and Room aliases, complete five-slot API.
struct Allocator;struct AllocatorVTable{void(*slot0)();void*(*allocate)(Allocator*,unsigned long long,unsigned long long);void(*slot2)();void(*slot3)();void(*free)(Allocator*,void*);};struct Allocator{AllocatorVTable*vtable;};
Allocator* GetAllocator(); // 0x140B3AC60
// iblis: differs non-original explicit Win64 vtable ABI view of established allocator; real allocation slot1 and free slot4 retained, no body/clobber model.
inline Field* AllocateField(){auto a=GetAllocator();auto allocate=a->vtable->allocate;auto f=(Field*)allocate(a,sizeof(Field),16);D2_ASSERT(f);memset(f,0,sizeof(Field));return f;}
inline void SetField(Field*f,int x,int y){D2_ASSERT(f);f->nX=x;f->nY=y;}
inline void FreeField(Field*f){D2_ASSERT(f);auto a=GetAllocator();a->vtable->free(a,f);}
// Complete matched CheckMaskWithSize body, retail loop inlining boundary. Initial test stays at real opaque entry as current callerdoes.
__forceinline unsigned short CheckSizeInline(Room*r,int x,int y,int size,int mask){switch(size){case 0:case 1:return CellMask(r,x,y,mask);case 2:return CrossMask(r,x,y,mask);case 3:{Rect box;box.left=x-1;box.right=x+1;box.top=y-1;box.bottom=y+1;return RectMask(r,&box,mask);}}return 0xffff;}
// Non-original standard abs intrinsic representation of the same primary signed-coordinate Manhattan distance.
// Non-original bit-preserving signed DWORD mask views agree with actual opaque CheckSize/FieldBlocked int definitions; same32bits/allnine inputs.
// Full primary Collisn1188; allnine real inputs and both search rings retained.
// 0x0000000140265040
Room* COLLISION_GetFreeCoordinatesImpl(Room* pRoom, Coord* ptSpawnPoint, Coord* pFieldCoord, int nUnitSize, int nMask, int nFieldMask, int bAllowNeighborRooms, int nMaxDistance, int nPosIncrementValue)
{
    D2_ASSERT(ptSpawnPoint);

    const Coord tSpawn = *ptSpawnPoint;
    Field* pField = 0;

    if (pFieldCoord)
    {
        pField = AllocateField();
        D2_ASSERT(pField);

        SetField(pField, pFieldCoord->nX, pFieldCoord->nY);
    }

    pRoom = Lookup(pRoom, ptSpawnPoint->nX, ptSpawnPoint->nY);

    if (pRoom && !CheckSize(pRoom, ptSpawnPoint->nX, ptSpawnPoint->nY, nUnitSize, nMask))
    {
        if (!pFieldCoord || !FieldBlocked(pField, pRoom, ptSpawnPoint->nX, ptSpawnPoint->nY, nFieldMask))
        {
            if (pField)
            {
                FreeField(pField);
            }

            return pRoom;
        }
    }

    int nBestDistance = -1;
    for (int nRing = 1; nRing < nMaxDistance; nRing += nPosIncrementValue)
    {
        nBestDistance = -1;

        for (int nY = tSpawn.nY - nRing; nY <= tSpawn.nY + nRing; nY += nPosIncrementValue)
        {
            for (int nX = tSpawn.nX - nRing; nX <= tSpawn.nX + nRing; nX += 2 * nRing)
            {
                Room* pTemp = Lookup(pRoom, nX, nY);
                if (pTemp)
                {
                    pRoom = pTemp;

                    if (!CheckSizeInline(pTemp, nX, nY, nUnitSize, nMask) && (!pFieldCoord || !FieldBlocked(pField, pTemp, nX, nY, nFieldMask)))
                    {
                        const int nAbsX = abs(nX - tSpawn.nX);
                        int nDY = abs(nY-tSpawn.nY);
                        const int nDistance = nAbsX + nDY;
                        if (nBestDistance == -1 || nDistance < nBestDistance)
                        {
                            ptSpawnPoint->nX = nX;
                            ptSpawnPoint->nY = nY;
                            nBestDistance = nDistance;
                        }
                    }
                }
            }
        }

        for (int nX = tSpawn.nX - nRing + 1; nX <= tSpawn.nX + nRing - 1; nX += nPosIncrementValue)
        {
            for (int nY = tSpawn.nY - nRing; nY <= tSpawn.nY + nRing; nY += 2 * nRing)
            {
                Room* pTemp = Lookup(pRoom, nX, nY);
                if (pTemp)
                {
                    pRoom = pTemp;

                    if (!CheckSizeInline(pTemp, nX, nY, nUnitSize, nMask) && (!pFieldCoord || !FieldBlocked(pField, pTemp, nX, nY, nFieldMask)))
                    {
                        int nDX = abs(nX-tSpawn.nX);
                        const int nDistance = nDX + abs(nY - tSpawn.nY);
                        if (nBestDistance == -1 || nDistance < nBestDistance)
                        {
                            ptSpawnPoint->nX = nX;
                            ptSpawnPoint->nY = nY;
                            nBestDistance = nDistance;
                        }
                    }
                }
            }
        }

        if (nBestDistance != -1)
        {
            break;
        }
    }

    if (pField)
    {
        FreeField(pField);
    }

    if (nBestDistance != -1)
    {
        return Lookup(pRoom, ptSpawnPoint->nX, ptSpawnPoint->nY);
    }

    if (bAllowNeighborRooms)
    {
        return Lookup(pRoom, ptSpawnPoint->nX, ptSpawnPoint->nY);
    }

    return 0;
}

