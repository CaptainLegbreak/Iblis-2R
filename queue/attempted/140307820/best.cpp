// Full primary Unknown_00681490.cpp SearchRoad/CanStep/NextTurn/AllocPathNode/EstimateCost and PathUtil145 FirstDirection wrapper. Independent ownedBuildRoad958 binds four inputs.
extern "C" void* memset(void*,int,unsigned long long);
extern "C" int abs(int);
#pragma intrinsic(abs)
using U64=unsigned long long;using S64=long long;
struct Node{int cost,estimate,spent,x,y,tried;const unsigned char*turn;unsigned char direction;Node*parent,*child;};
struct Search{Node*start;Node nodes[900];int count;};
// Actual full D2DrlgVertex24 goal type from D2Drlg.h75 and owned BuildRoad24B initialization; not a shortened coordinate-prefix view.
struct Goal{int x,y;unsigned char direction;unsigned flags;Goal*next;};
struct Coord{int x,y,width,height;};
struct Grid{int x,y,width,height,flags;U64*cells;int*rows;};
struct Outdoor{unsigned flags;Grid grids[4];Coord bounds;};
struct Level{char p[0x18];Outdoor*out;};
int sub_00000001402D5270(int,int,int,int); // 0x00000001402D5270
struct Triplet{int first,second,third;};
extern const Triplet g_000000014163D990[25]={{5,4,6},{4,5,6},{4,3,5},{4,3,2},{3,4,2},{6,5,4},{5,4,6},{4,3,5},{3,4,2},{2,3,4},{6,7,5},{6,7,5},{6,7,5},{2,1,3},{2,1,3},{6,7,0},{7,0,6},{0,1,7},{1,0,2},{2,1,0},{7,0,6},{0,7,6},{0,1,7},{0,1,2},{1,0,2}}; // 0x000000014163D990
extern const unsigned char g_0000000141643920[4][4]={{0,1,2,3},{0,1,1,1},{3,2,1,2},{0,3,2,1}}; // 0x0000000141643920
// Only two independently supplied adjacent four-byte source offset arrays, no unrelated image data or base aliases.
struct Steps{signed char y[4],x[4];};
extern const Steps g_00000001417314E0={{0,1,0,-1},{1,0,-1,0}}; // 0x00000001417314E0
__forceinline int FirstDirection(int x,int y,int gx,int gy){return g_000000014163D990[sub_00000001402D5270(x,y,gx,gy)].first;}
__forceinline Node*AllocNode(Search*s){if(s->count==900)return nullptr;Node*n=&s->nodes[s->count++];memset(n,0,sizeof(Node));return n;}
__forceinline Node*NextTurn(Node*n,Node**start){if(n->tried<4){++n->turn;n->direction=(*n->turn+n->direction)&3;}++n->tried;while(n->tried==3){if(n==*start)return nullptr;n=n->parent;++n->turn;n->direction=(*n->turn+n->direction)&3;++n->tried;}return n;}
__forceinline int Inside(Coord*c,int x,int y){if(x<c->x)return 0;if(y<c->y)return 0;if(x>=c->x+c->width)return 0;return y<c->y+c->height;}
__forceinline int CanStep(Goal*g,int x,int y,Level*l,Node*n){if(x==g->x&&y==g->y)return 1;auto*out=l->out;if(!Inside(&out->bounds,x,y)||(out->grids[2].cells[S64(out->grids[2].rows[y])+x]&0x200))return 0;for(Node*p=n;p;p=p->parent){if(p->x==x&&p->y==y)return 0;}return 1;}
__forceinline int Estimate(int x,int y,int gx,int gy){int dx=abs(x-gx),dy=abs(y-gy);int min=dx<dy?dx:dy;int max=dx>dy?dx:dy;return min+2*max;}
// 0x0000000140307820
Node*sub_0000000140307820(Search*search,int maxCost,Level*level,Goal*goal){
 Node*node=search->start;int gx=goal->x,gy=goal->y;
 while(1){
 if(node->x==gx&&node->y==gy)return node;
 int x=g_00000001417314E0.x[node->direction]+node->x;
 int y=g_00000001417314E0.y[node->direction]+node->y;
 if(!CanStep(goal,x,y,level,node)){node=NextTurn(node,&search->start);if(!node)return nullptr;continue;}
 int spent=node->spent+((node->x==x||node->y==y)?2:3);
 int estimate=Estimate(x,y,gx,gy);int cost=estimate+spent;
 if(cost>maxCost){node=NextTurn(node,&search->start);if(!node)return nullptr;continue;}
 if(!node->child){node->child=AllocNode(search);if(!node->child)return nullptr;node->child->parent=node;}
 node=node->child;node->estimate=estimate;node->cost=cost;node->spent=spent;node->tried=0;
 int base=FirstDirection(x,y,gx,gy)/2;
 node->turn=g_0000000141643920[static_cast<unsigned char>(node->parent->direction-base)&3];
 node->direction=(*node->turn+base)&3;node->x=x;node->y=y;
 }
}
