// Blizzard::Telemetry::Fenway::Client::GpuDetails::Clear, as protoc wrote it in settings_system_gpu.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_system_gpu.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001407564D0
void Blizzard::Telemetry::Fenway::Client::GpuDetails::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<GpuDetails*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  if (_has_bits_[0 / 32] & 31) {
    ZR_(vendor_id_, device_id_);
    ZR_(driver_version_, video_memory_size_gb_);
    if (has_device_name()) {
      if (device_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        device_name_->clear();
      }
    }
  }

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
