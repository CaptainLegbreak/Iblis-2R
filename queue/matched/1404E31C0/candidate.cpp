
struct Widget{void* virtualTable;const char* name;unsigned char reserved[72];Widget** begin;unsigned long long count;};
Widget* UI_FindDescendantByName(Widget*,const char*); // 0x0000000140667600
struct Type_1404E31C0{char unknown0[16];Type_1404E31C0* pParent;};
Type_1404E31C0* sub_000000014066C0A0(); // 0x000000014066C0A0
// iblis: differs actual caller uses the returned runtime type descriptor; verified forwarding stub discarded it.
struct TypeVtbl_1404E31C0{void* slots[11];Type_1404E31C0*(*GetType)(Widget*);};
struct Target_0000000140CB3B10{char aUnk00[0x88];char tName[1];};
void sub_00000001406770C0(Target_0000000140CB3B10*); // 0x00000001406770C0
void sub_0000000140069E00(void*,const char*,unsigned long long); // 0x0000000140069E00
struct Text_1404E31C0{const char* pData;unsigned long long nSize;};
struct Owner_1404E31C0{char unknown0[0x170];Widget* pRoot;};
// 0x00000001404E31C0
void sub_00000001404E31C0(Owner_1404E31C0* p,const Text_1404E31C0* value){if(p->pRoot){Widget* child=UI_FindDescendantByName(p->pRoot,"CommunityLinkButton");if(child){Type_1404E31C0* type=sub_000000014066C0A0();Type_1404E31C0* current=static_cast<TypeVtbl_1404E31C0*>(child->virtualTable)->GetType(child);while(current){if(current==type){sub_0000000140069E00(reinterpret_cast<char*>(child)+0x7A0,value->pData,value->nSize);sub_00000001406770C0(reinterpret_cast<Target_0000000140CB3B10*>(reinterpret_cast<char*>(child)+0x718));return;}current=current->pParent;}}}}
