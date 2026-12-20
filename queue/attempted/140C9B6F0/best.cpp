// Complete primary D2CMP/SRC/SpriteCache.cpp376..509 plus FlatPath328. This target formats only a local gameplay asset pathname; no asset loading or loader implementation is included.
// Modern four inputs are Context*,output,U64capacity,name. Matched purefont-path builder1406D6D50 independently proves formatter buffer+size_tcapacity contract; prior void* second was only opaque wrapper view.
struct Gfx{char unmodeledPrefix[8];unsigned char flags,component;int unitType,unitIndex,mode,overlay;unsigned unitToken,componentToken,armorType,modeToken,wclassToken;const char*name;int frames;void*celFile;int drawFlag;void*cel;int direction;unsigned contextFlags;};
int sub_00000001400649E0(char*,unsigned long long,const char*,...); // 0x00000001400649E0
int sub_0000000141575480(const char*,const char*); // 0x0000000141575480
extern int g_0000000141D1C5DC; // 0x0000000141D1C5DC
__forceinline int FlatPath(char*out,unsigned long long bound,const char*dir,const char*name,Gfx*context){if(g_0000000141D1C5DC){sub_00000001400649E0(out,bound,"%s\\%s.dcc",dir,name);context->contextFlags|=1;}else sub_00000001400649E0(out,bound,"%s\\%s.dc6",dir,name);return 1;}
// 0x0000000140C9B6F0
int D2CMPSpriteBuildPath(Gfx*context,char*out,unsigned long long bound,const char*name){
 // Actual modern caller joins the empty-name failure with the same final buffer-clear/return path.
 if(!*name)goto Fail;
 switch(context->unitType){
 case 3:
 if(!context->name)break;
 return FlatPath(out,bound,"data\\global\\missiles",context->name,context);
 case 4:{
 if(!context->name)break;
 const int mode=context->mode;
 if(mode==4){if(context->flags&2){sub_00000001400649E0(out,bound,"%s\\items\\%s.dc6","data\\global",name);return 1;}sub_00000001400649E0(out,bound,"%s\\items\\%s.dc6","data\\global",name);return 1;}
 if(mode==3){sub_00000001400649E0(out,bound,"%s\\items\\%s.dc6","data\\global",name);return 1;}
 break;
 }
 case 6:
 if(!(context->flags&2))break;
 if(context->overlay==0x7A){sub_00000001400649E0(out,bound,"%s\\%s.dc6","data\\global\\overlays",name);return 1;}
 return FlatPath(out,bound,"data\\global\\overlays",name,context);
 default:{
 int dcc=g_0000000141D1C5DC;
 if(dcc&&!sub_0000000141575480(name,"OYTRlitTNhth")){dcc=0;context->contextFlags&=~1;}
 const char*dir;
 switch(context->unitType){
 case 0:dir="data\\global\\CHARS";break;
 case 1:
 dir="data\\global\\monsters";
 switch(context->unitIndex){
 case 0xF3:case 0x11C:case 0x14D:case 0x220:case 0x22F:case 0x23A:case 0x2C1:case 0x2C5:if(!context->mode)dcc=0;break;
 case 0xF2:case 0xFB:case 0x16F:case 0x209:case 0x2C0:dcc=0;break;
 }break;
 case 2:if(context->unitIndex==0x156||context->unitIndex==0x233)dcc=0;dir="data\\global\\objects";break;
 default:goto Fail;
 }
 char token[4];char component[4];token[3]=0;component[3]=0;
 // Modern token fields are unsigned DWORDs; use their actual raw unsigned-byte view before copying unchanged character bytes.
 const char*unitToken=(const char*)&context->unitToken;const char*componentToken=(const char*)&context->componentToken;
 token[0]=unitToken[0]==' '?0:unitToken[0];token[1]=unitToken[1]==' '?0:unitToken[1];token[2]=unitToken[2]==' '?0:unitToken[2];
 component[0]=componentToken[0]==' '?0:componentToken[0];component[1]=componentToken[1]==' '?0:componentToken[1];component[2]=componentToken[2]==' '?0:componentToken[2];
 if(dcc){sub_00000001400649E0(out,bound,"%s\\%s\\%s\\%s.dcc",dir,token,component,name);context->contextFlags|=1;}
 else sub_00000001400649E0(out,bound,"%s\\%s\\%s\\%s.dc6",dir,token,component,name);
 return 1;
 }
 }
 Fail:*out=0;return 0;
}
