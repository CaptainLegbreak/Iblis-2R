// Full primary Outdoors435 Shrine algorithm; modern ONE Level input fixes count5 inside the existing callee, wholebody auditedbeforeclaim. No caller arg omitted.
using U64=unsigned long long;struct Point{int x,y;};struct Grid{int x,y,width,height,flags;U64*cells;int*rows;};struct Seed{unsigned low,high;};struct Outdoor{unsigned flags;Grid grids[4];int width,count,gridWidth,gridHeight;};struct Level{char prefix[0x18];Outdoor*out;char gap20[0x1C4];Seed seed;};
extern const int g_00000001417303A0[4]; // 0x00000001417303A0
void sub_0000000140301540(U64*,U64); // 0x0000000140301540
// Seed has actual4-byte alignment, preserving low1E4/high1E8. Bounded positive int-max draws fit signed int indices exactly; explicit local signed view reflects modern MOVSXD.
// Equivalent low32 result boundary and low-first actual member stores, also independently matched in full Cottage305120.
inline unsigned Random(Seed*s){U64 n=s->high+0x6AC690C5ull*s->low;s->low=static_cast<unsigned>(n);s->high=static_cast<unsigned>(n>>32);return static_cast<unsigned>(n);}
// Same actual limited-RNG operation using the separate primary high-first scalar store view; no call or volatile effect lies between the stores.
inline unsigned LimitedRandom(Seed*s){U64 n=s->high+0x6AC690C5ull*s->low;s->high=static_cast<unsigned>(n>>32);s->low=static_cast<unsigned>(n);return static_cast<unsigned>(n);}
inline unsigned Limited(Seed*s,int max){if(max>0){if((max-1)&max)return LimitedRandom(s)%max;return LimitedRandom(s)&(max-1);}return 0;}
// Actual modern grid entries are64bits; validity consumes only the original low mask.
inline U64 Cell(Grid*g,int x,int y){return g->cells[static_cast<long long>(g->rows[y])+x];}
inline int Valid(Level*l,int x,int y){return !(Cell(&l->out->grids[2],x,y)&0x1B81);}
inline void Or(Grid*g,int x,int y,int mask){sub_0000000140301540(&g->cells[static_cast<long long>(g->rows[y])+x],mask);}
// 0x00000001402F4A10
void sub_00000001402F4A10(Level* pLevel)
{
    int nShrines=5;
    Point pCoord[256];

    Outdoor* out = pLevel->out;
    int nIndex = Random(&pLevel->seed) & 3;
    const int nWidth = out->gridWidth - 2;
    const int nArea = nWidth * (out->gridHeight - 2);

    if (nArea)
    {
        for (int i = 0; i < nArea; ++i)
        {
            pCoord[i].x = i % nWidth;
            pCoord[i].y = i / nWidth;
        }

        for (int i = 0; i < nArea; ++i)
        {
            const int nRand1 = static_cast<int>(Limited(&pLevel->seed, nArea));
            const int nRand2 = static_cast<int>(Limited(&pLevel->seed, nArea));

            const Point tCoord = pCoord[nRand1];
            pCoord[nRand1] = pCoord[nRand2];
            pCoord[nRand2] = tCoord;
        }

        for (int i = 0; i < nArea; ++i)
        {
            if (nShrines <= 0)
            {
                break;
            }

            const int x = pCoord[i].x + 1;
            const int y = pCoord[i].y + 1;

            if (Valid(pLevel, x, y))
            {
                Or(&out->grids[1], x, y, g_00000001417303A0[nIndex]);
                Or(&out->grids[2], x, y, 0x1000);
                nIndex = (nIndex + 1) % 4;
                --nShrines;
            }
        }
    }
}
