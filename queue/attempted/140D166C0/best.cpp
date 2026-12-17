struct IterationState{void*cursor;};
struct Api{void*slots[9];};struct Context{void*head;Api*api;int error;char gap[0x30-0x14];void*state;};
inline int Begin(Context*ctx,const void*data,int count){if(!ctx||(!data&&count)||(data&&!count))return 8;if(!ctx->api||!ctx->state)return 1;using Fn=int(*)(void*,const void*,int,int,int);return reinterpret_cast<Fn>(ctx->api->slots[7])(ctx->state,data,count,0,0);}
inline void* Next(Context*ctx,IterationState&value){if(!ctx||!ctx->api||!ctx->state)return nullptr;using Fn=void*(*)(void*,IterationState*);return reinterpret_cast<Fn>(ctx->api->slots[8])(ctx->state,&value);}
// Non-original validated-provider begin/iterate adapter names; no vendor identity established.
// 0x0000000140D166C0
void* sub_0000000140D166C0(const void*data,int count,Context*ctx){int error=Begin(ctx,data,count);if(ctx)ctx->error=error;if(error)return nullptr;IterationState value{};void*last=nullptr;for(;;){auto next=Next(ctx,value);if(!next)break;last=next;}return last;}


