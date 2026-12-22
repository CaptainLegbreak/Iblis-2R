// Blizzard::Telemetry::MessageOptions::Clear, as protoc wrote it in telemetry_extensions.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "telemetry_extensions.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140819B60
void Blizzard::Telemetry::MessageOptions::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<MessageOptions*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  if (_has_bits_[0 / 32] & 255) {
    ZR_(realtime_, logging_);
    if (has_attribution()) {
      if (attribution_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        attribution_->clear();
      }
    }
    if (has_crm()) {
      if (crm_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        crm_->clear();
      }
    }
  }

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
