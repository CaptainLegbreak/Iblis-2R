
## 2r-l38k (claude), 2026-12-24 08:50:21Z

`each` of EnTT's own header with the visitor's call out of line (noalias, then a barrier, as in 0x1408EF370). Argument 1 (the entity, rdx) of 0x140918910 is never set at its three call sites here.
With a local table entry for it 4 bytes are left: in the second loop the image loads [r11+8] before [rbx+8], ours the other way round. Everything else is equal. Other values for that argument, a filled third
component and other member types changed nothing. No entry asked for yet, because no source is byte-equal with it.
