// Reconstructed validation groups separate grid, low-mode, and high-mode positions.
struct Position {int type;int location;unsigned short x;unsigned short y;int mode;};
inline bool Grid(Position* p) {if(p->type==0 && p->mode==0 && p->x<16 && p->y<16)return true;return false;}
inline bool Low(Position* p) {if(p->type==1 && p->location==255 && (p->mode>=1 && p->mode<=10) && p->y==0 && p->x==p->mode)return true;return false;}
inline bool High(Position* p) {if(p->type==1 && p->location==255 && (p->mode>=11 && p->mode<=12) && p->y==0 && p->x==p->mode)return true;return false;}
// 0x0000000140243450
bool sub_0000000140243450(Position* p) {
 if(p->type==4) {
  if(p->location==255 && p->mode==0 && p->y==0 && p->x==0)return true;
  return false;
 }
 if(p->type==2) {
  if(p->location==255 && p->mode==0 && p->y==0 && p->x<16)return true;
  return false;
 }
 if(p->location==0)return Grid(p);
 if(p->location==3)return Grid(p);
 if(p->location==4)return Grid(p);
 if(p->mode<11)return Low(p);
 return High(p);
}
