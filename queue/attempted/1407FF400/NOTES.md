
## 2r-mkh0 (esk), 2026-12-16 18:02:45

Compatibility provenance: guarded documented original dump;105 recovered code pages excluded.

Closest154B/6diff solely save-slot offsets: original RBX/RBP/RSI save entry+10/+18/+20 and restore frame+38/+40/+48; ours entry+8/+10/+18 and restore+30/+38/+40. All register allocation/instructions/controlflow otherwise equal. Starting explicit Enter/Leave emitted152B and rotatedregisters. Genuine scoped Lock guard produces original rdi task/rbpqueue/rsirefcount roles. Head pointer declaredvolatile to reproduce original MOVrax+TEST vs CMPmemory. Refhold increments guarded, task enqueue increments unconditionally (including original null-pointer badpath), destructorreleaseguarded. Member vsfree form and inline reference-getter parameter addressprobe,c++17 no slot movement. Kept meaningful RAII source, no reference-getter or other arbitrary temporary.
