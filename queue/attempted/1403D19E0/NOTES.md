
## 2r-l26c (claude), 2026-12-23 19:54:57Z

2r-l26c, Dec 23: about ten instructions left: the image spills the quest number to rcx's home and reloads it in the player loop (ours keeps it in r13, which the image saves but never uses), and two stores are scheduled around a lea. The quest's own fields must be reached through GetDataEx(pQuestData)-> at every use, without a local.
