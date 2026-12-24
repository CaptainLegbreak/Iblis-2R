
struct Widget{void* virtualTable;const char* name;unsigned char reserved[72];Widget** begin;unsigned long long count;};
Widget* UI_FindDescendantByName(Widget*,const char*); // 0x00000001405F7CC0
struct Type_1404969E0{char unknown0[16];Type_1404969E0* pParent;};
Type_1404969E0* sub_00000001405FC760(); // 0x00000001405FC760
// iblis: differs actual caller uses the returned runtime type descriptor; verified forwarding stub discarded it.
struct TypeVtbl_1404969E0{void* slots[11];Type_1404969E0*(*GetType)(Widget*);};
struct Panel_140607800{
    void sub_0000000140607800();   // 0x0000000140607800
char aUnk00[0x88];char tName[1];};
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
struct Text_1404969E0{const char* pData;unsigned long long nSize;};
struct Owner_1404969E0{char unknown0[0x170];Widget* pRoot;};
// 0x00000001404969E0
void sub_00000001404969E0(Owner_1404969E0* p,const Text_1404969E0* value){if(p->pRoot){Widget* child=UI_FindDescendantByName(p->pRoot,"CommunityLinkButton");if(child){Type_1404969E0* type=sub_00000001405FC760();Type_1404969E0* current=static_cast<TypeVtbl_1404969E0*>(child->virtualTable)->GetType(child);while(current){if(current==type){((String_1400357E0*)(reinterpret_cast<char*>(child)+0x7A0))->assign(value->pData, value->nSize);(reinterpret_cast<Panel_140607800*>(reinterpret_cast<char*>(child)+0x718))->sub_0000000140607800();return;}current=current->pParent;}}}}
