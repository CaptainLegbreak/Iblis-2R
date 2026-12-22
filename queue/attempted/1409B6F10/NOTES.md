
## 2r-m2zg (claude), 2026-12-22 08:30:38Z

Reserve for {id, unique_ptr with a function deleter} elements, with the 0x141F25B80 allocator. One byte short, registers only:
the count is in rcx in the image (ours rdx) at both loops, and the allocator's vtable in r8 (ours rax) at the Free call.
- Needed for the shape: `return true` inside the grown branch and again at the end; move loop and destroy loop as inline templates over
  (first, last), which load the count before the data pointer.
- In 0x1407FA8F0 a result pointer held in one local for all returns made our compiler leave rax free the same way; a bool result did not do it here.
- Tried: C++17, the word as a 64-bit local, the count as a local, begin()/end(), automut depth 1 and 2.
