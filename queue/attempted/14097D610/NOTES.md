
## 2r-l34k (claude), 2026-12-30 20:14:26Z

FreeType 2.9.1 tt_face_load_sbit_image, complete. Dropped arguments: 0x14097D2C0 arguments 4 and 6 (map and metrics_only of tt_face_load_sbix_image, unused in a build without PNG)
and 0x1409A1AE0 argument 3 (alignment, always 1). With them out, 693 of 693 bytes; four lines differ, all in the copy of null_bitmap into new_map (14158E638): the original
stores xmm0 at [rsp+40h] before it loads library into r14, ours after. Tried: library before/after the copy, through a slot local, assignment in the initialiser, other argument forms.
ft_glyphslot_set_bitmap takes the buffer by const reference here (it is read after the call in the original).
