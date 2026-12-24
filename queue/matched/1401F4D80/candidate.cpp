struct TSLink{TSLink* m_prevlink;void* m_next;};struct ListNode{void* field00;TSLink m_link;};
void sub_00000001401F5700(ListNode*); // 0x00000001401F5700
void sub_00000001401F5180(ListNode*); // 0x00000001401F5180
struct Object{unsigned count;unsigned pad4;ListNode* data;unsigned capacity,pad14;void SetCount(unsigned next){for(unsigned i=next;i<count;++i)sub_00000001401F5180(&data[i]);count=next;}};
void sub_00000001401F5B00(Object*object);   // 0x00000001401F5B00
struct Owner{void* prefix;ListNode base;unsigned state,pad24;Object entries;int selected;void Clear();};
// Inferred intrusive-list directory clear with canonical24B ListNode operations and array ownership release.
// 0x00000001401F4D80
void Owner::Clear(){Owner* self=this;self->state=0;sub_00000001401F5700(&self->base);for(unsigned i=0;i<self->entries.count;++i)sub_00000001401F5700(&self->entries.data[i]);self->selected=-1;self->entries.SetCount(0);sub_00000001401F5B00(&self->entries);self->entries.capacity=0;self->entries.count=0;self->entries.data=nullptr;}



