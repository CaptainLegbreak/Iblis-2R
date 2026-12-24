struct D2InventoryGridStrc{char p0[0x10];unsigned char width,height;char p12[6];void** cells;};
int sub_000000014023DA60(D2InventoryGridStrc*,int,int,unsigned char,unsigned char); // 0x000000014023DA60
unsigned char sub_000000014023EF20(D2InventoryGridStrc*,int,int,unsigned char,unsigned char); // 0x000000014023EF20
// Non-original live inventory-grid prefix; dimensions/best score are observed bytes, loop coordinates signed32.
// 0x000000014023F280
int sub_000000014023F280(D2InventoryGridStrc* grid,int* outX,int* outY,unsigned char width,unsigned char height){unsigned char best=0;for(int y=0;y<grid->height;++y){for(int x=0;x<grid->width;++x){if(!grid->cells[y*grid->width+x] && x+width<=grid->width && y+height<=grid->height && sub_000000014023DA60(grid,x,y,width,height)){auto score=sub_000000014023EF20(grid,x,y,width,height);if(score>best){*outX=x;best=score;*outY=y;if(score==255)return 1;}}}}return best!=0;}

