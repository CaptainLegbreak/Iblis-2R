// Blizzard::Telemetry::Fenway::Client::ItemDetails::SharedCtor, as protoc wrote it in common_item_detailed_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "common_item_detailed_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001406C36C0
void Blizzard::Telemetry::Fenway::Client::ItemDetails::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  modifier_ = 0;
  primary_type_ = 0;
  container_ = 0;
  equipped_slot_ = 0u;
  code_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  rare_prefix_name_id_ = 0u;
  rare_suffix_name_id_ = 0u;
  bonus_prefix_name_id_ = 0u;
  broken_ = false;
  ethereal_ = false;
  socketed_ = false;
  throwable_ = false;
  durability_ = false;
  max_durability_ = 0;
  requires_strength_ = false;
  requires_dexterity_ = false;
  requires_level_ = false;
  min_level_requirement_ = 0;
  strength_mod_required_ = 0;
  dexterity_mod_required_ = 0;
  quantity_ = 0u;
  cost_ = 0u;
  base_max_damage_ = 0;
  base_min_damage_ = 0;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}
