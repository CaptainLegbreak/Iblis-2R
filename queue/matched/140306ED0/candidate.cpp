struct Point {int x,y;};
struct Origin {char pad[0x24];int x,y;};
struct Input {int x,y;unsigned char direction;};
// 0x0000000140306ED0
void sub_0000000140306ED0(Origin* self,Input* input,Point* output){output->x=input->x-self->x;output->y=input->y-self->y;switch(input->direction){case 0:output->x=(output->x/8)*8+11;break;case 1:output->y=(output->y/8)*8+11;break;case 2:output->x=(output->x/8)*8-5;break;case 3:output->y=(output->y/8)*8-5;break;}output->x+=self->x;output->y+=self->y;}
