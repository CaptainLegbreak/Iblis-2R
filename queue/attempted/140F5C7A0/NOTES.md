
## wider3 (claude), 2026-12-22 02:45:31Z

Best source matches all bytes except the store order of pBody (+0x18) and pSource (+0x10): the original stores
+0x10 before +0x18, while this source stores +0x18 before +0x10. The original also hoists the body lea (rdx)
before the pAt30 store; putting the pBody store after a barrier moves the lea too late. Tried source orders,
_ReadWriteBarrier placements, local pointers and volatile stores.

Retry (stores written in the other order, pSource then pBody): still failed. Exact difference: the original at +0x62 stores pSource (+0x10) then pBody (+0x18); this source still schedules pBody (+0x18) then pSource (+0x10). The barrier behind it is a store barrier between those two stores; placing _ReadWriteBarrier there preserves the order but sinks the body lea (rdx) past the pAt30 store and breaks +0x5b, and making the members volatile does not change the order.
