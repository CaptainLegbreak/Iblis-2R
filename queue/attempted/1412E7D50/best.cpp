// Source by chat 2r-w2zu (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
// sljit 0.9x executable allocator's sljit_malloc_exec (sljitExecAllocator.c, BSD licence), Windows build: hands out a
// block of JIT code memory from the free list, cutting from the end of a larger free block, or maps a new 64 KB-aligned
// chunk with VirtualAlloc (read/write/execute) and splits it. The allocator lock is a lazily created mutex.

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
#define CHUNK_MASK (~(CHUNK_SIZE - 1))

extern free_block* g_0000000141F67F58;   // 0x0000000141F67F58
extern sljit_uw g_0000000141F67F60;   // 0x0000000141F67F60
extern void* g_0000000141F67FC8;   // 0x0000000141F67FC8
extern sljit_uw g_0000000141F67FD0;   // 0x0000000141F67FD0

#define free_blocks g_0000000141F67F58
#define total_size g_0000000141F67F60
#define allocator_mutex g_0000000141F67FC8
#define allocated_size g_0000000141F67FD0


static inline void* allocator_grab_lock()
{
    if (!allocator_mutex)
        allocator_mutex = CreateMutexW(nullptr, 1, nullptr);
    else
        WaitForSingleObject(allocator_mutex, 0xFFFFFFFF);
    return allocator_mutex;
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

static inline void sljit_insert_free_block(free_block* fb, sljit_uw size, free_block* head)
{
    fb->header.size = 0;
    fb->size = size;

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


// 0x00000001412E7D50
void* sub_00000001412E7D50(sljit_uw size)
{
    block_header* header;
    block_header* next_header;
    free_block* fb;
    sljit_uw chunk_size;

    void* mutex = allocator_grab_lock();
    if (size < (64 - sizeof(block_header)))
        size = (64 - sizeof(block_header));
    size = ALIGN_SIZE(size);

    fb = free_blocks;
    while (fb)
    {
        if (fb->size >= size)
        {
            chunk_size = fb->size;
            if (chunk_size > size + 64)
            {
                chunk_size -= size;
                fb->size = chunk_size;
                header = AS_BLOCK_HEADER(fb, chunk_size);
                header->prev_size = chunk_size;
                AS_BLOCK_HEADER(header, size)->prev_size = size;
            }
            else
            {
                sljit_remove_free_block(fb);
                header = (block_header*)fb;
                size = chunk_size;
            }
            allocated_size += size;
            header->size = size;
            ReleaseMutex(mutex);
            return MEM_START(header);
        }
        fb = fb->next;
    }

    chunk_size = (size + sizeof(block_header) + CHUNK_SIZE - 1) & CHUNK_MASK;
    header = (block_header*)alloc_chunk(chunk_size);
    if (!header)
    {
        allocator_release_lock();
        return nullptr;
    }

    chunk_size -= sizeof(block_header);
    total_size += chunk_size;

    header->prev_size = 0;
    if (chunk_size > size + 64)
    {
        free_block* head = free_blocks;
        allocated_size += size;
        header->size = size;
        chunk_size -= size;

        fb = AS_FREE_BLOCK(header, size);
        fb->header.prev_size = size;
        sljit_insert_free_block(fb, chunk_size, head);
        next_header = AS_BLOCK_HEADER(fb, chunk_size);
    }
    else
    {
        allocated_size += chunk_size;
        header->size = chunk_size;
        next_header = AS_BLOCK_HEADER(header, chunk_size);
    }
    next_header->size = 1;
    next_header->prev_size = chunk_size;
    allocator_release_lock();
    return MEM_START(header);
}
