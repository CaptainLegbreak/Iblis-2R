// Non-original partial room-linked tile state and replacement request views.
struct State{int first,second;char pad[8];unsigned long long flags;};struct Node{char pad[0x40];State* state;Node* next;};struct Context{char pad[0x10];Node* first;};struct Request{int find,first,second,fallback;};
Node* sub_00000001402F00D0(Node*,int,int); // 0x00000001402F00D0
void sub_00000001402EFC30(Node*); // 0x00000001402EFC30
// 0x00000001402F15E0
void sub_00000001402F15E0(Context* context,Request* request,int* counter){int find=request->find,first=request->first,second=request->second;auto head=context->first;if(head){for(auto node=head;node;node=node->next){auto state=node->state;if((~(state->flags>>1)&1)&&state->first==find){state->first=first;state->flags|=2;state->second=second;goto Done;}}int fallback=request->fallback;for(auto node=head;node;node=node->next){if(~((unsigned)node->state->flags>>1)&1){auto found=sub_00000001402F00D0(node,fallback,0);if(found){sub_00000001402EFC30(node);found->state->flags|=2;found->state->first=first;found->state->second=second;break;}}}}Done:if(counter)*counter=(*counter+1)%4;}
