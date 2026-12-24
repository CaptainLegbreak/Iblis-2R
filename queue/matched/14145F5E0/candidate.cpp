// iblis: std:c++17
#include <new>
struct IAllocator_415AEB00{virtual void S0();virtual void*Allocate(unsigned long long,unsigned long long);virtual void S2();virtual void S3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Node{Node*parent,*left,*right;unsigned char color;char gap19[7];char value[80];};
struct Record_14145F690;
Record_14145F690* sub_000000014145F690(Record_14145F690* pThis, const Record_14145F690* pOther);   // 0x000000014145F690
// Inferred custom tree copy: actual112B allocation, parent0/left8/right10/color18/value20. Original container identity is not established; no vendor classification is inferred from recursive shape.
// 0x000000014145F5E0
Node* sub_000000014145F5E0(void*context,const Node*source,Node*parent){if(!source)return nullptr;auto memory=sub_0000000140B3AC60()->Allocate(sizeof(Node),16);auto result=new(memory)Node;sub_000000014145F690((Record_14145F690*)result->value, (const Record_14145F690*)source->value);result->parent=parent;result->left=sub_000000014145F5E0(context,source->left,result);result->right=sub_000000014145F5E0(context,source->right,result);result->color=source->color;return result;}

