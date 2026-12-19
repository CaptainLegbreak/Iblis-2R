struct TSLink{TSLink* m_prevlink;void* m_next;};struct ListNode{void* field00;TSLink m_link;};
void sub_000000014023A3B0(ListNode*); // 0x000000014023A3B0
void sub_0000000140239E30(ListNode*); // 0x0000000140239E30
struct BucketArray_140239AE0{unsigned count;unsigned pad4;ListNode* data;unsigned capacity,pad14;void SetCount(unsigned next){for(unsigned i=next;i<count;++i)sub_0000000140239E30(&data[i]);count=next;}};
void sub_000000014023A7B0(BucketArray_140239AE0*); // 0x000000014023A7B0
struct Owner{void* prefix;ListNode base;unsigned state,pad24;BucketArray_140239AE0 entries;int selected;void Clear();};
// Inferred intrusive-list directory clear with canonical24B ListNode operations and array ownership release.
// 0x0000000140239A30
void Owner::Clear(){Owner* self=this;self->state=0;sub_000000014023A3B0(&self->base);for(unsigned i=0;i<self->entries.count;++i)sub_000000014023A3B0(&self->entries.data[i]);self->selected=-1;self->entries.SetCount(0);sub_000000014023A7B0(&self->entries);self->entries.capacity=0;self->entries.count=0;self->entries.data=nullptr;}



