struct Position {int type;int location;unsigned short x;unsigned short y;int mode;};
// Partial storage layout: three16x16 pointer grids followed by mode/equipment lists.
struct Storage {char prefix[0x398];void* grid4[16][16];void* grid0[16][16];void* grid3[16][16];void* modes[10];void* equipment[16];void* modesHigh[2];void* special;};
// Position validity is checked by the caller's position validator.
// 0x00000001402D77D0
void** sub_00000001402D77D0(Storage* self,Position* position) {
 if(position->type==4)return &self->special;
 if(position->type==2)return &self->equipment[position->x];
 if(position->location==0)return &self->grid0[position->x][position->y];
 if(position->location==4)return &self->grid4[position->x][position->y];
 if(position->location==3)return &self->grid3[position->x][position->y];
 if(position->mode<11)return &self->modes[position->mode-1];
 return &self->modesHigh[position->mode-11];
}
