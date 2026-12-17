struct Grid{char pad[8];int width,height,count;char pad14[4];unsigned long long*cells;int*rowOffsets;};
void sub_0000000140301540(unsigned long long*,unsigned long long); // 0x0000000140301540
// 0x0000000140301620
void sub_0000000140301620(Grid*self,unsigned long long mask){auto top=self->cells+self->rowOffsets[0];auto bottom=self->cells+self->rowOffsets[self->height-1];for(int i=0;i<self->width;++i){sub_0000000140301540(top,mask);++top;sub_0000000140301540(bottom,mask);++bottom;}for(int row=1;row<self->height;++row){sub_0000000140301540(self->cells+self->rowOffsets[row],mask);sub_0000000140301540(self->cells+self->rowOffsets[row]+self->width-1,mask);}}
