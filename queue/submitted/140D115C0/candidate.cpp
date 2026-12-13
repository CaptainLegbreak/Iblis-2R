struct sub_0000000140823E40_Pipe;
struct PipeVtbl { void* f0; void (*Flush)(sub_0000000140823E40_Pipe* self); };
struct sub_0000000140823E40_Pipe { PipeVtbl* pVtbl; };
int sub_0000000140823E40(sub_0000000140823E40_Pipe* pPipe);   // 0x0000000140823E40
// iblis: differs 0x140D115C0 uses the value it leaves in eax as the byte count it passes on

struct Obj;
typedef void (*SendFn)(Obj* self, void* p, int n);
struct ObjVtbl { void* f[4]; SendFn Send; };
struct Obj { ObjVtbl* pVtbl; void* p8; sub_0000000140823E40_Pipe* pPipe; };

// 0x0000000140D115C0
void sub_0000000140D115C0(Obj* o, void* p)
{
    sub_0000000140823E40_Pipe* pipe = o->pPipe;
    if (!pipe)
        return;
    SendFn send = o->pVtbl->Send;
    pipe->pVtbl->Flush(pipe);
    int n = sub_0000000140823E40(pipe);
    send(o, p, n);
}
