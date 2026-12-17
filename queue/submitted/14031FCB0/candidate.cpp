#include <intrin.h>
// Labelled non-original zero-code boundaries retain the observed paired dimension loads and per-column position snapshot.
struct Unit{int type;unsigned id;char pad[0x1bd-8];unsigned char version;};
struct Record_14025BCE0{char pad[0x11e];unsigned char width,height;};
Record_14025BCE0* sub_000000014025BCE0(unsigned char,unsigned); // 0x000000014025BCE0
struct Position{char pad[8];unsigned short x,y;};
struct Size{unsigned char width,height;};
inline void Dimensions(Record_14025BCE0*r,unsigned char&width,unsigned char&height){width=r->width;height=r->height;}
// 0x000000014031FCB0
bool sub_000000014031FCB0(void*,Unit*item,Position*position,Size*size,unsigned char*cells){if(!item||item->type!=4)return false;auto record=sub_000000014025BCE0(item->version,item->id);if(!record)return false;unsigned char height,width;Dimensions(record,width,height);_ReadWriteBarrier();if(!width||!height)return false;if(position->x>=size->width||position->y>=size->height)return false;int x=position->x;if(int(size->width)-x<width||int(size->height)-position->y<height)return false;if(width)for(unsigned i=0;i<width;++i,++x){_ReadWriteBarrier();if(height)for(unsigned j=0;j<height;++j)if(cells[static_cast<unsigned long long>(static_cast<unsigned>(x))*16+static_cast<unsigned>(position->y+j)])return false;}return true;}
