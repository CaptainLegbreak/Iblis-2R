struct Segment{int x,y;char pad[20];};struct Object{char pad[0x10];int width,height;char pad18[0x20];Segment*segments;unsigned long long count;};
// non-original: explicit geometric accessors model the observed dimension boundaries.
inline int Height(Object*self,const Segment*segment,long long index){return (static_cast<unsigned long long>(index)==self->count-1?self->height:self->segments[index+1].y)-segment->y;}
inline int Width(Object*self,const Segment*segment,long long index){return (static_cast<unsigned long long>(index)==self->count-1?self->width:self->segments[index+1].x)-segment->x;}
// 0x00000001402B2560
void sub_00000001402B2560(Object*self,const Segment*segment,int required,int verticalOnly){auto& count=self->count;auto data=self->segments;auto index=segment-data;int height=Height(self,segment,index);if(height!=required){int delta=required-height;self->height+=delta;for(unsigned long long i=index+1;i<count;++i)self->segments[i].y+=delta;}if(!verticalOnly){int width=Width(self,segment,index);if(width!=required){int delta=required-width;self->width+=delta;for(unsigned long long i=index+1;i<count;++i)self->segments[i].x+=delta;}}}
