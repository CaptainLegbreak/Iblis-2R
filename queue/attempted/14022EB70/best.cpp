#include "D2Assert.h"
struct Record_14008A210{char prefix[0x30];short setId;unsigned char setIndex;char tail[0x199];};
struct Record_1401D0020;
Record_14008A210* sub_000000014008A210(unsigned char,int); // 0x000000014008A210
Record_1401D0020* sub_00000001401D0020(unsigned char,int); // 0x00000001401D0020
struct Unit_140236970;
void* sub_0000000140236970(Unit_140236970*); // 0x0000000140236970
struct Unit_275840;
struct ItemNode_275840{char gap0[0x10];Unit_275840*next;char gap18;unsigned char page;};
struct Data_275840{int quality;char gap4[0x14];unsigned flags;char gap1c[0x18];int fileIndex;char gap38[0x68];ItemNode_275840 node;};
struct Unit_275840{int type;char gap4[0xc];Data_275840*data;char gap18[0x1a5];unsigned char version;};
struct Inventory_275840{unsigned signature;char gap4[0xc];Unit_275840*first;};
static inline Data_275840* ItemData_275840(Unit_275840*p){D2_ASSERT(p->type==4);D2_ASSERT(p->data);return p->data;}
static inline ItemNode_275840* Node_275840(Unit_275840*p){if(p->type==4 && p->data)return &p->data->node;return nullptr;}
static inline Unit_275840* Next_275840(Unit_275840*p){auto n=Node_275840(p);return n?n->next:nullptr;}
// Actual ITEMS_GetSetItemsMask from D2MOO Items.cpp4604 onward; retail obtains the inventory through the verified shared-reference helper.
// 0x000000014022EB70
unsigned sub_000000014022EB70(Unit_140236970*player,Unit_275840*item,int include){
 if(!player || !item || item->type!=4 || !item->data || item->data->quality!=5)return 0;
 auto inventory=static_cast<Inventory_275840*>(sub_0000000140236970(player));if(!inventory)return 0;
 auto record=sub_000000014008A210(item->version,ItemData_275840(item)->fileIndex);if(!record || !sub_00000001401D0020(item->version,record->setId))return 0;
 unsigned mask=0;Unit_275840*p=inventory->signature==0x1020304?inventory->first:nullptr;
 for(;p;p=Next_275840(p)){
 auto node=Node_275840(p);
 if(node && node->page==3 && (include || p!=item)){
 auto data=p->data;if(data && data->quality==5 && !(data->flags&0x4000) && !(data->flags&0x100)){
 auto found=sub_000000014008A210(p->version,data->fileIndex);if(found && found->setId==record->setId)mask|=1u<<found->setIndex;
 }}
 }return mask;
}
