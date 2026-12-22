// Blizzard::Telemetry::Fenway::Client::Item::Clear, as protoc wrote it in common_inventory_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_inventory_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014075B830
void Blizzard::Telemetry::Fenway::Client::Item::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<Item*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  if (_has_bits_[0 / 32] & 31) {
    ZR_(id_, equipped_slot_);
    if (has_item_code()) {
      if (item_code_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        item_code_->clear();
      }
    }
  }

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
