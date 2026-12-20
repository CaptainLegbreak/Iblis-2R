// Full primary OutWild350 InitAct1OutdoorLevel, Unknown00681000.cpp218 DirtPaths, Grid312 vertex flags.
using U64=unsigned long long;
struct Grid{int x,y,width,height,flags;U64*cells;int*rows;};struct Vertex{int x,y;unsigned char direction;unsigned flags;Vertex*next;};
// Real full Outdoor fields: four Grid40, coordinate group,6 roads and24 embedded Vertex24. Natural layout gives nVertices330.
struct Outdoor{unsigned flags;Grid grids[4];int width,roomDataCount,gridWidth,gridHeight;Vertex*vertex;Vertex*roads[6];Vertex vertices[24];int nVertices;void*roomData;};
struct Level{char prefix[0x18];Outdoor*out;char gap20[0x1D8];int id;};
void sub_0000000140304AC0(Level*); // 0x0000000140304AC0
void sub_00000001402F5850(unsigned char,Level*); // 0x00000001402F5850
void sub_00000001402F5A30(unsigned char,Level*); // 0x00000001402F5A30
void sub_00000001402F4F10(unsigned char,Level*,int,int); // 0x00000001402F4F10
// iblis: differs Source-proven outdoor secondary-border API. Modern dataset and Level* prefix, direction and preset all retained; older opaque wrapper names differ.
void sub_0000000140304CC0(unsigned char,Level*); // 0x0000000140304CC0
void sub_0000000140304F10(unsigned char,Level*); // 0x0000000140304F10
void sub_00000001402F4700(unsigned char,Level*); // 0x00000001402F4700
void sub_00000001402F4A10(Level*); // 0x00000001402F4A10
// Actual complete630B known Shrine body initializes EBP=5 before all loops; incoming RDX never consumed. Modern one-Level specialization retains classic count5 inside callee. Opaque, not reconstructed or compiled.
void sub_00000001403051E0(unsigned char,Level*); // 0x00000001403051E0
void sub_0000000140306F80(Level*); // 0x0000000140306F80
void sub_00000001403072B0(Level*); // 0x00000001403072B0
int sub_0000000140307B20(Level*,int); // 0x0000000140307B20
void sub_0000000140307600(Level*,int); // 0x0000000140307600
void sub_0000000140301540(U64*,U64); // 0x0000000140301540
inline int Inside(Grid*g,int x,int y){return x>=0&&x<g->width&&y>=0&&y<g->height;}
inline void VertexFlags(Grid*g,Vertex*v,int flag){Vertex*current=v;if(v){do{const int x=current->x;const int y=current->y;current=current->next;if(Inside(g,x,y))sub_0000000140301540(&g->cells[static_cast<long long>(g->rows[y])+x],flag);}while(current);}}
inline void DirtPaths(Level*l){Outdoor*out=l->out;sub_0000000140306F80(l);sub_00000001403072B0(l);for(int path=0;path<out->nVertices;++path)if(sub_0000000140307B20(l,path)){VertexFlags(&out->grids[2],out->roads[path],0x80);sub_0000000140307600(l,path);}}
// 0x0000000140305670
void sub_0000000140305670(unsigned char version,Level*l){
 if(l->id!=2&&l->id!=3&&l->id!=17)sub_0000000140304AC0(l);
 sub_00000001402F5850(version,l);sub_00000001402F5A30(version,l);
 if(l->id>=2&&l->id<=7){sub_00000001402F4F10(version,l,0,4);sub_0000000140304CC0(version,l);sub_00000001402F4F10(version,l,1,4);sub_00000001402F4F10(version,l,2,4);sub_0000000140304F10(version,l);sub_00000001402F4F10(version,l,3,4);DirtPaths(l);}
 if(l->id==39){sub_00000001402F4F10(version,l,0,4);sub_00000001402F4F10(version,l,1,4);sub_00000001402F4F10(version,l,2,4);sub_00000001402F4F10(version,l,3,4);}
 if(l->id>=3&&l->id<=6)sub_00000001402F4700(version,l);
 if(l->id>=2&&l->id<=7)sub_00000001402F4A10(l);
 sub_00000001403051E0(version,l);
}
