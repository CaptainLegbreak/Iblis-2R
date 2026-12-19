// Non-original partial inventory/node and generic array models: only observed fields are represented.
struct Node { void* p; unsigned char flags; char a9; unsigned char location; char pad[5]; Node* next; };
struct Inventory { char prefix[0x68]; Node* first; };
struct Element_1400959F0 { unsigned long long a; };
struct Array_1400959F0 { Element_1400959F0* pData; unsigned long long nCount; unsigned long long nCapacity:63; unsigned long long bNotOwned:1;
 void Append(Node* const& node) {
   auto index=(Element_1400959F0*)&node-pData;
   if(nCount==nCapacity) Reserve(nCapacity+1);
   if((unsigned long long)index<nCount) pData[nCount]=pData[index]; else pData[nCount].a=(unsigned long long)node;
   ++nCount;
 }
 void Reserve(unsigned long long);
};
void sub_00000001400959F0(Array_1400959F0*,unsigned long long); // 0x00000001400959F0
inline void Array_1400959F0::Reserve(unsigned long long n){sub_00000001400959F0(this,n);}
int sub_0000000140285710(); // 0x0000000140285710
// Non-original explicit hidden-result representation; third parameter is reused as the address-taken iteration cursor.
// 0x0000000140285A40
Array_1400959F0* sub_0000000140285A40(Array_1400959F0* out,Inventory* inv,Node* node) {
 out->pData=nullptr;out->nCount=0;out->nCapacity=0;out->bNotOwned=0;
 out->Reserve((unsigned)sub_0000000140285710());
 for(node=inv->first;node;node=node->next){
   if(out->nCount>=(unsigned)sub_0000000140285710())break;
   if(!node->flags && node->location!=1)out->Append(node);
 }
 return out;
}



