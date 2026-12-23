// non-original: explicit unsigned-byte comparison models the inlined string comparison.
inline int CompareName(const char* a,const char* b){
 int left=(unsigned char)*a,right=(unsigned char)*b;
 ++b;
 if(left){
  __int64 delta=(unsigned __int64)a-(unsigned __int64)b;
  do {if(right!=left) break; left=*(const unsigned char*)((unsigned __int64)b+delta+1);right=(unsigned char)*b++;}while(left);
 } return (int)left-(int)right;
}
struct Widget {virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void SetActive(bool);virtual void SetVisible(bool);};
struct UI;
struct Array_1402CA6E0;
struct Entry_1402C9FC0;
Widget* sub_000000014068FC60(UI*,const char*); // 0x000000014068FC60
void sub_00000001402CA6E0(Array_1402CA6E0* pArray, void* const& pValue);   // 0x00000001402CA6E0
// non-original: partial owner view for queue and root widget fields.
struct Owner_14068F930 {char unknown[0xA0];char list[0x30];Widget* root;};
// 0x000000014068F930
void sub_000000014068F930(Owner_14068F930* self,const char* name){
 if(!name)return;
 if(CompareName(name,"GlobalData")==0)return;
 Widget* widget=sub_000000014068FC60((UI*)self,name);
 Entry_1402C9FC0* entry=(Entry_1402C9FC0*)widget;
 if(widget && widget!=self->root){widget->SetActive(false);widget->SetVisible(false);sub_00000001402CA6E0((Array_1402CA6E0*)self->list, *(void*const*)(&entry));}
}




