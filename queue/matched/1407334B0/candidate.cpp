// Blizzard::Telemetry::Fenway::Client::ItemDetails::Clear, as protoc wrote it in common_item_detailed_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_item_detailed_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001407334B0
void Blizzard::Telemetry::Fenway::Client::ItemDetails::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<ItemDetails*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  if (_has_bits_[0 / 32] & 251) {
    ZR_(modifier_, primary_type_);
    ZR_(container_, equipped_slot_);
    ZR_(rare_prefix_name_id_, rare_suffix_name_id_);
    if (has_code()) {
      if (code_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        code_->clear();
      }
    }
  }
  if (_has_bits_[8 / 32] & 63744) {
    ZR_(bonus_prefix_name_id_, throwable_);
    durability_ = false;
  }
  if (_has_bits_[16 / 32] & 16711680) {
    ZR_(requires_strength_, quantity_);
    max_durability_ = 0;
  }
  ZR_(cost_, base_min_damage_);

#undef OFFSET_OF_FIELD_
#undef ZR_

  secondary_types_.Clear();
  magic_prefix_name_id_.Clear();
  magic_suffix_name_id_.Clear();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
