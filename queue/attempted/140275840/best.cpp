#include "D2Assert.h"
struct Record_14009A8A0{char prefix[0x30];short setId;unsigned char setIndex;char tail[0x199];};
struct Record_140213090;
Record_14009A8A0* sub_000000014009A8A0(unsigned char,int); // 0x000000014009A8A0
Record_140213090* sub_0000000140213090(unsigned char,int); // 0x0000000140213090
struct Unit_14027D6D0;
void* sub_000000014027D6D0(Unit_14027D6D0*); // 0x000000014027D6D0
struct Unit_275840;
struct ItemNode_275840{char gap0[0x10];Unit_275840*next;char gap18;unsigned char page;};
struct Data_275840{int quality;char gap4[0x14];unsigned flags;char gap1c[0x18];int fileIndex;char gap38[0x68];ItemNode_275840 node;};
struct Unit_275840{int type;char gap4[0xc];Data_275840*data;char gap18[0x1a5];unsigned char version;};
struct Inventory_275840{unsigned signature;char gap4[0xc];Unit_275840*first;};
static inline Data_275840* ItemData_275840(Unit_275840*p){D2_ASSERT(p->type==4);D2_ASSERT(p->data);return p->data;}
static inline ItemNode_275840* Node_275840(Unit_275840*p){if(p->type==4 && p->data)return &p->data->node;return nullptr;}
static inline Unit_275840* Next_275840(Unit_275840*p){auto n=Node_275840(p);return n?n->next:nullptr;}
// Actual ITEMS_GetSetItemsMask from D2MOO Items.cpp4604 onward; retail obtains the inventory through the verified shared-reference helper.
// 0x0000000140275840
unsigned sub_0000000140275840(Unit_14027D6D0*player,Unit_275840*item,int include){
 if(!player || !item || item->type!=4 || !item->data || item->data->quality!=5)return 0;
 auto inventory=static_cast<Inventory_275840*>(sub_000000014027D6D0(player));if(!inventory)return 0;
 auto record=sub_000000014009A8A0(item->version,ItemData_275840(item)->fileIndex);if(!record || !sub_0000000140213090(item->version,record->setId))return 0;
 unsigned mask=0;Unit_275840*p=inventory->signature==0x1020304?inventory->first:nullptr;
 for(;p;p=Next_275840(p)){
 auto node=Node_275840(p);
 if(node && node->page==3 && (include || p!=item)){
 auto data=p->data;if(data && data->quality==5 && !(data->flags&0x4000) && !(data->flags&0x100)){
 auto found=sub_000000014009A8A0(p->version,data->fileIndex);if(found && found->setId==record->setId)mask|=1u<<found->setIndex;
 }}
 }return mask;
}
