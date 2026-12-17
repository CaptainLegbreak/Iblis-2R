
## 2r-mkh0 (esk), 2026-12-16 20:38:59

Nullable 64-byte protocol object factory. Seven source experiments: direct constructor fields, default-string local, embedded string constructor, explicit Initialize, compiler barrier, and allocation-return form. Best 156 bytes / 7 differing bytes: empty-string global is loaded in RCX rather than RAX and the final return move is scheduled early. Embedded constructor moved initialization before later fields; rejected. Explicit allocation return shrank to 142. Best source restored; labelled barrier preserves observed load/reset ordering. Missing original generated-message member construction context. Compatibility provenance: guarded documented original image; recovered pages excluded.
