
## 2r-mkh0 (esk), 2026-12-16 22:07:55

156/158B: original copies missile EAX to EDX before sign check, then uses ECX for nullable owner-field12C getter; ours keeps missile EAX and uses EDX for ID. Conditional ID expression160B branches; initialized-default ID/helper156B; nested positive conditions and embedded helper flat. Eight grounded source variants. Canonical3B4750 currently declared void in3AF9F0, but this caller tests EAX, so return-int prototype difference explicitly annotated. No bypass or shared declaration edits. Guarded documented original image; recovered pages excluded.
