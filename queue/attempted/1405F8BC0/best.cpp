struct Link{Link* next;Link* prev;void Unlink(){if(next){prev->next=next;next->prev=prev;}prev=nullptr;next=nullptr;}void InsertBefore(Link* head){prev=head->prev;next=head;head->prev=this;prev->next=this;}};
struct Entry{char prefix[8];int kind;char gapC[0x10];bool active;char gap1D[3];void* owned;char* external;char gap30[8];void* value;char gap40[8];Link link;};
struct Pool{void* unknown;Entry* data;char gap10[0x38];Link free;};
// 0x00000001405F8BC0
void sub_00000001405F8BC0(Pool* self,short index){if(index){auto p=self->data+index-1;if(p->active){if(p->kind==1)*reinterpret_cast<unsigned*>(p->external)=0;else if(p->kind==2)*reinterpret_cast<unsigned short*>(p->external+0x42)=0;else if(p->kind==3)*reinterpret_cast<unsigned short*>(p->external+4)=0;else if(p->kind==4)*reinterpret_cast<unsigned*>(p->external)=0;p->owned=nullptr;p->active=false;p->value=nullptr;p->link.Unlink();p->link.InsertBefore(&self->free);}}}
