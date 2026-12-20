// Full primary OutPlace100 SetBlankBorderGridCells, exactBorders1533 tail proves oneLevel argument. Allfour provided offsetpairs kept unchanged.
using U64=unsigned long long;struct Point{int x,y;};struct Grid{int x,y,width,height,flags;U64*cells;int*rows;};struct Outdoor{unsigned flags;Grid grids[4];int width,count,gridWidth,gridHeight;};struct Level{char prefix[0x18];Outdoor*out;};
void sub_0000000140301540(U64*,U64); // 0x0000000140301540
inline U64 Cell(Grid*g,int x,int y){return g->cells[static_cast<long long>(g->rows[y])+x];}
inline void Or(Grid*g,int x,int y,int mask){sub_0000000140301540(&g->cells[static_cast<long long>(g->rows[y])+x],mask);}
// 0x00000001402F5690
void sub_00000001402F5690(Level* pLevel)
{
    Outdoor* pOutdoor = pLevel->out;
    const Point aOffsets[4][2] = {
        {{  0,  0 }, {  1,  1 }},
        {{  1,  0 }, { -1,  1 }},
        {{  0,  1 }, {  1, -1 }},
        {{  1,  1 }, { -1, -1 }}
    };

    for (int k = 0; k < 4; ++k)
    {
        int x = aOffsets[k][0].x;
        if (x)
        {
            x = pOutdoor->gridWidth - 1;
        }

        int y = aOffsets[k][0].y;
        if (y)
        {
            y = pOutdoor->gridHeight - 1;
        }

        int nDirX = aOffsets[k][1].x;
        int nDirY = aOffsets[k][1].y;

        int i = x;
        int j = y;
        while (!(Cell(&pOutdoor->grids[2], x, j) & 1))
        {
            while (!(Cell(&pOutdoor->grids[2], i, j) & 1))
            {
                Or(&pOutdoor->grids[2], i, j, 0x100);
                i += nDirX;
            }
            j += nDirY;
            i = x;
        }
    }
}
