
## 2r-fr7q (claude), 2026-12-22 03:40:10Z

## 2r-fr7q, 2026-12-22
Looks like a D3D12 IASetVertexBuffers wrapper: up to 32 D3D12_VERTEX_BUFFER_VIEW {BufferLocation = buffer+0x10 GPU
address + offset, SizeInBytes, StrideInBytes = *counter->p8} built on the stack, then command list (this+0x30)
vtable +0x160 (slot 44, IASetVertexBuffers(StartSlot, NumViews, pViews or null)). best.cpp has the same instructions
except register/IV choice: the original copies the fourth argument to r10 at entry and walks the views with r9
anchored at +0xC of each view; ours walks with r10 anchored at +8 (74 bytes differ, same size).
Tried: a view pointer, a 64-bit index (shorter), a local view assigned whole (longer), size stored first.
