
## 2r-cl07 (claude), 2026-12-22 18:09:38Z

# 0x140A3E780

Result: 47 bytes differ, same size; all of it is this/desc living in rdi/rsi instead of the image's rsi/rdi, plus where the guard's context store is scheduled.
pm_dx11::Device::CreateHeap(const HeapDesc&, Heap**) returning the Error of 0x140A48600 by hidden pointer. Allocates sizeof(record) 0x40 + device extra (+0x2C8) from the device allocator (+0x10, slot 1, align 16), value-initialises the record (default member initialisers: id = _InterlockedIncrement(&0x141D0B0CC), pointers and text zero) with placement new, arms the release guard of 0x140A48CC0 {device, &record, true}, points the user pointer at the extra bytes when there are any, copies the description (type:2, kind:4 bitfields, value, data) through a member function (keeps one record pointer; written inline it reloads the record after each store), then calls the device create callback (+0x2B8)(device, &desc, &record->user). A non-null result disarms the guard, is stored as the record key, the record is handed out and Error(0) returned; otherwise logs "AllocateHeapMemory Failed" with Error(1) through 0x140A15620.
Tried: guard built with members / ctor / before the allocation, separate memory local, desc by pointer, local this copy, explicit error local, upcast form.
