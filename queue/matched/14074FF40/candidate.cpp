// Blizzard::Telemetry::Fenway::Client::CpuDetails::Clear, as protoc wrote it in settings_system_cpu.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "settings_system_cpu.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014074FF40
void Blizzard::Telemetry::Fenway::Client::CpuDetails::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<CpuDetails*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  if (_has_bits_[0 / 32] & 31) {
    ZR_(frequency_, hardware_thread_count_);
    if (has_vendor()) {
      if (vendor_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        vendor_->clear();
      }
    }
    if (has_brand()) {
      if (brand_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        brand_->clear();
      }
    }
  }

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
