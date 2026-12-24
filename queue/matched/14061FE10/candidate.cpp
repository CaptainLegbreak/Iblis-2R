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
struct Array_1402811F0;
struct Entry_140280AE0;
Widget* sub_0000000140620140(UI*,const char*); // 0x0000000140620140
void sub_00000001402811F0(Array_1402811F0* pArray, void* const& pValue);   // 0x00000001402811F0
// non-original: partial owner view for queue and root widget fields.
struct Owner_14061FE10 {char unknown[0xA0];char list[0x30];Widget* root;};
// 0x000000014061FE10
void sub_000000014061FE10(Owner_14061FE10* self,const char* name){
 if(!name)return;
 if(CompareName(name,"GlobalData")==0)return;
 Widget* widget=sub_0000000140620140((UI*)self,name);
 Entry_140280AE0* entry=(Entry_140280AE0*)widget;
 if(widget && widget!=self->root){widget->SetActive(false);widget->SetVisible(false);sub_00000001402811F0((Array_1402811F0*)self->list, *(void*const*)(&entry));}
}




