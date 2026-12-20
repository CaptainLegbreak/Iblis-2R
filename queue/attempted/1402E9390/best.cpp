// Full verified real helper retained privately to expose its actually unused leading slot; mandatory helper comparison remains.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Node_1402E92F0
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    int n0C;                                // 0x0C
    Node_1402E92F0* pNext;                  // 0x10
    void* p18;                              // 0x18
    int n20;                                // 0x20
    int n24;                                // 0x24
    unsigned int bFlag : 1;                 // 0x28
    unsigned int nUnused28 : 31;
    int n2C;                                // 0x2C
};

struct Owner_1402E92F0
{
    char unk0x00[0x58];
    Node_1402E92F0* pNodes;                 // 0x58
};

struct sub_0000000140BC7BB0_Object;

void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object* pPool);   // 0x0000000140BC8000
extern sub_0000000140BC7BB0_Object g_0000000141E15610;   // 0x0000000141E15610
extern _RTL_SRWLOCK g_0000000141E156A8;   // 0x0000000141E156A8

// 0x00000001402E92F0
__declspec(noinline) static void sub_00000001402E92F0(void* pUnused, Owner_1402E92F0* pOwner, int nArg08, int nArg24, int nArg04)
{
    AcquireSRWLockExclusive(&g_0000000141E156A8);
    Node_1402E92F0* pNode = (Node_1402E92F0*)sub_0000000140BC8000(&g_0000000141E15610);
    ReleaseSRWLockExclusive(&g_0000000141E156A8);
    *pNode = {};
    pNode->n20 = 2;
    pNode->n04 = nArg04;
    pNode->n08 = nArg08;
    pNode->n00 = 0;
    pNode->pNext = nullptr;
    pNode->bFlag = 1;
    pNode->n24 = nArg24;
    pNode->pNext = pOwner->pNodes;
    pOwner->pNodes = pNode;
}
// Complete primary Preset.cpp824 AddPresetRiverObjects +Grid.cpp172, modern64bitcells.
struct Map{char gap0[0x18];int x,y,width,height;char gap28[0x30];Node_1402E92F0*nodes;};
struct Grid{int x,y,width,height,flags;int gap14;unsigned long long*cells;int*offsets;};
inline unsigned long long Cell(Grid*g,int x,int y){return g->cells[(long long)g->offsets[y]+(long long)x];}
// 0x1402E9390
void DRLGPRESET_AddPresetRiverObjects(void*unused,Map*map,int offset,Grid*grid){for(int y=0;y<map->height;++y){int x=offset>0?offset:0;int ox=(map->x+offset)*5;int oy=(map->y+y)*5;auto owner=reinterpret_cast<Owner_1402E92F0*>(map);sub_00000001402E92F0(nullptr,owner,ox-5,oy,40);sub_00000001402E92F0(nullptr,owner,ox,oy,41);sub_00000001402E92F0(nullptr,owner,ox+5,oy,41);sub_00000001402E92F0(nullptr,owner,ox+10,oy,41);sub_00000001402E92F0(nullptr,owner,ox+15,oy,42);auto cell=Cell(grid,x,y);if(((unsigned char)(cell>>20)&0x3F)==4){switch((unsigned char)(cell>>8)){case 0:case 4:case 8:case 16:case 29:case 39:y+=3;break;}}}}
