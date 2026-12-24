struct Owner_14088AA60;struct Node_14088AA60;
void*sub_000000014093B000(void*,bool); // 0x14093B000
void*sub_000000014093B2B0(void*,bool); // 0x14093B2B0
void*sub_000000014093AEA0(void*,int); // 0x14093AEA0
struct Node_14088AA60{char gap0[0x58];int flags;char gap1[0x138-0x5c];void*a,*b,*c,*d;Owner_14088AA60*owner;Node_14088AA60*self;};
struct Owner_14088AA60{char gap[0x3448];char context[0x3830-0x3448];void*last;};
// non-original: inferred owner/node flag binding layout.
// 0x14088AA60
void sub_000000014088AA60(Owner_14088AA60*o,Node_14088AA60*n,bool which){int f=n->flags;n->owner=o;n->self=n;if(f&1)n->a=sub_000000014093B000(o->context,which);else if(f&2)n->b=sub_000000014093B2B0(o->context,which);f=n->flags;if(f&4)n->c=sub_000000014093AEA0(o->context,0);else if(f&8)n->c=sub_000000014093AEA0(o->context,1);if(n->flags&16)n->d=o->last;}
