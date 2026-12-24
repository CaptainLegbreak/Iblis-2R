struct Node_140727F40{int index;float value;};struct Heap_140727FE0{Node_140727F40**p;};
void sub_0000000140727FE0(Heap_140727FE0* pHeap, int nIndex);   // 0x0000000140727FE0
inline void Swap_140727F40(Heap_140727FE0*h,int i,int j){auto p=h->p[i];h->p[i]=h->p[j];h->p[j]=p;h->p[i]->index=i;h->p[j]->index=j;}
// 0x0000000140727F40
void sub_0000000140727F40(Heap_140727FE0*h,int index,float value){auto node=h->p[index];if(value<node->value){node->value=value;while(index>0){int parent=(index-1)/2;auto p=h->p[parent];if(!(value<p->value))break;Swap_140727F40(h,parent,index);index=parent;}}else if(value>node->value){node->value=value;sub_0000000140727FE0(h, index);}}
