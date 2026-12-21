// libvpx (vp9/vp9_iface_common.h) image2yuvconfig: points a frame buffer description at a vpx_image_t's planes.

// vpx_image_t (vpx/vpx_image.h).
struct vpx_image_t
{
    int fmt;                                // 0x00
    int cs;                                 // 0x04
    int range;                              // 0x08
    unsigned int w;                         // 0x0C
    unsigned int h;                         // 0x10
    unsigned int bit_depth;                 // 0x14
    unsigned int d_w;                       // 0x18
    unsigned int d_h;                       // 0x1C
    unsigned int r_w;                       // 0x20
    unsigned int r_h;                       // 0x24
    unsigned int x_chroma_shift;            // 0x28
    unsigned int y_chroma_shift;            // 0x2C
    unsigned char* planes[4];               // 0x30
    int stride[4];                          // 0x50
};

// YV12_BUFFER_CONFIG (vpx_scale/yv12config.h), the fields this function sets.
struct YV12_BUFFER_CONFIG
{
    int y_width;                            // 0x00
    int y_height;                           // 0x04
    int y_crop_width;                       // 0x08
    int y_crop_height;                      // 0x0C
    int y_stride;                           // 0x10
    int uv_width;                           // 0x14
    int uv_height;                          // 0x18
    int uv_crop_width;                      // 0x1C
    int uv_crop_height;                     // 0x20
    int uv_stride;                          // 0x24
    int alpha_width;                        // 0x28
    int alpha_height;                       // 0x2C
    int alpha_stride;                       // 0x30
    int pad34;
    unsigned char* y_buffer;                // 0x38
    unsigned char* u_buffer;                // 0x40
    unsigned char* v_buffer;                // 0x48
    unsigned char* alpha_buffer;            // 0x50
    unsigned char* buffer_alloc;            // 0x58
    int buffer_alloc_sz;                    // 0x60
    int border;                             // 0x64
    int frame_size;                         // 0x68
    int subsampling_x;                      // 0x6C
    int subsampling_y;                      // 0x70
    unsigned int bit_depth;                 // 0x74
    int color_space;                        // 0x78
    int color_range;                        // 0x7C
    int render_width;                       // 0x80
    int render_height;                      // 0x84
};

// 0x0000000140E364A0
int sub_0000000140E364A0(const vpx_image_t* __restrict img, YV12_BUFFER_CONFIG* __restrict yv12)
{
    yv12->y_buffer = img->planes[0];
    yv12->u_buffer = img->planes[1];
    yv12->v_buffer = img->planes[2];

    yv12->y_crop_width = img->d_w;
    yv12->y_crop_height = img->d_h;
    yv12->render_width = img->r_w;
    yv12->render_height = img->r_h;
    yv12->y_width = img->d_w;
    yv12->y_height = img->d_h;

    yv12->uv_width = img->x_chroma_shift == 1 ? (1 + yv12->y_width) / 2 : yv12->y_width;
    yv12->uv_height = img->y_chroma_shift == 1 ? (1 + yv12->y_height) / 2 : yv12->y_height;
    yv12->uv_crop_width = yv12->uv_width;
    yv12->uv_crop_height = yv12->uv_height;

    yv12->y_stride = img->stride[0];
    yv12->uv_stride = img->stride[1];
    yv12->color_space = img->cs;
    yv12->color_range = img->range;

    yv12->border = (yv12->y_stride - img->w) / 2;
    yv12->subsampling_x = img->x_chroma_shift;
    yv12->subsampling_y = img->y_chroma_shift;
    return 0;
}
