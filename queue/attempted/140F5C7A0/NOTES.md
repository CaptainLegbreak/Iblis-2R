
## wider3 (claude), 2026-12-22 02:45:31Z

Best source matches all bytes except the store order of pBody (+0x18) and pSource (+0x10): the original stores
+0x10 before +0x18, while this source stores +0x18 before +0x10. The original also hoists the body lea (rdx)
before the pAt30 store; putting the pBody store after a barrier moves the lea too late. Tried source orders,
_ReadWriteBarrier placements, local pointers and volatile stores.
