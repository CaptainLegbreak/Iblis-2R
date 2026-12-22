// Source by chat 2r-w2zu (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
// sljit 0.9x executable allocator's sljit_free_exec (sljitExecAllocator.c, BSD licence), Windows build: returns a JIT
// code block to the free list, merges it with free neighbours, and releases a whole chunk with VirtualFree when enough
// free space remains. The allocator lock is a lazily created mutex.

typedef unsigned char sljit_u8;
typedef long long sljit_sw;
typedef unsigned long long sljit_uw;

extern "C" __declspec(dllimport) void* __stdcall CreateMutexW(void* lpMutexAttributes, int bInitialOwner, const wchar_t* lpName);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) int __stdcall ReleaseMutex(void* hMutex);
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* lpAddress, sljit_uw dwSize, unsigned long flAllocationType, unsigned long flProtect);
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* lpAddress, sljit_uw dwSize, unsigned long dwFreeType);

struct block_header
{
    sljit_uw size;
    sljit_uw prev_size;
};

struct free_block
{
    block_header header;
    free_block* next;
    free_block* prev;
    sljit_uw size;
};

#define AS_BLOCK_HEADER(base, offset) ((block_header*)(((sljit_u8*)base) + offset))
#define AS_FREE_BLOCK(base, offset) ((free_block*)(((sljit_u8*)base) + offset))
#define MEM_START(base) ((void*)(((sljit_u8*)base) + sizeof(block_header)))
#define ALIGN_SIZE(size) (((size) + sizeof(block_header) + 7) & ~7)
#define CHUNK_SIZE 0x10000

extern free_block* g_0000000141F67F58;   // 0x0000000141F67F58
extern sljit_uw g_0000000141F67F60;   // 0x0000000141F67F60
extern void* g_0000000141F67FC8;   // 0x0000000141F67FC8
extern sljit_uw g_0000000141F67FD0;   // 0x0000000141F67FD0

#define free_blocks g_0000000141F67F58
#define total_size g_0000000141F67F60
#define allocator_mutex g_0000000141F67FC8
#define allocated_size g_0000000141F67FD0

static inline void allocator_grab_lock()
{
    if (!allocator_mutex)
        allocator_mutex = CreateMutexW(nullptr, 1, nullptr);
    else
        WaitForSingleObject(allocator_mutex, 0xFFFFFFFF);
}

static inline void allocator_release_lock()
{
    ReleaseMutex(allocator_mutex);
}

static inline void* alloc_chunk(sljit_uw size)
{
    return VirtualAlloc(nullptr, size, 0x1000 | 0x2000, 0x40);
}

static inline void free_chunk(void* chunk, sljit_uw)
{
    VirtualFree(chunk, 0, 0x8000);
}

static inline void sljit_insert_free_block(free_block* fb, sljit_uw size)
{
    fb->size = size;
    free_block* head = free_blocks;
    fb->header.size = 0;

    fb->next = head;
    fb->prev = nullptr;
    if (head)
        head->prev = fb;
    free_blocks = fb;
}

static inline void sljit_remove_free_block(free_block* fb)
{
    if (fb->next)
        fb->next->prev = fb->prev;

    if (fb->prev)
        fb->prev->next = fb->next;
    else
        free_blocks = fb->next;
}

// 0x00000001412E7F20
void sub_00000001412E7F20(void* ptr)
{
    block_header* header;
    free_block* fb;

    allocator_grab_lock();
    sljit_uw now_allocated = allocated_size;
    header = AS_BLOCK_HEADER(ptr, -(sljit_sw)sizeof(block_header));
    sljit_uw freed = header->size;
    now_allocated -= freed;
    allocated_size = now_allocated;

    fb = AS_FREE_BLOCK(header, -(sljit_sw)header->prev_size);
    if (!fb->header.size)
    {
        fb->size += freed;
        header = AS_BLOCK_HEADER(fb, fb->size);
        header->prev_size = fb->size;
    }
    else
    {
        fb = (free_block*)header;
        sljit_insert_free_block(fb, freed);
    }

    header = AS_BLOCK_HEADER(fb, fb->size);
    if (!header->size)
    {
        fb->size += ((free_block*)header)->size;
        sljit_remove_free_block((free_block*)header);
        header = AS_BLOCK_HEADER(fb, fb->size);
        header->prev_size = fb->size;
    }

    if (!fb->header.prev_size && header->size == 1)
    {
        if (total_size - fb->size > (now_allocated * 3 / 2))
        {
            total_size -= fb->size;
            sljit_remove_free_block(fb);
            free_chunk(fb, fb->size + sizeof(block_header));
        }
    }

    allocator_release_lock();
}
