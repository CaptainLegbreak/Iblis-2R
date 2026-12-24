struct Link{Link* next;Link* prev;};struct List{void* unknown;Link head;};
struct Settings_0000000140CDA760;
struct Holder_0000000140CDA760{void* pFirst;Settings_0000000140CDA760* pSettings;};
extern Holder_0000000140CDA760* g_00000001418A95B8; // 0x00000001418A95B8
struct Vec3{float x,y,z;};
struct Backend{void* unknown;Link link;char gap18[0x9168];Vec3 position;};
struct Object{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Slot4();virtual bool IsReady();char gap8[0x10];Backend* backend;};
inline bool Contains(Link* head,Link* target){auto link=head->next;do{if(link==target)return true;link=link->next;}while(link!=head);return false;}
// Inferred registered-backend position getter; no vendor/source identity established.
// 0x0000000140CDA1C0
bool sub_0000000140CDA1C0(Object* self,float* x,float* y,float* z){if(self->IsReady()){auto backend=self->backend;if(backend){auto head=&static_cast<List*>(g_00000001418A95B8->pFirst)->head;if(Contains(head,&backend->link)){auto position=backend->position;*x=position.x;*y=position.y;*z=position.z;return true;}}}return false;}

