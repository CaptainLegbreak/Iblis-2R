// Full primary OutSiege187 BarricadeEntrancesAndExits and literal SpawnAtLvlLink176. Newly exact1431 parent establishes actual dataset and Level pair.
using U64=unsigned long long;struct Grid{int x,y,width,height,flags;U64*cells;int*rows;};struct Outdoor{unsigned flags;Grid grids[4];int width,count,gridWidth,gridHeight;};struct Level{char prefix[0x18];Outdoor*out;char gap20[0x1D8];int id;};
void sub_00000001402F3BA0(unsigned char,Level*,int,int,int,int,bool); // 0x00000001402F3BA0
// iblis: differs Full primary Outdoors151 and complete actual callers prove seven slots (dataset,Level,x,y,preset,picked,bool). Older three-input callback declarations are address-only weak views; all actual inputs retained.
inline U64 Cell(Grid*g,int x,int y){return g->cells[static_cast<long long>(g->rows[y])+x];}
__forceinline int SpawnLink(unsigned char v,Outdoor*info,int x,int y,Level*l,int preset){if(Cell(&info->grids[2],x,y)&0x400){sub_00000001402F3BA0(v,l,x,y,preset,l->id==110?1:-1,false);return 1;}return 0;}
// 0x00000001403036A0
void sub_00000001403036A0(unsigned char version,Level* pLevel)
{
    Outdoor* pInfo = pLevel->out;

    for (int x = 0; x < pInfo->gridWidth; ++x)
    {
        if (SpawnLink(version,pInfo,x,0,pLevel,0x38D))
        {
            break;
        }
    }

    int nBottom = pInfo->gridHeight - 2;
    for (int x = 0; x < pInfo->gridWidth; ++x)
    {
        if (SpawnLink(version,pInfo,x,nBottom,pLevel,0x38C))
        {
            break;
        }
    }

    for (int y = 0; y < pInfo->gridHeight; ++y)
    {
        if (SpawnLink(version,pInfo,0,y,pLevel,0x38E))
        {
            break;
        }
    }

    int nRight = pInfo->gridWidth - 2;
    for (int y = 0; y < pInfo->gridHeight; ++y)
    {
        if (SpawnLink(version,pInfo,nRight,y,pLevel,0x38B))
        {
            break;
        }
    }
}
