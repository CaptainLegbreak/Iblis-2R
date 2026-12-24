struct sub_00000001407B2D20_Pipe;
struct PipeVtbl { void* f0; void (*Flush)(sub_00000001407B2D20_Pipe* self); };
struct sub_00000001407B2D20_Pipe { PipeVtbl* pVtbl; };
int sub_00000001407B2D20(sub_00000001407B2D20_Pipe* pPipe);   // 0x00000001407B2D20
// iblis: differs 0x140C8EB80 uses the value it leaves in eax as the byte count it passes on

struct Obj;
typedef void (*SendFn)(Obj* self, void* p, int n);
struct ObjVtbl { void* f[4]; SendFn Send; };
struct Obj { ObjVtbl* pVtbl; void* p8; sub_00000001407B2D20_Pipe* pPipe; };

// 0x0000000140C8EB80
void sub_0000000140C8EB80(Obj* o, void* p)
{
    sub_00000001407B2D20_Pipe* pipe = o->pPipe;
    if (!pipe)
        return;
    SendFn send = o->pVtbl->Send;
    pipe->pVtbl->Flush(pipe);
    int n = sub_00000001407B2D20(pipe);
    send(o, p, n);
}
