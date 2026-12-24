struct Source{void*data;int first,second;};struct Context{void*table;int first,zero;};struct Point2{int x,y;};struct Point3{int value[3];Point3(const Point2&point):value{point.x,point.y,0}{}};
extern char g_0000000141D382D0[]; // 0x0000000141D382D0
void sub_0000000140FFBA90(void*,const Source*,const Context*,void*,void*,void*,void*,const Point3*,int); // 0x0000000140FFBA90
// Inferred semantic wrapper expands two-coordinate input into observed three-word array and default table context.
// 0x0000000140FF5AA0
void sub_0000000140FF5AA0(void*self,const Source*source,void*a,void*b,void*c,void*d,const Point2*point,int mode){Point3 position(*point);Context context{g_0000000141D382D0,source->first,0};sub_0000000140FFBA90(self,source,&context,a,b,c,d,&position,mode);}
