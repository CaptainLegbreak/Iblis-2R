struct Grid{char prefix[0x18];unsigned long long*cells;int*rowOffsets;};struct Extra{char pad[0x38];unsigned long long first;char pad40[0x18];unsigned long long second;char pad60[0x18];unsigned long long third;};struct Owner{char pad[0x60];int x,y,width,height;char pad70[0x18];Extra*extra;};
inline bool Contains(Owner*o,int x,int y){return x>=o->x&&y>=o->y&&x<o->x+o->width&&y<o->y+o->height;}
// 0x00000001402FB610
void sub_00000001402FB610(Owner*owner,Grid*grid,int fill,int skipColumn,int skipRow){int startX=owner->x,startY=owner->y;auto extra=owner->extra;long long width=owner->width+(skipColumn==0),height=owner->height+(skipRow==0);if(height>0)for(long long row=0;row<height;++startY,++row){long long column=0;if(width>0){int x=startX;do{auto value=grid->cells[grid->rowOffsets[row]+column];if(value&1)++extra->first;if((value&2)||(fill&&Contains(owner,x,startY)))++extra->second;++x;
if(value&(1ull<<27))++extra->third;++column;
}while(column<width);}}}
