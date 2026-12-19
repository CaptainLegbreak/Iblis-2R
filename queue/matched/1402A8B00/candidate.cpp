// PATH_Knockback_Client, full primary PathMisc.cpp569; source-anchored PathFunction slot11.
struct PathPoint_1402A8A60{unsigned short nX,nY;};
struct Path_1402A8A60{unsigned short nFracX,nX,nFracY,nY;char gap8[0x28];int n30,n34;char gap38[0x90];PathPoint_1402A8A60 tTarget;};
struct Mover_1402A8A60{PathPoint_1402A8A60 tPosition,tTarget;char gap8[0x30];Path_1402A8A60*pPath;};
void sub_00000001402D5790(Path_1402A8A60*,PathPoint_1402A8A60,PathPoint_1402A8A60*); // 0x00000001402D5790
// iblis: differs previous2-slot declaration omitted actualR8 coordinateoutput; independently MATCHED2A8A60 proves allthree actual slots. Same canonical Path/Point views as that verified caller.
// 0x00000001402A8B00
int sub_00000001402A8B00(Mover_1402A8A60*info){
 Path_1402A8A60*path=info->pPath;
 path->n30=0;
 path->tTarget=info->tTarget;
 PathPoint_1402A8A60 from;from.nX=path->nX;from.nY=path->nY;
 sub_00000001402D5790(path,from,&path->tTarget);
 return 1;
}
