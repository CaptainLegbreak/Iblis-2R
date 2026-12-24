struct Point{int x,y;};struct Rect{int x,y,width,height,direction;};
// 0x00000001402B0270
void sub_00000001402B0270(Point*origin,Rect*out,int direction,int width,int height){int dx=0,dy=0;switch(direction){case 0:dy=-height;break;case 1:dx=-width;dy=height/-3;break;case 2:dx=width;dy=height/-3;break;case 3:dx=-width;dy=(-height*2)/3;break;case 4:dx=width;dy=(-height*2)/3;break;default:break;}out->x=origin->x+dx;out->y=origin->y+dy;out->width=width;out->height=height;out->direction=direction;}
