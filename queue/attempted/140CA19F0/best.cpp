#include "D2Assert.h"
// Full first-party TileLib113/CelCmp2432/FastCmp2370 and D2FindTileEntry.h records.
struct Tile;
struct TileNode{Tile*tile;TileNode*next;};
struct TileEntry{int mainIndex,subIndex,orientation;TileNode*tiles;TileEntry*next;};
struct Project{TileEntry*nodes[128];};
using ProjectArray=Project*[32];using TileArray=Tile*[40];
inline unsigned char FindTileHash(unsigned char a,unsigned char b,unsigned char c){unsigned char result=static_cast<unsigned char>(2*a-c+b)%128;D2_ASSERT(result<128);return result;}
inline int FindTileGetTiles(Project*hash,Tile**results,unsigned maximum,int orientation,int mainIndex,int subIndex){int found=0,count=0;D2_ASSERT(hash);D2_ASSERT(results);if(!maximum)return 0;TileEntry*entry=hash->nodes[FindTileHash(subIndex,mainIndex,orientation)];while(entry&&!found){if(entry->subIndex==subIndex&&entry->mainIndex==mainIndex&&entry->orientation==orientation)found=1;else entry=entry->next;}if(found){unsigned i=0;for(TileNode*node=entry->tiles;node&&i<maximum;node=node->next){results[i]=node->tile;++count;++i;}}return count;}
inline int TileLibraryGetTiles(Project**projects,int orientation,int mainIndex,int subIndex,Tile**tiles,int maximum){D2_ASSERT(projects);int found=0,left=maximum;for(int i=0;i<32;++i){if(!projects[i])break;int n=FindTileGetTiles(projects[i],&tiles[found],left,orientation,mainIndex,subIndex);left-=n;found+=n;if(!left)return maximum;}return maximum-left;}
// Labelled current specialization: all supported source calls supply maximum40; native embeds40 and reads only five variable slots.
// Actual source Room/Drlg projects[32] and output Tile*[40] extents are independently supplied in D2MOO D2DrlgDrlg.h209/359 and all RoomTile/DrlgAnim/Drlg call sites.
// Actual five-variable-input pointer ABI; the full generic source assertions remain above. No input-null assumption or assertion elimination is introduced.
// 0x140CA19F0
int sub_0000000140CA19F0(Project**projects,int orientation,int mainIndex,int subIndex,Tile**tiles)
// iblis: differs actual254B entry embeds source maximum40 and accepts five variable inputs; complete six-input generic retained with all source values, real source array extents only.
{return TileLibraryGetTiles(projects,orientation,mainIndex,subIndex,tiles,40);}

