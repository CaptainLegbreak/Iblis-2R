extern "C" double cos(double);
extern "C" double sin(double);
#include <emmintrin.h>
struct Owner{char prefix[8];float angle;int value;char gap10[16];float x,y,z;int cycle;int phase;int fading;};
// 0x0000000140251E90
void sub_0000000140251E90(Owner*self,int level,int mode){if(mode==3){int target=16;switch(level){case 103:target=128;break;case 104:target=64;break;case 105:target=56;break;case 106:target=48;break;}if(self->value<target)++self->value;if(self->value>target)--self->value;if(!self->value)self->value=target;}else if(!self->fading){if(level==120||level==137)self->value=200;else{double angle=(double)self->angle/(double)self->cycle/180.0*(double)3.1415927410125732;double x=-cos(angle);double z=sin(angle);if(!((float)(self->cycle*180)>self->angle))z*=0.5;float zz=(float)z;int maximum=mode==4?170:255;float xx=(float)x;self->x=xx;self->z=zz;self->y=0;float factor=zz*128.0f+128.0f;int value=_mm_cvttsd_si32(_mm_set_sd((double)factor+0.5));if(value<=0)value=0;if(value<maximum)maximum=value;self->value=maximum;}}else{if(self->value>32)self->value-=8;if(self->value<32)self->value=32;}}
