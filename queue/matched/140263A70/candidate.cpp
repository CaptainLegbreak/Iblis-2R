// Full primary Collisn712 cross-cell predicate, positivelycalled by exactCheckMaskWithSize2AC370 and fullFreeCoordinatesImpl source.
struct Grid{int nSubtileX,nSubtileY,nSubtileWidth,nSubtileHeight;char u10[0x10];unsigned short*pCollisionMask;};struct Room{Room**adjacent;char u8[0x30];Grid*grid;unsigned count;char u44[0x3c];int x,y,width,height;};
Room* Lookup(Room*,int,int); // 0x140255D60
// iblis: differs same actual Room identity extended with known grid38 pointer.
unsigned short CellMask(Room*,int,int,int); // 0x140263330
// iblis: differs same actual Room identity, actual fullDWORD mask retained.
// non-original separately signed-extended row and column address view, independently verified exact2AC920 currentgeometry; no added reads or storageextent assumptions.
// Modern actual mask formalDWORD from fullcurrent callers, returnsame low16 collision bits; no truncation of call inputs.
// 0x0000000140263A70
unsigned short COLLISION_CheckCollisionMaskWithAdjacentCells(Room* pRoom, int nX, int nY, int nMask)
{
    pRoom = Lookup(pRoom, nX, nY);
    if (pRoom)
    {
        Grid* pGrid = pRoom->grid;
        if (pGrid)
        {
            unsigned short* pCollisionMask = pGrid->pCollisionMask;
            if (pCollisionMask)
            {
                int nCase = 0;
                if (pGrid->nSubtileX >= nX)
                {
                    nCase = 1;
                }

                if (pGrid->nSubtileY >= nY)
                {
                    nCase += 2;
                }

                if (pGrid->nSubtileX + pGrid->nSubtileWidth <= nX + 1)
                {
                    nCase += 4;
                }

                if (pGrid->nSubtileY + pGrid->nSubtileHeight <= nY + 1)
                {
                    nCase += 8;
                }

                const int nWidth = pGrid->nSubtileWidth;
                int row=(nY-pGrid->nSubtileY)*nWidth;int column=nX-pGrid->nSubtileX;unsigned short* p=&pCollisionMask[(long long)row+column];

                int nResult;
                switch (nCase)
                {
                case 0:
                    nResult = (nMask & (*p | p[1] | *(p - 1) | p[-nWidth] | p[nWidth]));
                    break;
                case 1:
                    nResult = CellMask(pRoom, nX - 1, nY, nMask) | (nMask & (*p | p[1] | p[-nWidth] | p[nWidth]));
                    break;
                case 2:
                    nResult = CellMask(pRoom, nX, nY - 1, nMask) | (nMask & (*p | p[1] | *(p - 1) | p[nWidth]));
                    break;
                case 3:
                    nResult = CellMask(pRoom, nX - 1, nY, nMask) | CellMask(pRoom, nX, nY - 1, nMask) | (nMask & (*p | p[1] | p[nWidth]));
                    break;
                case 4:
                    nResult = CellMask(pRoom, nX + 1, nY, nMask) | (nMask & (*p | *(p - 1) | p[-nWidth] | p[nWidth]));
                    break;
                case 6:
                    nResult = CellMask(pRoom, nX + 1, nY, nMask) | CellMask(pRoom, nX, nY - 1, nMask) | (nMask & (*p | *(p - 1) | p[nWidth]));
                    break;
                case 8:
                    nResult = CellMask(pRoom, nX, nY + 1, nMask) | (nMask & (*p | p[1] | *(p - 1) | p[-nWidth]));
                    break;
                case 9:
                    nResult = CellMask(pRoom, nX - 1, nY, nMask) | CellMask(pRoom, nX, nY + 1, nMask) | (nMask & (*p | p[1] | p[-nWidth]));
                    break;
                case 12:
                    nResult = CellMask(pRoom, nX + 1, nY, nMask) | CellMask(pRoom, nX, nY + 1, nMask) | (nMask & (*p | *(p - 1) | p[-nWidth]));
                    break;
                default:
                    nResult = nMask;
                    break;
                }

                return nResult;
            }
        }
    }

    return nMask;
}

