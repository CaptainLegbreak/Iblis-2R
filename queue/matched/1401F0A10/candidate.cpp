struct Input235760{char p0[0x128];Input235760* children;unsigned long long count;char p138[8];};
struct Output235760{char p0[0x1A8];Output235760* children;unsigned long long count;char p1B8[8];};
struct Outputs235760{Output235760* data;unsigned long long size,capacity;};
void sub_00000001401F06D0(Input235760*,Outputs235760*); // 0x00000001401F06D0
// Non-original observed tree/input/output record prefixes, with real320/448-byte element strides.
// 0x00000001401F0A10
void sub_00000001401F0A10(Input235760* input,Outputs235760* output,unsigned long long index){auto& vRef = input->children;
    if(input->count>0){auto oldSize=output->size;if(index<oldSize){for(unsigned long long i=0;i<input->count;++i)sub_00000001401F06D0(&vRef[i],output);auto target=&output->data[index];target->children=output->data+oldSize;target->count=input->count;for(unsigned long long i=0;i<input->count;++i)sub_00000001401F0A10(&vRef[i],output,oldSize+i);}}}
