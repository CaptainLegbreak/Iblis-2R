// RepeatedPtrField<Blizzard::Telemetry::Fenway::Client::Item>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "google/protobuf/repeated_field.h"
namespace Blizzard { namespace Telemetry { namespace Fenway { namespace Client { class Item; }}}}
namespace google {
namespace protobuf {
template <> ::Blizzard::Telemetry::Fenway::Client::Item* RepeatedPtrField< ::Blizzard::Telemetry::Fenway::Client::Item>::Add();   // 0x00000001406ED540
}  // namespace protobuf
}  // namespace google

#include "common_inventory_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static Item* Item_default_instance_;   // 0x0000000141CEDCC0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::Item::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  id_ = 0u;
  item_code_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  quality_ = 0;
  container_ = 0;
  equipped_slot_ = 0;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::Item::Item()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.Item)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::Item::SharedDtor() {
  if (item_code_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete item_code_;
  }
  if (this != Item_default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::Item::~Item() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.Item)
  SharedDtor();
}

namespace google {
namespace protobuf {

// 0x00000001406ED540
template <> ::Blizzard::Telemetry::Fenway::Client::Item* RepeatedPtrField< ::Blizzard::Telemetry::Fenway::Client::Item>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
