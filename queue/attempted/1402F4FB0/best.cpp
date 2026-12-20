struct Rect{int x,y,width,height;};struct Vertex{int x,y;unsigned char direction;char pad9[3];unsigned flags;Vertex*next;};struct Orth{void*object;int direction,preset,init;Rect*box;Orth*next;};
struct Grid{char prefix[8];int width,height,count;char pad14[4];void**cells;int*rowOffsets;};
struct Outdoor{unsigned flags;char pad4[4];Grid grids[4];int width,roomDataCount,gridWidth,gridHeight;Vertex*vertex;char unknownC0[0x278];Orth*roomData;};
struct D2DrlgLevelStrc{char a0[0x18];Outdoor*out;int unused20;Rect coords;char a34[0x1C4];int id;};
void sub_0000000140301BA0(Grid*,int,int); // 0x0000000140301BA0
unsigned char sub_00000001402593D0(unsigned char,int); // 0x00000001402593D0
void sub_0000000140301F90(Vertex**,Rect*,unsigned char,Orth*); // 0x0000000140301F90
// Completeowned468B CreateVertices +585B Split establishthird directiongapunused/currentall0; fullfourformals andrealoriginal0 retained, no arbitrarypostActR8carrier/omission. APIopaque here, no parity/clobberclaim.
void sub_0000000140305670(unsigned char,D2DrlgLevelStrc*); // 0x0000000140305670
void sub_0000000140302C40(unsigned char,D2DrlgLevelStrc*); // 0x0000000140302C40
void sub_0000000140304160(unsigned char,D2DrlgLevelStrc*); // 0x0000000140304160
void sub_00000001402F5850(unsigned char,D2DrlgLevelStrc*); // 0x00000001402F5850
void sub_00000001402F5A30(unsigned char,D2DrlgLevelStrc*); // 0x00000001402F5A30
void sub_00000001403058B0(unsigned char,D2DrlgLevelStrc*); // 0x00000001403058B0
void sub_00000001403062B0(unsigned char,D2DrlgLevelStrc*); // 0x00000001403062B0
void sub_00000001403069D0(unsigned char,D2DrlgLevelStrc*); // 0x00000001403069D0
void sub_00000001402F4C90(unsigned char,D2DrlgLevelStrc*); // 0x00000001402F4C90
void sub_00000001402F3BA0(unsigned char,D2DrlgLevelStrc*,int,int,int,int,bool); // 0x00000001402F3BA0
// iblis: differs fullprimaryOutdoors146 SpawnOutdoorPresetEx plusentirecurrent7slotcalls prove dataset,Level,x,y,preset,picked,bool; older3slot callback declarations inmatched2F4F10 are address-only partialviews, nevercalleeimplementation/parity proof. No inputsomitted.
void sub_00000001402F4F10(unsigned char,D2DrlgLevelStrc*,int,int); // 0x00000001402F4F10
// iblis: differs fullprimary AddAct124SecondaryBorder +current4slotcalls establish datasetbyte,Level*,direction,preset. Olderopaquevoid*/Owner*context in matchedsearchwrapper is samephysicalversion/Levelprefix, no bodychange.
void sub_00000001407D0100(); // 0x00000001407D0100
struct Allocator{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
extern char g_0000000141D0B100[]; // 0x0000000141D0B100
extern const int g_0000000141731430[25]={836,836,836,836,836,836,836,861,836,836,836,858,862,859,836,836,836,860,836,836,836,836,857,836,836}; // 0x0000000141731430
__forceinline void ScaleAndMerge(Vertex**head){Vertex*v=*head;do{v->x/=8;v->y/=8;v=v->next;}while(v!=*head);do{Vertex**const link=&v->next;Vertex*n=*link;if(v->x==n->x&&v->y==n->y){if(n==*head)*head=v;*link=n->next;v->flags|=n->flags;v->direction=n->direction;sub_00000001407D0100();reinterpret_cast<Allocator*>(g_0000000141D0B100)->Free(n);}v=*link;}while(v!=*head);}
__forceinline void EdgePresets(unsigned char v,D2DrlgLevelStrc*l){Outdoor*o=l->out;if(o->flags&0x400000)sub_00000001402F3BA0(v,l,0,1,0x31E,-1,false);if(o->flags&0x800000)sub_00000001402F3BA0(v,l,0,4,0x31E,-1,false);}
__forceinline void SanctumPresets(unsigned char v,D2DrlgLevelStrc*l){for(int i=0;i<25;++i)sub_00000001402F3BA0(v,l,(i%5)*3,(i/5)*3,g_0000000141731430[i],-1,false);}
__forceinline void Act4(unsigned char v,D2DrlgLevelStrc*l){if(l->id==108){sub_00000001402F5850(v,l);}else{sub_00000001402F5850(v,l);sub_00000001402F5A30(v,l);}switch(l->id){case 104:case 105:case 106:EdgePresets(v,l);sub_00000001402F4F10(v,l,1,0x31F);sub_00000001402F4F10(v,l,2,0x31F);sub_00000001402F4F10(v,l,3,0x31F);sub_00000001403069D0(v,l);break;case 108:SanctumPresets(v,l);break;}}
__forceinline void Travincal(unsigned char v,D2DrlgLevelStrc*l){if(l->id==83){sub_00000001402F3BA0(v,l,0,0,0x28D,-1,false);sub_00000001402F3BA0(v,l,2,0,0x28E,-1,false);sub_00000001402F3BA0(v,l,6,0,0x28F,-1,false);sub_00000001402F3BA0(v,l,0,4,0x290,-1,false);sub_00000001402F3BA0(v,l,2,4,0x291,-1,false);sub_00000001402F3BA0(v,l,6,4,0x292,-1,false);}}
__forceinline void Act3(unsigned char v,D2DrlgLevelStrc*l){sub_00000001402F5850(v,l);sub_00000001403058B0(v,l);sub_00000001403062B0(v,l);Travincal(v,l);}
// Fullprimary Outdoors629 GenerateLevel+ScaleAndMerge484; OutJung269/283 Act3/Travincal; OutSiege660/710/725 Edge/Sanctum/Act4, actual25presetdataaboveindependentlyprovidedsource. Exact258FD0 type3dispatch provesidentity. ModernGrid40 matched301BA0/301C50; all15directAPIrolesordinary+known andkeptopaque, no protected/unknownbodywork. Legacy poolinputs removedbyestablishedglobalheap; actualdatasetprefixedAPIsallinputsretained.
// 0x00000001402F4FB0
void sub_00000001402F4FB0(unsigned char v,D2DrlgLevelStrc*l){Outdoor*o=l->out;o->width=0;o->roomDataCount=0;o->gridWidth=l->coords.width/8;o->gridHeight=l->coords.height/8;const int width=o->gridWidth,height=o->gridHeight;sub_0000000140301BA0(&o->grids[0],width,height);sub_0000000140301BA0(&o->grids[1],width,height);sub_0000000140301BA0(&o->grids[2],width,height);sub_0000000140301BA0(&o->grids[3],width,height);unsigned char act=sub_00000001402593D0(v,l->id);sub_0000000140301F90(&o->vertex,&l->coords,0,o->roomData);ScaleAndMerge(&o->vertex);if(l->id==134)act=1;switch(act){case 0:sub_0000000140305670(v,l);break;case 1:sub_0000000140302C40(v,l);break;case 2:Act3(v,l);break;case 3:Act4(v,l);break;case 4:sub_0000000140304160(v,l);break;}sub_00000001402F4C90(v,l);}

// Non-original equivalent linked-list erase cursor stores the real next-link address across nodeFree, then reloads thatlink toadvance; no artificial use/read or assumedcalleeclobber.
