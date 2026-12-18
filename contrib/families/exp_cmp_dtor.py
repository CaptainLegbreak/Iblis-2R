"""Cloud experiment: compile cmp-dtor source shapes and print their exact assembly."""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'tools'))
from common import compile_unit, Obj
import capstone

HEAD = '''
struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern void* g_00000001419D4278;   // 0x00000001419D4278
extern long long g_00000001419D4288;   // 0x00000001419D4288
'''

VARIANTS = {
    'baseline_early_return': HEAD + '''
// 0x00000001415AD430
void sub_00000001415AD430()
{
    if (g_00000001419D4288 < 0)
        return;
    void* pData = g_00000001419D4278;
    sub_0000000140BB4BD0()->Free(pData);
}
''',
    'guarded_block': HEAD + '''
// 0x00000001415AD430
void sub_00000001415AD430()
{
    if (g_00000001419D4288 >= 0)
    {
        void* pData = g_00000001419D4278;
        sub_0000000140BB4BD0()->Free(pData);
    }
}
''',
    'load_before_if': HEAD + '''
// 0x00000001415AD430
void sub_00000001415AD430()
{
    void* pData = g_00000001419D4278;
    if (g_00000001419D4288 >= 0)
        sub_0000000140BB4BD0()->Free(pData);
}
''',
    'load_before_if_early_return': HEAD + '''
// 0x00000001415AD430
void sub_00000001415AD430()
{
    void* pData = g_00000001419D4278;
    if (g_00000001419D4288 < 0)
        return;
    sub_0000000140BB4BD0()->Free(pData);
}
''',
    'global_object_inline_dtor': HEAD + '''
struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;

    ~Buffer()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
Buffer g_00000001419D4278;
''',
    'global_object_dtor_early_return': HEAD + '''
struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;

    ~Buffer()
    {
        if (nCapacity < 0)
            return;
        void* pMemory = pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
};
Buffer g_00000001419D4278;
''',
    'global_object_no_dtor_member_call': HEAD + '''
struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;

    void Release()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
Buffer g_00000001419D4278;
''',
    'member_function_global': HEAD + '''
struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;

    void Release();
};
Buffer g_00000001419D4278;

// 0x00000001415AD430
void Buffer::Release()
{
    if (g_00000001419D4288 >= 0)
    {
        void* pData = g_00000001419D4278;
        sub_0000000140BB4BD0()->Free(pData);
    }
}
''',
    'atexit_marked_helper': HEAD + '''
struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;

    ~Buffer();
};
Buffer g_00000001419D4278;
Buffer::~Buffer()
{
    if (nCapacity >= 0)
    {
        void* pMemory = pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}
''',
    'struct_dtor_call_helper': HEAD + '''
struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;
};
inline void FreeBuffer(Buffer* pBuffer)
{
    if (pBuffer->nCapacity >= 0)
    {
        void* pMemory = pBuffer->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}
Buffer g_00000001419D4278;

// 0x00000001415AD430
void sub_00000001415AD430()
{
    FreeBuffer(&g_00000001419D4278);
}
''',
    'reference_param_helper': HEAD + '''
struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;
};
inline void FreeBuffer(Buffer& rBuffer)
{
    if (rBuffer.nCapacity >= 0)
    {
        void* pMemory = rBuffer.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}
extern Buffer g_00000001419D4278;

// 0x00000001415AD430
void sub_00000001415AD430()
{
    FreeBuffer(g_00000001419D4278);
}
''',
}

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
os.makedirs('work/exp', exist_ok=True)
for name, src in VARIANTS.items():
    path = os.path.join('work', 'exp', name + '.cpp')
    open(path, 'w').write(src)
    obj_path = path[:-4] + '.obj'
    if os.path.exists(obj_path):
        os.remove(obj_path)
    ok, out = compile_unit(path, obj_path)
    print('===== %s: compile %s' % (name, 'ok' if ok else 'FAILED'))
    if not ok:
        print(out[-600:])
        continue
    obj = Obj(obj_path)
    for f in obj.functions():
        sec, start, end = obj.extent(f)
        data = sec['data'][start:end]
        print('--- %s (%d bytes)' % (f['name'], len(data)))
        for i in md.disasm(data, 0):
            print('  %02X: %-8s %s' % (i.address, i.mnemonic, i.op_str))
