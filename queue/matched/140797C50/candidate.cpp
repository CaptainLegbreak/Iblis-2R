struct Node_140797C50{int index;float value;};struct Heap_140797CF0{Node_140797C50**p;};
void sub_0000000140797CF0(Heap_140797CF0* pHeap, int nIndex);   // 0x0000000140797CF0
inline void Swap_140797C50(Heap_140797CF0*h,int i,int j){auto p=h->p[i];h->p[i]=h->p[j];h->p[j]=p;h->p[i]->index=i;h->p[j]->index=j;}
// 0x0000000140797C50
void sub_0000000140797C50(Heap_140797CF0*h,int index,float value){auto node=h->p[index];if(value<node->value){node->value=value;while(index>0){int parent=(index-1)/2;auto p=h->p[parent];if(!(value<p->value))break;Swap_140797C50(h,parent,index);index=parent;}}else if(value>node->value){node->value=value;sub_0000000140797CF0(h, index);}}
