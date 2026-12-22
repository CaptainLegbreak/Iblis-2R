// Blizzard::Telemetry::Fenway::Client::GraphicsSettings::Clear, as protoc wrote it in settings_game_graphics.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_graphics.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014074D640
void Blizzard::Telemetry::Fenway::Client::GraphicsSettings::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<GraphicsSettings*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  if (_has_bits_[0 / 32] & 255) {
    ZR_(screen_resolution_width_, sd_gamma_);
    ZR_(legacy_blended_shadows_, legacy_perspective_);
  }
  if (_has_bits_[8 / 32] & 65280) {
    ZR_(hd_gamma_, framerate_cap_mode_);
    ZR_(window_mode_, ambient_occlusion_quality_);
    vsync_enabled_ = false;
  }
  if (_has_bits_[16 / 32] & 16711680) {
    ZR_(character_detail_quality_, hdr_brightness_);
    dynamic_resolution_scaling_ = false;
  }
  ZR_(frame_rate_target_, hdr_contrast_);

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
