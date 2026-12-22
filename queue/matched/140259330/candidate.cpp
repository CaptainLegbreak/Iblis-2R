struct Record1402A06A0{char pad[0xc];unsigned widths[3],heights[3];int x,y,parent;};
Record1402A06A0* sub_00000001402A06A0(unsigned char,int); // 0x00000001402A06A0
struct Item{char pad[0x24];int x,y,width,height;char pad34[0x184];Item*pNext;char pad1C0[0x38];int nId;};
struct Owner{char pad[0x830];unsigned char difficulty;char pad831[0x37];Item*pFirst;};
Item* sub_0000000140258DD0(unsigned char,Owner*,int); // 0x0000000140258DD0
// iblis: differs non-original caller ABI view of the canonical opaque first slot: this caller passes its byte version, as the retail MOVZX ECX confirms.
// 0x0000000140259330
void sub_0000000140259330(unsigned char version,Owner*context,Item*level){
    [&version, context, level]() mutable -> void
    {auto record=sub_00000001402A06A0(version,level->nId);int x=0,y=0;int parent=record->parent;level->width=record->widths[context->difficulty];auto heightDifficulty=context->difficulty;level->height=record->heights[heightDifficulty];if(parent){
// non-original: canonical lookup's opaque first argument carries this caller's byte-sized version value.
auto base=sub_0000000140258DD0(version,context,parent);x=base->x;y=base->y;}level->x=record->x+x;level->y=record->y+y;}();
}
