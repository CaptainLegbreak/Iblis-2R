cd /root/ftdl; V=$1; rm -f pp/$V/*@* /root/x/ft/$V/*@*
python3 inj.py $V calc FT_MulFix FT_DivFix FT_MulDiv FT_MulDiv_No_Round ft_corner_orientation ft_corner_is_flat FT_RoundFix FT_CeilFix FT_FloorFix FT_Vector_Length FT_MulAddFix 2>&1 | cut -c1-150| tail -4
python3 inj.py $V mem ft_mem_alloc ft_mem_qalloc ft_mem_realloc ft_mem_qrealloc ft_mem_free ft_mem_strdup ft_mem_dup ft_mem_strcpyn 2>&1 | cut -c1-150| tail -4
python3 inj.py $V str FT_Stream_Seek FT_Stream_Skip FT_Stream_Pos FT_Stream_ReadAt FT_Stream_Read FT_Stream_EnterFrame FT_Stream_ExitFrame FT_Stream_GetUShort FT_Stream_GetULong FT_Stream_GetChar FT_Stream_ReadUShort FT_Stream_ReadULong FT_Stream_ReadFields FT_Stream_ReleaseFrame FT_Stream_ExtractFrame FT_Stream_ReadChar 2>&1 | cut -c1-150| tail -4
python3 idt.py $V > res${V}x.txt; head -1 res${V}x.txt
