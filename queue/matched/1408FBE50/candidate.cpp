struct Owner_1408FBE50;struct Node_1408FBE50;
void*sub_00000001409ADC50(void*,bool); // 0x1409ADC50
void*sub_00000001409ADF00(void*,bool); // 0x1409ADF00
void*sub_00000001409ADAF0(void*,int); // 0x1409ADAF0
struct Node_1408FBE50{char gap0[0x58];int flags;char gap1[0x138-0x5c];void*a,*b,*c,*d;Owner_1408FBE50*owner;Node_1408FBE50*self;};
struct Owner_1408FBE50{char gap[0x3448];char context[0x3830-0x3448];void*last;};
// non-original: inferred owner/node flag binding layout.
// 0x1408FBE50
void sub_00000001408FBE50(Owner_1408FBE50*o,Node_1408FBE50*n,bool which){int f=n->flags;n->owner=o;n->self=n;if(f&1)n->a=sub_00000001409ADC50(o->context,which);else if(f&2)n->b=sub_00000001409ADF00(o->context,which);f=n->flags;if(f&4)n->c=sub_00000001409ADAF0(o->context,0);else if(f&8)n->c=sub_00000001409ADAF0(o->context,1);if(n->flags&16)n->d=o->last;}
